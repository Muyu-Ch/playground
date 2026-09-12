# Monster Eyes 怪物眼睛

把 MacBook 的屏幕开合角度传感器 (lid angle sensor) 接过来，全屏显示一双会跟着盖子开合而竖向伸缩的怪物眼睛。

![预览](preview.png)

屏幕竖直 (θ=90°) 时是一对正圆眼睛、位于屏幕正中；合上盖子时被竖向拉长成细长的椭圆。

## 原理

**传感器**

Mac 从 2019 款 16" MacBook Pro 起内置铰链角度传感器，通过 HID 暴露（VendorID `0x5ac` / ProductID `0x8104`，设备名 `las`）。轮询读取 Feature Report ID 1，角度值在 `report[1..2]`（小端 16 位），单位就是度数：0° ≈ 完全闭合，~180° ≈ 完全打开。

**眼睛**

设屏幕与桌面的夹角为 θ。眼睛的真实大小不变，即屏幕上眼睛的竖直高度满足

```
h · sinθ = 常数 (眼睛直径 D)
```

θ=90° 时眼睛是正圆，合上时 sinθ 变小、眼睛在屏幕上被拉长成椭圆 `h = D / sinθ`。

拉伸以一个**基准线**为轴（默认在屏幕正中，见 `ANCHOR_FRACTION`）：线上的点不动，上下两侧按同一比例向外拉开。眼睛中心正好落在轴上，所以是原地变长、不会跑偏。这相当于把圆眼睛投影到倾斜的屏幕平面上 —— 投影保持两个平面的交线不动。

## 运行

需要一台带开合角度传感器的 Mac（2019 款 16" MBP 及之后的大部分机型；找不到设备会直接报错退出）。

```bash
brew install hidapi                  # hid 包依赖的 native 库
python3 -m venv .venv
.venv/bin/pip install -r requirements.txt

.venv/bin/python monster.py          # 全屏显示怪物眼睛, ESC 或鼠标点击退出
.venv/bin/python monster.py --angle  # 只打印开合角度读数 (调试传感器用), Ctrl+C 退出
```

## 可调参数

都在 `monster.py` 顶部的常量区：

| 常量 | 默认值 | 说明 |
| --- | --- | --- |
| `EYE_SCALE` | `0.07` | 眼睛半径 = 屏幕宽度 × 该值，越小眼睛越小 |
| `GLOW_R` | `1.6` | 外围光圈最外层半径 = 眼珠半径 × 该值，调这一个就能整体放大/缩小光圈 |
| `MAX_STRETCH` | `5.0` | 快合上时的最大拉伸倍数，防止无限拉伸 |
| `ANCHOR_FRACTION` | `1/2` | 拉伸基准线距屏幕下沿的占比（1/2 = 屏幕正中）|
| `CENTER_FRACTION` | `1/2` | θ=90° 时眼睛中心距屏幕顶部的占比 |
| `SMOOTH_TAU` | `0.08` | 角度平滑时间常数（秒），越小跟手越快、越大越顺滑 |
| `BLINK_MIN_INTERVAL` / `BLINK_MAX_INTERVAL` / `BLINK_DURATION` | `2.5` / `6.0` / `0.14` | 随机眨眼的间隔与时长（秒）|

> 两个占比常量不相等时（比如基准线放 1/5、中心放 1/2），拉伸的同时眼睛会整体移动 —— 因为基准线是拉伸的轴，越远离轴的部分被推得越远。

## License

[MIT](LICENSE)

