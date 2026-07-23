# STM32 Gesture Recognition System with OLED Display

[![License: BSD 3-Clause](https://img.shields.io/badge/License-BSD%203--Clause-blue.svg)](https://opensource.org/licenses/BSD-3-Clause)
[![Platform](https://img.shields.io/badge/platform-STM32-blue)](https://www.st.com/en/microcontrollers-microprocessors/stm32f1-series.html)
[![Language](https://img.shields.io/badge/language-C-green)](https://en.wikipedia.org/wiki/C_(programming_language))

## 📋 Table of Contents
- [Overview](#overview)
- [Features](#features)
- [Hardware Requirements](#hardware-requirements)
- [System Architecture](#system-architecture)
- [Pin Configuration](#pin-configuration)
- [Software Structure](#software-structure)
- [Getting Started](#getting-started)
- [Usage Guide](#usage-guide)
- [Technical Details](#technical-details)
- [Troubleshooting](#troubleshooting)
- [Contributing](#contributing)
- [License](#license)
- [Contact](#contact)

---

## 🎯 Overview

This is a comprehensive embedded systems project based on the **STM32F103** microcontroller that implements a **real-time gesture recognition system** using the PAJ7620U2 gesture sensor. The system provides visual feedback through a 128x32 OLED display and auditory feedback via a buzzer, making it suitable for human-machine interface (HMI) applications, smart home control, and interactive installations.

### Key Capabilities
- **9 Distinct Gesture Recognition**: Up, Down, Left, Right, Forward, Backward, Clockwise, Counter-clockwise, and Wave
- **Multi-modal Feedback**: Visual (OLED) + Auditory (Buzzer) + Serial Debug (UART)
- **Real-time Performance**: <50ms gesture detection latency
- **Modular Architecture**: Easily extendable for additional sensors and peripherals

---

## ✨ Features

| Feature | Description |
|---------|-------------|
| **Gesture Recognition** | PAJ7620U2 sensor with 9 built-in gesture patterns |
| **OLED Display** | 128x32 SPI OLED with custom font support |
| **Auditory Feedback** | PWM-controlled passive buzzer |
| **Serial Debug** | USART1 with printf redirection (115200 baud) |
| **User Input** | Two independent push buttons |
| **Environmental Monitoring** | DHT11 temperature & humidity sensor (optional) |
| **Low Power** | Hardware-level power management support |
| **Extensible** | Easy to add new peripherals and features |

---

## 🔧 Hardware Requirements

### Mandatory Components
| Component | Model | Quantity | Purpose |
|-----------|-------|----------|---------|
| Microcontroller | STM32F103C8T6 (Blue Pill) | 1 | Main controller |
| Gesture Sensor | PAJ7620U2 | 1 | Gesture detection |
| OLED Display | 0.96" 128x32 SPI | 1 | Visual feedback |
| Buzzer | Passive 5V | 1 | Sound feedback |
| USB-UART | CP2102/CH340 | 1 | Serial communication |
| Push Button | Tactile switch | 2 | User input |
| Resistors | 10kΩ, 4.7kΩ | Several | Pull-up resistors |

### Optional Components
| Component | Model | Purpose |
|-----------|-------|---------|
| DHT11 Sensor | DHT11 | Temperature & Humidity monitoring |
| LED | 5mm | Status indication |

### Power Requirements
- **Input Voltage**: 5V (USB) or 3.3V (regulated)
- **Current Consumption**: ~50mA (average), ~100mA (peak)

---

## 🏗️ System Architecture

```
┌─────────────────────────────────────────────────────────────┐
│                     STM32F103 System                        │
├─────────────────────────────────────────────────────────────┤
│                                                             │
│  ┌────────────────┐  ┌─────────────────────────────────┐  │
│  │   Application  │  │     Peripheral Drivers          │  │
│  │    Layer       │  │                                 │  │
│  │                │  │  ┌─────────┐  ┌───────────┐   │  │
│  │  • main.c     │  │  │ OLED    │  │ PAJ7620U2 │   │  │
│  │  • gesture    │  │  │ Driver  │  │  Driver   │   │  │
│  │    processing │  │  └─────────┘  └───────────┘   │  │
│  │  • UI control │  │  ┌─────────┐  ┌───────────┐   │  │
│  └────────────────┘  │  │ Buzzer  │  │ DHT11     │   │  │
│                      │  │ Driver  │  │ Driver    │   │  │
│                      │  └─────────┘  └───────────┘   │  │
│                      │  ┌─────────┐  ┌───────────┐   │  │
│                      │  │ Key     │  │ UART      │   │  │
│                      │  │ Driver  │  │ Driver    │   │  │
│                      │  └─────────┘  └───────────┘   │  │
│                      └─────────────────────────────────┘  │
│                                                             │
│  ┌──────────────────────────────────────────────────────┐  │
│  │                   HAL Library                        │  │
│  │  (GPIO, I2C, SPI, UART, TIM, ADC, EXTI)            │  │
│  └──────────────────────────────────────────────────────┘  │
│                                                             │
│  ┌──────────────────────────────────────────────────────┐  │
│  │              CMSIS-Core (Cortex-M3)                 │  │
│  └──────────────────────────────────────────────────────┘  │
│                                                             │
└─────────────────────────────────────────────────────────────┘
```

### Data Flow Diagram
```
User Input → PAJ7620U2 → I2C Bus → STM32 → OLED/UART/Buzzer
                ↑                      ↓
                └────── Feedback ──────┘
```

---

## 📌 Pin Configuration

### Complete Pin Mapping Table

| STM32 Pin | Function | Peripheral | Direction | Description |
|-----------|----------|------------|-----------|-------------|
| **PA0** | DHT11_DATA | GPIO | I/O | Temperature/Humidity sensor data |
| **PA1** | LED | GPIO | Output | Status indicator LED |
| **PA8** | BEEP | TIM1_CH1 | Output | Buzzer control (PWM) |
| **PA9** | USART1_TX | USART1 | Output | Serial transmit to PC |
| **PA10** | USART1_RX | USART1 | Input | Serial receive from PC |
| **PB0** | KEY1 | GPIO | Input | User button 1 (pull-up) |
| **PB1** | KEY2 | GPIO | Input | User button 2 (pull-up) |
| **PB6** | IIC_SCL | I2C1_SCL | Output | I2C clock line |
| **PB7** | IIC_SDA | I2C1_SDA | I/O | I2C data line |
| **PB10** | OLED_CS | SPI2_NSS | Output | OLED chip select |
| **PB11** | OLED_DC | GPIO | Output | OLED data/command select |
| **PB12** | OLED_RST | GPIO | Output | OLED reset |
| **PB13** | OLED_SCK | SPI2_SCK | Output | OLED SPI clock |
| **PB14** | OLED_MOSI | SPI2_MOSI | Output | OLED SPI data |

### Peripheral Bus Allocation
```
I2C Bus (PB6, PB7)  → PAJ7620U2 (0x73 << 1)
SPI2 Bus (PB13-15)  → OLED Display
USART1 (PA9, PA10)  → PC Serial Terminal
TIM1 (PA8)          → Buzzer PWM
GPIO (Various)      → Buttons, LEDs, Sensors
```

---

## 📁 Software Structure

### Directory Tree
```
STM32-Gesture-Sensor-OLED/
├── .gitignore                      # Git ignore rules
├── LICENSE                         # BSD 3-Clause License
├── README.md                       # This file
├── .cproject                       # Eclipse project settings
├── .project                        # Eclipse project settings
├── STM32-Gesture-Sensor-OLED.ioc  # STM32CubeMX configuration
├── .mxproject                      # STM32CubeMX project
│
├── Core/                           # HAL driver core files
│   ├── Inc/
│   │   ├── main.h
│   │   ├── stm32f1xx_hal_conf.h
│   │   ├── stm32f1xx_it.h
│   │   └── system_stm32f1xx.h
│   └── Src/
│       ├── main.c
│       ├── stm32f1xx_hal_msp.c
│       ├── stm32f1xx_it.c
│       └── system_stm32f1xx.c
│
├── Drivers/                        # HAL drivers
│   ├── CMSIS/
│   └── STM32F1xx_HAL_Driver/
│
├── MDK-ARM/                        # Keil project files
│   ├── STM32-Gesture-Sensor-OLED.uvprojx
│   ├── STM32-Gesture-Sensor-OLED.uvoptx
│   └── RTE/
│
└── User/                           # Application source code
    ├── adc.c/h                     # ADC configuration
    ├── delay.c/h                   # Software delay functions
    ├── dht11.c/h                   # DHT11 sensor driver
    ├── font.c                      # Font data (ASCII & Chinese)
    ├── gpio.c/h                    # GPIO initialization
    ├── iic.c/h                     # I2C protocol implementation
    ├── key.c/h                     # Button scanning
    ├── oled.c/h                    # OLED display driver
    ├── paj7620u2.c/h               # Gesture sensor driver
    ├── paj7620u2_cfg.h             # Sensor configuration arrays
    ├── tim.c/h                     # Timer configuration
    └── usart.c/h                   # UART configuration
```

### Module Dependencies
```
main.c
  ├── oled.c (depends on: gpio.c, delay.c)
  ├── paj7620u2.c (depends on: iic.c, delay.c, oled.c)
  ├── key.c (depends on: gpio.c)
  ├── dht11.c (depends on: delay.c)
  ├── usart.c (depends on: gpio.c)
  ├── tim.c (depends on: gpio.c)
  ├── adc.c (depends on: gpio.c)
  └── gpio.c (depends on: HAL library)
```

---

## 🚀 Getting Started

### Development Environment Setup

#### 1. Install Required Software
| Software | Version | Purpose |
|----------|---------|---------|
| **STM32CubeMX** | 6.0+ | Hardware configuration |
| **Keil MDK** | 5.0+ | Compiler & IDE |
| **STM32CubeF1** | 1.8.0+ | HAL library for STM32F1 |
| **Serial Terminal** | Any | Debug output viewer |
| **Git** | 2.0+ | Version control |

#### 2. Hardware Setup

**Connection Diagram:**
```
              ┌──────────────────────────────────────────────┐
              │              Blue Pill (STM32F103)          │
              │    PA9 ── TX ───────────────────┐          │
              │    PA10 ── RX ───────────────────┤          │
              │    PA1 ── LED ───────────────────┤          │
              │    PA8 ── BEEP ──────────────────┤          │
              │    PA0 ── DHT11_DATA ────────────┤          │
              │    PB6 ── SCL ────────────────────┤          │
              │    PB7 ── SDA ────────────────────┤          │
              │    PB10 ── CS ────────────────────┤          │
              │    PB11 ── DC ────────────────────┤          │
              │    PB12 ── RST ───────────────────┤          │
              │    PB13 ── SCK ───────────────────┤          │
              │    PB14 ── MOSI ──────────────────┤          │
              │    PB0 ── KEY1 ───────────────────┤          │
              │    PB1 ── KEY2 ───────────────────┤          │
              └───────────────────────────────────┤          │
                                                  │          │
    ┌─────────────────────────────────────────────┼──────────┼────────┐
    │                                             │          │        │
    ▼                                             ▼          ▼        ▼
USB-UART Module                              PAJ7620U2   OLED    Buttons
(To PC)                                     Sensor      Display  & Buzzer
```

### Build Instructions

#### Using Keil MDK (Recommended)
```bash
# 1. Open Keil MDK
# 2. Open project: MDK-ARM/STM32-Gesture-Sensor-OLED.uvprojx
# 3. Build: Press F7 or click "Build" button
# 4. Flash: Press F8 or click "Download" button
```

#### Using STM32CubeIDE
```bash
# 1. Import project: File → Import → Existing Projects
# 2. Select the project directory
# 3. Build: Project → Build All
# 4. Debug/Run: Run → Debug/Run
```

---

## 🎮 Usage Guide

### Power On Sequence
1. Connect USB power to STM32
2. System initializes all peripherals
3. OLED shows: "Gesture Sensor Initialized OK"
4. System enters main loop

### Gesture Recognition
| Gesture | Hand Movement | OLED Display | Serial Output |
|---------|---------------|--------------|---------------|
| 👆 Up | Move hand upward | "UP" | "向上 Up" |
| 👇 Down | Move hand downward | "Down" | "向下 Down" |
| 👈 Left | Move hand left | "Left" | "向左 Left" |
| 👉 Right | Move hand right | "Right" | "向右 Right" |
| 👋 Forward | Move hand toward sensor | "Forward" | "向前 Forward" |
| 🤚 Backward | Move hand away from sensor | "Backward" | "向后 Backward" |
| 🔄 Clockwise | Rotate hand clockwise | "Clockwise" | "顺时针 Clockwise" |
| 🔄 Counter-clockwise | Rotate hand counter-clockwise | "AntiClockwise" | "逆时针 AntiClockwise" |
| 👏 Wave | Wave hand quickly | "Wave" | "挥动 Wave" |

### Button Functions
| Button | Function |
|--------|----------|
| **KEY1** | (User-defined) |
| **KEY2** | (User-defined) |

---

## 🔬 Technical Details

### Communication Protocols

#### I2C Configuration
```c
Speed: 100 kHz (Standard mode)
Address: 0x73 << 1 (PAJ7620U2)
Pull-up: 4.7kΩ on both SCL and SDA
```

#### SPI Configuration
```c
Mode: Mode 0 (CPOL=0, CPHA=0)
Speed: 8 MHz (Max for OLED)
Data: MSB First, 8-bit
CS: Active Low
```

#### UART Configuration
```c
Baud Rate: 115200
Data Bits: 8
Stop Bits: 1
Parity: None
Flow Control: None
```

### Timing Specifications
| Operation | Time |
|-----------|------|
| Sensor initialization | <100ms |
| Gesture detection | <50ms |
| OLED refresh | <10ms |
| Serial output | <5ms (per line) |

### Memory Usage
| Section | Size | Note |
|---------|------|------|
| Flash | ~32KB | Application code |
| SRAM | ~4KB | Variables and buffers |
| Stack | 1KB | Default |
| Heap | 512B | Minimal dynamic allocation |

---

## 🐛 Troubleshooting

### Common Issues and Solutions

#### Issue: OLED Screen Not Displaying
| Check | Solution |
|-------|----------|
| Power supply | Verify 3.3V/5V connection |
| Pin connections | Check all SPI pins (CS, DC, RST, SCK, MOSI) |
| Initialization | Reset STM32, check initialization sequence |
| Contrast | Adjust contrast command (0x81) |

#### Issue: Gesture Sensor Not Detecting
| Check | Solution |
|-------|----------|
| I2C connection | Verify SCL/SDA are connected |
| Power | Sensor needs 3.3V (not 5V) |
| Wake-up sequence | Ensure GS_WakeUp() is called twice |
| Address | Verify I2C address is 0x73 << 1 |

#### Issue: Serial Output Not Working
| Check | Solution |
|-------|----------|
| Baud rate | Set terminal to 115200 |
| USB driver | Install CH340/CP2102 driver |
| Pin connection | PA9 (TX) connected to RX of USB-UART |

### Debugging Tips
```c
// Enable printf debugging
#include "usart.h"
printf("Debug: value = %d\r\n", variable);

// LED status indicators
HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_SET);  // ON
HAL_GPIO_WritePin(LED_GPIO_Port, LED_Pin, GPIO_PIN_RESET);// OFF

// Error handling
if (status != HAL_OK) {
    printf("Error occurred!\r\n");
    Error_Handler();
}
```

---

