# myRTOS — 手写 FreeRTOS 内核 for STM32F103C8T6

从零开始实现一个类 FreeRTOS 的实时操作系统内核，运行在 STM32F103C8T6（ARM Cortex-M3）平台上。

## 项目简介

本项目是一个学习性质的 RTOS 内核实现，参考 FreeRTOS 的设计思想，逐步构建多任务调度系统的核心组件：

- **任务管理** — 任务控制块（TCB）、任务创建（静态分配）、任务栈
- **调度器** — 基于优先级的抢占式调度、任务切换（PendSV）
- **列表与列表项** — 双向链表数据结构，用于就绪列表、延时列表等
- **临界段保护** — 关中断/开中断实现临界区
- **延时与阻塞** — 任务延时列表、SysTick 时基
- **时间片轮转** — 同优先级任务时间片调度

## 硬件平台

| 组件 | 型号 |
|------|------|
| MCU | STM32F103C8T6 (Cortex-M3, 72MHz) |
| LED1 | PA1 |
| LED2 | PA2 |
| LED3 | PA3 |
| 调试串口 | USART1 |

## 目录结构

```
my_freertos/
├── demo/                           # 主工程
│   ├── CMakeLists.txt              # CMake 构建配置
│   ├── CMakePresets.json
│   ├── Core/
│   │   ├── Inc/                    # 头文件 (main.h, gpio.h, usart.h)
│   │   ├── Src/                    # 源文件 (main.c, gpio.c, usart.c, ...)
│   │   └── RTOS/
│   │       ├── SOURCE/             # RTOS 内核源码
│   │       │   ├── myRTOS.h        # RTOS 主头文件
│   │       │   ├── task.c/.h       # 任务管理
│   │       │   ├── list.c/.h       # 双向链表
│   │       │   ├── projdefs.h      # 类型定义
│   │       │   ├── portable.h      # 移植层声明
│   │       │   └── portmacro.h     # 平台相关宏定义
│   │       └── PORT/
│   │           └── port.c          # 平台移植层（PendSV, SysTick）
│   ├── Drivers/                    # STM32 HAL 库 & CMSIS
│   └── build/                      # 构建输出（已忽略）
└── stm32 第一部分/                  # 教程参考目录
    ├── 04，新建FreeRTOS工程—软件仿真/
    ├── 05，裸机系统与多线程系统/
    ├── 06，列表与列表项/
    ├── 07，任务的定义与任务切换的实现/
    ├── 08，临界段的保护/
    ├── 09，空闲任务与阻塞延时的实现/
    ├── 10，支持多优先级/
    ├── 11，任务延时列表的实现/
    └── 12，支持时间片/
```

## 构建与烧录

### 前置条件

- **ARM 工具链**: `arm-none-eabi-gcc`
- **CMake**: >= 3.22
- **STM32CubeMX**（可选，用于生成 HAL 配置）

### 构建步骤

```bash
cd demo
cmake --preset Debug
cmake --build build/Debug
```

### 烧录（ST-Link / J-Link）

```bash
# ST-Link (OpenOCD)
openocd -f interface/stlink.cfg -f target/stm32f1x.cfg -c "program build/Debug/my_rtos.elf verify reset exit"

# J-Link
JLinkExe -device STM32F103C8 -if SWD -speed 4000 -autoconnect 1 -CommanderScript flash.jlink
```

## 运行效果

系统启动后创建两个任务，分别控制 LED1 和 LED2 闪烁，并通过 USART1 输出调试信息：

```
led1 toggle
led2 toggle
led1 toggle
led2 toggle
...
```

## 参考

- [FreeRTOS 源码](https://github.com/FreeRTOS/FreeRTOS)
- [STM32F1xx HAL 驱动说明](https://www.st.com/en/embedded-software/stm32cube-mcu-packages.html)
- 《FreeRTOS 内核实现与应用开发实战指南》（野火）

## License

MIT License
