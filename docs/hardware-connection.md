# 硬件连接说明

## 引脚分配

| STM32G474 引脚 | 功能 | 连接目标 |
|---------------|------|---------|
| PA0 | DAC1_OUT1（信号发生器输出） | 示波器探头 / 短接PA4 |
| PA4 | ADC1_IN4（示波器输入） | 外部信号 / 短接PA0 |
| PA2 | USART2_TX | PC串口 RX |
| PA3 | USART2_RX | PC串口 TX |
| SWDIO | SWD调试数据 | ST-Link SWDIO |
| SWCLK | SWD调试时钟 | ST-Link SWCLK |
| GND | 地 | ST-Link / 串口 GND |

## 自发自收测试

将 **PA0** 与 **PA4** 用杜邦线短接，信号发生器输出的信号直接送入示波器通道，用于闭环测试。

## 串口通信

### 方式一：ST-Link虚拟串口（VCP）
ST-Link自带虚拟串口功能，连接后电脑上会出现一个COM端口。

### 方式二：独立USB转串口模块
使用如CH340、CP2102等USB转串口模块：
- 模块TX → MCU PA3 (USART2_RX)
- 模块RX ← MCU PA2 (USART2_TX)
- GND → GND

## 通信参数

| 参数 | 值 |
|------|-----|
| 波特率 | 115200（默认） |
| 数据位 | 8 |
| 停止位 | 1 |
| 校验位 | 无