# Playground

用 C 和 Python 手写的小项目。每个目录都能单独运行，下面的命令从仓库根目录执行。

| 项目 | 语言 | 内容 |
| --- | --- | --- |
| [GO](GO/go.py) | Python | 用 Pygame 绘制 19 路围棋棋盘，处理落子和棋子的气 |
| [ansi](ansi/) | C | 在终端画彩色三角形，用重心坐标混合三个顶点的颜色 |
| [byte](byte/byte.c) | C | 逐字节查看整数和浮点数的十六进制与二进制表示 |
| [donut](donut/donut.c) | C | 旋转甜甜圈的几何实验，目前只计算环面上的点，尚无画面输出 |
| [monster](monster/) | Python | 让一双怪物眼睛随 MacBook 屏幕开合角度伸缩 |
| [tree](tree/) | C | 递归打印目录树，支持显示隐藏文件和目录 |

## 终端实验

在 macOS 上用 `cc` 编译。先试试 `byte`，看看整数 `0x12345678` 的哪个字节排在最前面。

```sh
mkdir -p build
cc byte/byte.c -o build/byte
./build/byte
```

其他程序也可以分别编译运行。旋转三角形需要支持真彩色的终端，按 Ctrl+C 退出。

```sh
mkdir -p build
cc tree/tree.c -o build/tree
./build/tree ansi

cc donut/donut.c -lm -o build/donut
./build/donut

cc ansi/my_triangle.c -lm -o build/triangle
./build/triangle

cc ansi/gravity_triangle.c -lm -o build/rotate
./build/rotate
```

## 围棋

```sh
python3 -m venv GO/.venv
GO/.venv/bin/python -m pip install pygame
GO/.venv/bin/python GO/go.py
```

## Monster Eyes

需要带开合角度传感器的 Mac。进入 `monster/` 后，按[运行说明](monster/README.md#运行)安装依赖。按 Esc 或点击鼠标退出全屏。

![Monster Eyes 预览](monster/preview.png)

[MIT 许可证](monster/LICENSE)适用于 Monster Eyes。
