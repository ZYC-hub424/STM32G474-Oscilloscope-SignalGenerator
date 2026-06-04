# STM32G474 示波器与信号发生器

基于 **STM32G474VET6** 核心板的双功能仪器：信号发生器（DAC输出）+ 示波器（ADC采样），通过PC上位机控制与显示。

## 硬件连接

| 引脚 | 功能 | 连接对象 |
|------|------|---------|
| PA0 | DAC1_OUT1（信号发生器输出） | 外部设备 / 短接PA4测试 |
| PA4 | ADC1_IN4（示波器输入） | 外部信号 / 短接PA0测试 |
| PA2 | USART2_TX | PC RX |
| PA3 | USART2_RX | PC TX |

## 功能特性

### 信号发生器
- 正弦波、三角波、方波、直流DC信号
- 频率可调、幅度可调（0~3.3V）
- 片内DAC直接输出，无需外挂DAC芯片

### 示波器
- 片内ADC直接采样
- 实时波形显示
- 可调采样率

### PC上位机
- Python PyQt5图形界面
- 实时波形绘制
- 串口通信控制

## 项目结构

```
├── firmware/          # STM32G474 固件代码
│   ├── Core/Inc/      # 头文件
│   ├── Core/Src/      # 源文件
│   └── Drivers/       # HAL库驱动
├── pc-interface/      # PC上位机
│   ├── ui/            # UI界面
│   ├── communication/ # 串口通信
│   └── main.py        # 主程序
└── docs/              # 文档
```

## 开发环境

- **固件开发**: STM32CubeIDE + HAL库
- **上位机**: Python 3.8+ (PyQt5, pyqtgraph, pyserial)
- **调试工具**: ST-Link V2

## 快速开始

1. 用STM32CubeIDE打开 `firmware/` 工程，编译下载
2. 安装PC上位机依赖：`pip install -r pc-interface/requirements.txt`
3. 运行上位机：`python pc-interface/main.py`
4. 连接串口，开始使用

## 许可证

MIT License