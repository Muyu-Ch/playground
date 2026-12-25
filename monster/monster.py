#!/usr/bin/env python3
"""怪物: 读取 MacBook 屏幕开合角度, 全屏显示跟着开合竖向伸缩的眼睛。

用法:
  cd ~/project/monster
  .venv/bin/python monster.py            # 全屏显示怪物眼睛 (ESC 或鼠标点击退出)
  .venv/bin/python monster.py --angle    # 只打印开合角度读数 (调试传感器, Ctrl+C 退出)

传感器原理:
  Mac 从 2019 款 16" MBP 起内置铰链角度传感器, 通过 HID 暴露
  (VendorID 0x5ac / ProductID 0x8104, 设备名 'las')。
  轮询读取 Feature Report ID 1, 角度值在 report[1..2] (小端 16 位),
  单位即度数: 0° ≈ 完全闭合, ~180° ≈ 完全打开。

眼睛原理:
  屏幕与桌面的夹角为 θ。眼睛的真实大小不变: 屏幕上眼睛的竖直高度
  h × sinθ = 常数 (眼睛直径 D)。屏幕垂直 (θ=90°) 时眼睛是正圆, 圆心在
  屏幕正中; 合上屏幕时 sinθ 变小, 眼睛在屏幕上被竖向拉长成椭圆 (h = D / sinθ)。
  拉伸以屏幕中央的基准线为轴: 线上的点不动, 上下两侧按同一比例向外拉开 ——
  眼睛中心正好落在轴上, 所以是原地变长、不会跑偏。相当于圆眼睛在倾斜屏幕
  平面上的投影 (投影保持两个平面的交线不动)。

依赖:
  brew install hidapi
  pip install hid pygame
"""

import math
import random
import sys
import threading
import time
from typing import Any

import hid
import pygame
from pygame._sdl2 import Window

# ---------------- 传感器 ----------------

VENDOR_ID = 0x5AC
PRODUCT_ID = 0x8104
DEVICE_NAME = "las"          # SPU 传感器族里的 lid angle sensor
REPORT_ID = 1
POLL_INTERVAL = 0.05         # 秒 (传感器采样率有限, 50ms 足够, 仅 --angle 模式用)

# ---------------- 眼睛 ----------------

# 屏幕垂直 (θ=90°) 时眼睛为正圆; 竖向拉伸系数 = 1/sinθ
MAX_STRETCH = 5.0             # 快合上时最多拉长 5 倍 (防止无限拉伸)
ANCHOR_FRACTION = 1 / 2       # 拉伸基准线距屏幕下沿的占比 (此线上的点不随拉伸移动)
CENTER_FRACTION = 1 / 2       # θ=90° 时眼睛中心距屏幕顶部的占比 (屏幕正中, 与基准线重合)
EYE_SCALE = 0.07              # 眼睛半径 = 屏幕宽度 × 该值 (越小眼睛越小)
GLOW_R = 1.6                  # 光晕最外层半径 = 眼珠半径 × 该值 (调这个就能整体放大/缩小光圈)
CANVAS_H = 2 * GLOW_R         # 光晕画布高 = 眼珠半径 × 该值 (整圈光晕都在画布内)
EYE_COLOR = (140, 255, 60)      # 怪物绿
BG_COLOR = (5, 8, 4)            # 近黑的暗绿色背景

BLINK_MIN_INTERVAL = 2.5        # 秒
BLINK_MAX_INTERVAL = 6.0
BLINK_DURATION = 0.14           # 秒

SMOOTH_TAU = 0.08               # 角度平滑时间常数 (秒): 越小跟手越快, 越大越顺滑


# ---------------- 传感器读取 ----------------


def find_lid_sensor() -> hid.Device:
    """找到并打开 'las' 设备。"""
    for info in hid.enumerate(VENDOR_ID, PRODUCT_ID):
        if info["product_string"] == DEVICE_NAME:
            return hid.Device(path=info["path"])
    raise RuntimeError(
        f"未找到开合角度传感器 (VID={VENDOR_ID:#x} PID={PRODUCT_ID:#x} "
        f"name={DEVICE_NAME!r}), 你的机型可能没有该传感器"
    )


def read_angle(dev: hid.Device) -> int:
    """读一次当前角度, 返回度数 (0-180)。"""
    buf = dev.get_feature_report(REPORT_ID, 8)
    if len(buf) < 3:
        raise RuntimeError(f"report 长度异常: {buf}")
    return (buf[2] << 8) | buf[1]


# ---------------- 眼睛 ----------------


class SensorPoller:
    """后台线程高频读取传感器并缓存最新角度, 避免 HID 调用抖动阻塞渲染循环。"""

    def __init__(self, dev) -> None:
        self._dev = dev
        self._angle = 90.0
        self._lock = threading.Lock()
        self._stop = threading.Event()
        self._thread = threading.Thread(target=self._run, daemon=True)
        self._thread.start()

    def _run(self) -> None:
        while not self._stop.wait(0.01):   # 100Hz 轮询
            try:
                angle = read_angle(self._dev)
            except OSError:
                continue
            with self._lock:
                self._angle = angle

    def angle(self) -> float:
        with self._lock:
            return self._angle

    def close(self) -> None:
        self._stop.set()


