# Test_32M

这是一个基于 nRF Connect SDK / Zephyr 的 32 MHz 外部高频晶振测试工程。

程序启动后会请求并保持 32 MHz HFXO 一直工作，主线程不会退出，方便使用示波器持续观察 32 MHz 外部晶振波形。

## 测试结果

下面是本工程运行后，用示波器抓到的 32 MHz 晶振波形截图：

![32 MHz 晶振示波器截图](scope_0.png)

## 默认配置说明

本工程默认使用：

- 串口 LOG 输出。
- 外部低频晶振。
- 测试板：`nrf54l15dk/nrf54l15/cpuapp`。

如果客户在自己的板子上使用本工程，需要根据硬件设计修改下面两点：

- 串口 LOG 输出配置：根据客户板子的 UART 引脚、console 设备和日志输出方式修改 devicetree / Kconfig。
- 外部低频晶振配置：如果客户板子没有外部 32.768 kHz 晶振，或负载电容参数不同，需要修改 LFCLK 相关 devicetree / Kconfig 配置。

## 构建命令

```powershell
west build -d build -b nrf54l15dk/nrf54l15/cpuapp .
```

构建完成后烧录 `build/merged.hex`，即可开始测试 32 MHz 外部晶振波形。
