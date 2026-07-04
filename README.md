# Embedded AI Sorter

最后更新：2026-07-04 15:55:57 +08:00

一个面向生产实习场景的嵌入式 AI 智能分拣原型系统。项目把 Qt 上位机图像采集与百度 AI 识别、Linux TCP 服务、串口透传和 ARM/A9 开发板执行端串成端到端链路，用于验证“识别结果 -> 网络传输 -> 串口下发 -> 开发板动作”的闭环。

## Key Features

- Qt/C++ 上位机：多页面界面、摄像头采集、图片 Base64 编码、HTTP 调用百度 AI 图像识别接口。
- Linux 服务端：基于 BSD Socket 的 TCP 服务器，接收上位机指令并通过串口转发。
- 串口通信：封装 `termios` 初始化与收发逻辑，默认 `115200/8N1`。
- ARM/A9 端：包含 Exynos4412 裸机/板级示例代码，用于接收控制命令并驱动执行逻辑。

## Tech Stack

| Layer | Technologies |
|---|---|
| PC client | Qt 5.13, C++, QCamera, QTcpSocket, QNetworkAccessManager |
| AI service | Baidu AI image classification REST API |
| Linux bridge | C, BSD Socket, pthread, termios, Makefile |
| Embedded board | Exynos4412 / FS4412, C, ARM startup code |

## Repository Layout

```text
.
├── Qt分拣客户端/SmartSort/SmartSort/  # Qt GUI client and AI recognition logic
├── linux服务器/uart_network_m0/       # TCP server and UART bridge
└── A9开发板/student/                  # ARM/A9 board-side code
```

## Configuration

The public repository does not contain Baidu credentials. Set these environment variables before starting the Qt client:

| Variable | Required | Description |
|---|---|---|
| `BAIDU_CLIENT_ID` | Yes | Baidu AI application API key |
| `BAIDU_CLIENT_SECRET` | Yes | Baidu AI application secret key |

PowerShell example:

```powershell
$env:BAIDU_CLIENT_ID="your-client-id"
$env:BAIDU_CLIENT_SECRET="your-client-secret"
```

Important: an older local snapshot contained hard-coded Baidu credentials. Rotate that Baidu AI key pair in the Baidu Cloud console before treating this repository as public.

## Build And Run

### Qt Client

1. Open `Qt分拣客户端/SmartSort/SmartSort/SmartSort.pro` in Qt Creator.
2. Select a Qt 5 Desktop kit.
3. Set the two Baidu environment variables.
4. Build and run the project.

The current code saves captured images to a local development path. If running on another machine, adjust the image output path in `SortWidget.cpp` or create the expected directory before testing.

### Linux TCP/UART Bridge

```bash
cd linux服务器/uart_network_m0
make
./smarthome 192.168.1.100 8080
```

The server opens `/dev/ttyUSB0`, initializes it as `115200/8N1`, accepts one TCP client, receives one-byte commands, and forwards them to the serial device.

### A9 Board Code

The `A9开发板/student` directory contains the board-side C source, startup code, linker/build configuration, and hardware register definitions. Build it with the matching ARM toolchain from the course/board environment.

## Architecture

```text
Qt client camera
    -> Baidu AI recognition
    -> goods keyword mapping
    -> TCP command
    -> Linux socket server
    -> UART /dev/ttyUSB0
    -> A9/embedded execution end
```

## Verification Notes

- Source snapshot cleaned for public release.
- Build artifacts, generated Qt files, object files and binaries are ignored.
- Baidu credentials are read from environment variables and are not committed.