def make_glow(radius: int) -> pygame.Surface:
    """预渲染一只眼睛的光晕 + 眼珠, 之后每帧直接 blit。

    画布高度 = 2×GLOW_R×r, 眼珠圆心在画布正中 (2r, GLOW_R×r): 光晕恰好整圈
    都落在画布内, 以眼珠为中心上下对称。blit 时把画布中心摆到眼睛该在的位置,
    拉伸和眨眼就都绕眼睛中心发生, 光晕也不会被切出硬边。
    """
    h = int(radius * CANVAS_H)
    s = pygame.Surface((radius * 4, h), pygame.SRCALPHA)
    cx, cy = radius * 2, int(radius * GLOW_R)
    # 三层光晕由外到内逐渐变亮; 半径按 GLOW_R 等比缩放, 缩光圈时比例不变
    for frac, alpha in ((1.0, 18), (0.84, 30), (0.72, 70)):
        pygame.draw.circle(s, (*EYE_COLOR, alpha), (cx, cy),
                           int(radius * GLOW_R * frac))
    # 眼珠
    pygame.draw.circle(s, (15, 22, 8), (cx, cy), radius)
    # 虹膜
    pygame.draw.circle(s, EYE_COLOR, (cx, cy), int(radius * 0.55))
    # 竖瞳 (怪物感)
    pygame.draw.ellipse(s, (8, 10, 4),
                        (cx - radius * 0.28, cy - radius * 0.52,
                         radius * 0.56, radius * 1.04))
    # 高光
    pygame.draw.circle(s, (235, 255, 210), (cx + radius * 0.28, cy - radius * 0.3),
                       max(int(radius * 0.12), 2))
    return s


def run_eyes() -> None:
    """全屏显示眼睛, ESC 或鼠标点击退出。"""
    dev = find_lid_sensor()
    print("已连接传感器, ESC 或点击退出", flush=True)
    poller = SensorPoller(dev)

    pygame.init()
    screen = pygame.display.set_mode((0, 0), pygame.FULLSCREEN)
    pygame.display.set_caption("monster eyes")
    pygame.mouse.set_visible(False)
    try:
        # always_on_top 是 _sdl2 的非正式属性, pygame 类型桩未声明;
        # 用 Any 类型绕过 Pylance 的静态检查 (运行时属性确实存在)
        win: Any = Window.from_display_module()
        win.always_on_top = True
    except Exception:
        pass  # 置顶失败不影响使用

    W, H = screen.get_size()
    eye_r = int(W * EYE_SCALE)
    eye_glow = make_glow(eye_r)
    anchor_y = H * (1.0 - ANCHOR_FRACTION)   # 拉伸基准线: 线上的点不随拉伸移动
    center_y = H * CENTER_FRACTION           # θ=90° (stretch=1) 时眼睛中心的位置

    # 平滑后的显示角度; 起始直接取当前值, 避免开场从 90° 渐变过去
    smoothed = poller.angle()
    angle = smoothed
    blink_until = 0.0
    next_blink = pygame.time.get_ticks() / 1000 + random.uniform(
        BLINK_MIN_INTERVAL, BLINK_MAX_INTERVAL)
    clock = pygame.time.Clock()
    running = True

    while running:
        # 上限 120FPS (实际帧率受屏幕面板刷新率限制, 60Hz 屏即 60FPS)
        dt = clock.tick(120) / 1000.0
        now = pygame.time.get_ticks() / 1000
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                running = False
            elif event.type == pygame.KEYDOWN and event.key == pygame.K_ESCAPE:
                running = False
            elif event.type == pygame.MOUSEBUTTONDOWN:
                running = False

        # 指数平滑插值: 传感器 ~25-30Hz 的整度阶跃被拉成连续运动
        k = 1.0 - math.exp(-dt / SMOOTH_TAU)
        smoothed += (poller.angle() - smoothed) * k
        angle = smoothed

        # 眨眼
        if now >= next_blink:
            blink_until = now + BLINK_DURATION
            next_blink = now + random.uniform(BLINK_MIN_INTERVAL, BLINK_MAX_INTERVAL)
        blinking = now < blink_until

        # 竖向拉伸: h = D/sinθ, 以基准线为轴 —— 线不动, 越是远离线被拉得越开
        stretch = min(1.0 / max(math.sin(math.radians(angle)), 0.05),
                      MAX_STRETCH)

        screen.fill(BG_COLOR)
        eye_h = 0.08 if blinking else 1.0  # 眨眼时压成一条缝
        draw_h = int(eye_glow.get_height() * stretch * eye_h)
        # 眼睛中心同样按这个比例离开基准线; 中心正好在轴上, 所以原地变长
        eye_cy = anchor_y - (anchor_y - center_y) * stretch
        for fx in (0.32, 0.68):
            ex = fx * W
            # 宽度不变, 高度按 stretch 缩放; 眼珠圆心就在画布正中, 按中心摆放即可
            draw = pygame.transform.smoothscale(eye_glow, (eye_r * 4, draw_h))
            screen.blit(draw, (ex - eye_r * 2, round(eye_cy - draw_h / 2)))
        pygame.display.flip()

    pygame.quit()
    poller.close()
    dev.close()


# ---------------- 入口 ----------------


def show_angle() -> None:
    """在终端打印开合角度读数 (调试传感器用), Ctrl+C 退出。"""
    dev = find_lid_sensor()
    print(f"已连接传感器: {DEVICE_NAME}, Ctrl+C 退出", file=sys.stderr)
    try:
        while True:
            angle = read_angle(dev)
            bar_len = 30
            filled = round(angle / 180 * bar_len)
            bar = "█" * filled + "░" * (bar_len - filled)
            print(f"\r开合角度: {angle:>3}°  |{bar}|  ", end="", flush=True)
            time.sleep(POLL_INTERVAL)
    except KeyboardInterrupt:
        print()
    finally:
        dev.close()


def main() -> None:
    if "--angle" in sys.argv[1:]:
        show_angle()
    else:
        run_eyes()


if __name__ == "__main__":
    main()
