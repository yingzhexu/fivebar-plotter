# 五连杆写字机 FiveBar Plotter

用 1 块 ESP32、3 个 SG90 舵机和 3D 打印件做的桌面写字、画画机器人。两个舵机移动笔，一个舵机用凸轮抬笔。手机连 Wi-Fi 或 Mac 用蓝牙控制，不用装 App。

*A small desktop drawing robot: ESP32 + 3× SG90, 3D-printed five-bar linkage, controlled from a web page over Wi-Fi or Web Bluetooth. Docs are in Chinese.*

![组装示意图](docs/组装示意图.png)

## 能做什么

- 手绘、文字、图片描线、SVG、基本图形，可画范围 100 × 100 mm
- 9574 个汉字按真实笔顺写
- 网页校准：左右臂、凸轮三个高度（落笔 / 写字抬笔 / 彻底抬笔），自动保留最近 5 份
- 微调向导：画几种速度和齿轮间隙补偿，挑最好的保存

## 要准备的

| 东西 | 数量 |
|---|---|
| ESP32 开发板（30 针，约 51.9 × 28.4 mm，孔距 46.5 × 23.5） | 1 |
| SG90 舵机（带单臂舵盘） | 3 |
| PLA | 约 210 g |
| M2×10 / M2×8 / M2×6 螺丝加螺母 | 6 / 2 / 1 |
| M3×12 螺丝加螺母，M3×6 螺丝 | 6，4 |
| M4×16 螺丝加螺母 | 3 |
| 杜邦线，5V 2A 以上电源 | |
| 笔，直径 7–12 mm | 1 |

## 怎么做

1. **打印**：`print/`。拓竹 A1 直接用 `A1一盘全套.3mf`（约 5.5 小时）；别的打印机用 STL，文件名里的 `x2` 是要印 2 个。先试印 05 和 06 各 1 个，看关节顺不顺。
2. **烧录**：用 Arduino IDE（安装 esp32 开发板包）打开 `firmware/FiveBarPlotter/FiveBarPlotter.ino`，开发板选 ESP32 Dev Module，**Partition Scheme 选 Huge APP**，CPU 160MHz，Flash 40MHz，DIO。先不要接舵机。
3. **组装和接线**：看 [组装说明](docs/组装说明.md) 和 [接线图](docs/接线图.png)。
4. **校准和使用**：连 Wi-Fi `FiveBar-Plotter`（密码 `draw-with-me`），打开 http://192.168.4.1 ，照 [使用说明](docs/使用说明.md) 做。

**烧录前请在 `firmware/FiveBarPlotter/config.h` 里改掉默认密码。** 改完运行 `python3 web/make.py`，Mac 版网页会一起更新。

命令行编译：

```bash
arduino-cli compile --fqbn esp32:esp32:esp32:PartitionScheme=huge_app,CPUFreq=160,FlashFreq=40,FlashMode=dio firmware/FiveBarPlotter
```

## 已知问题

- SG90 精度有限，**细小的抖动消不掉**，圆和接口要靠微调改善。
- **供电不足会画到一半重启。** 用短线和 5V 2A 以上电源；还不行就给舵机单独供 5V，GND 接在一起。
- 底座上的限位块可能会挡住转轴衬套和平台，装不进去就剪掉它。
- 右后角靠近舵机极限，网页上会标红。
- 微调向导只在模拟里跑通过，还没有实物结果。

## 文件夹

| 文件夹 | 内容 |
|---|---|
| `firmware/` | ESP32 程序。`web.h` 和 `hz.h` 是生成的，不要手改 |
| `web/` | 网页源文件，`make.py` 生成固件和 Mac 版网页，`mock.js` 是不用硬件的模拟板子 |
| `mac/` | Mac 蓝牙版网页，用 Chrome 打开 |
| `print/` | STL 和 3MF |
| `cad/` | 模型源文件（Claude 3D Builds 的文本格式） |
| `docs/` | 组装、接线、校准、使用说明 |
| `tools/` | 从照片测量值反算校准的 Python 脚本（要 numpy），串口小工具；`examples/` 是处理作者自己那张照片的脚本，坐标是写死的 |
| `tests/` | 电脑上跑的运动控制测试：`clang++ -std=c++17 -I firmware/FiveBarPlotter tests/t_cam.cpp -o /tmp/t && /tmp/t` |

## 授权

代码、模型和文档：[MIT](LICENSE)。汉字笔画数据例外，按 Arphic Public License，见 [NOTICE](NOTICE.md)。

本项目在 Claude 协助下完成。
