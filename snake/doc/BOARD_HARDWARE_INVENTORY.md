# Pandora STM32L4 Development Board - Hardware Resource Inventory

**Board Name**: ALIENTEK Pandora STM32L475 Development Board  
**Board Version**: V3.4 / V2.4  
**Manufacturer**: Guangzhou Alientek Electronics Technology Co., Ltd.  
**Generated Date**: 2026-01-18

---

## 📋 Table of Contents

1. [Main MCU](#main-mcu)
2. [Wireless & Connectivity](#wireless--connectivity)
3. [Display & Interface](#display--interface)
4. [Sensors](#sensors)
5. [Storage](#storage)
6. [Audio](#audio)
7. [User Interface](#user-interface)
8. [Motor & Actuators](#motor--actuators)
9. [Power Management](#power-management)
10. [Debug & Programming](#debug--programming)
11. [Expansion Interfaces](#expansion-interfaces)
12. [GPIO Resources](#gpio-resources)

---

## 🔷 Main MCU

### STM32L475VET6

**Specifications**:
- **Core**: ARM Cortex-M4 with FPU
- **Frequency**: 80 MHz
- **Flash**: 512 KB
- **RAM**: 96 KB + 32 KB (RAM2)
- **Package**: LQFP100
- **Voltage**: 1.71V - 3.6V

**Key Features**:
- ✅ Ultra-low-power consumption
- ✅ Rich peripheral interfaces
- ✅ Hardware FPU for DSP operations
- ✅ Multiple low-power modes

---

## 📡 Wireless & Connectivity

### 1. WiFi Module ⭐

**Chip**: AP6181 (or compatible)  
**Interface**: SDIO  
**Protocols**: 802.11 b/g/n  
**Frequency**: 2.4 GHz

**Pin Assignments**:
| Pin | Function | Description |
|-----|----------|-------------|
| PC8 | SDIO_D0 | Data line 0 |
| PC9 | SDIO_D1 | Data line 1 |
| PC10 | SDIO_D2 | Data line 2 |
| PC11 | SDIO_D3 | Data line 3 |
| PC12 | SDIO_CLK | Clock line |
| PD2 | SDIO_CMD | Command line |
| PD1 | WIFI_REG_ON | Power control |
| PC5 | WIFI_INT | Interrupt (WL_HOST_WAKE) |

**Status**: ✅ **WiFi chip included**

---

### 2. Bluetooth Module ⭐

**Status**: ❌ **No dedicated Bluetooth chip**

**Notes**:
- The board does **NOT** have a built-in Bluetooth chip
- The WIRELESS interface can support external NRF24L01 modules
- For Bluetooth, external modules must be used via:
  - ATK-MODULE interface (UART)
  - WIRELESS interface (SPI)

---

### 3. WIRELESS Interface (NRF24L01)

**Interface**: SPI2  
**Purpose**: External wireless module expansion (NRF24L01/NRF24L01+)

**Pin Assignments**:
| Pin | Function | Description |
|-----|----------|-------------|
| PB13 | SPI2_SCK | Clock |
| PB14 | SPI2_MISO | Data input |
| PB15 | SPI2_MOSI | Data output |
| PD5 | NRF_CS | Chip select |
| PD4 | NRF_CE | Chip enable |
| PD3 | NRF_IRQ | Interrupt |

**Status**: 🔌 Interface available (module not included)

---

## 🖥️ Display & Interface

### 1. TFT LCD Display

**Specifications**:
- **Interface**: SPI
- **Controller**: ST7789 (or compatible)
- **Resolution**: Typical 240x240 or 240x320
- **Colors**: 65K (16-bit)

**Pin Assignments**:
| Pin | Function | Description |
|-----|----------|-------------|
| PB3 | LCD_SPI_SCK | Clock |
| PB5 | LCD_SPI_SDA | Data |
| PB4 | LCD_WR | Write/RS control |
| PD7 | LCD_CS | Chip select |
| PB6 | LCD_RESET | Reset |
| PB7 | LCD_PWR | Power control |

**Features**:
- ✅ Hardware SPI interface
- ✅ Software power control
- ✅ Full color display

---

### 2. USB Interface

**Type**: USB OTG (On-The-Go)  
**Pin Assignments**:
| Pin | Function |
|-----|----------|
| PA11 | USB_D- |
| PA12 | USB_D+ |

**Capabilities**:
- ✅ USB Device mode
- ✅ USB Host mode
- ✅ USB communication
- ✅ Firmware upgrade

---

## 📡 Sensors

### 1. ICM20608 (6-Axis IMU) ⭐

**Type**: 6-axis accelerometer and gyroscope  
**Interface**: I2C (IIC_SCL1/SDA)  
**Features**:
- 3-axis accelerometer
- 3-axis gyroscope
- Motion detection
- Temperature sensor

**Pin Assignments**:
| Pin | Function |
|-----|----------|
| PC0 | IIC_SCL1 |
| PC1 | IIC_SDA |
| PD0 | ICM_INT (interrupt) |

**I2C Address**: 0x68 or 0x69

---

### 2. AP3216C (Ambient Light & Proximity)

**Type**: 3-in-1 sensor  
**Interface**: I2C (IIC_SCL1/SDA)  
**Features**:
- Ambient light sensor (ALS)
- Proximity sensor (PS)
- Infrared LED driver

**Pin Assignments**:
| Pin | Function |
|-----|----------|
| PC0 | IIC_SCL1 |
| PC1 | IIC_SDA |
| PD11 | AP_INT (interrupt) |

---

### 3. AHT10 (Temperature & Humidity)

**Type**: Temperature and humidity sensor  
**Interface**: I2C (IIC_SCL2/SDA)  
**Features**:
- High-precision temperature measurement
- High-precision humidity measurement

**Pin Assignments**:
| Pin | Function |
|-----|----------|
| PD6 | IIC_SCL2 |
| PC1 | IIC_SDA (shared) |

**Note**: ⚠️ AHT10 uses separate SCL line (PD6), but shares SDA (PC1)

---

## 💾 Storage

### 1. W25Q128 (QSPI Flash) ⭐

**Capacity**: 128 Mbit (16 MB)  
**Interface**: QSPI (Quad SPI)  
**Speed**: Up to 104 MHz

**Pin Assignments**:
| Pin | Function |
|-----|----------|
| PE10 | QSPI_CLK |
| PE11 | QSPI_NCS |
| PE12 | QSPI_IO0 (SI) |
| PE13 | QSPI_IO1 (SO) |
| PE14 | QSPI_IO2 (WP#) |
| PE15 | QSPI_IO3 (HOLD) |

**Features**:
- ✅ High-speed QSPI interface
- ✅ Large capacity for data storage
- ✅ Low power consumption

---

### 2. TF Card Slot (MicroSD)

**Interface**: SPI1  
**Supported**: MicroSD/TF cards (FAT32)

**Pin Assignments**:
| Pin | Function |
|-----|----------|
| PA5 | SPI1_SCK |
| PA6 | SPI1_MISO (DAT0) |
| PA7 | SPI1_MOSI (CMD) |
| PC3 | SD_CS (CS/DATA3) |

**Features**:
- ✅ Standard TF card interface
- ✅ SPI mode communication
- ✅ FatFS file system support

---

## 🔊 Audio

### ES8388 (Audio Codec) ⭐

**Type**: High-performance stereo audio codec  
**Interface**: SAI (Serial Audio Interface) + I2C

**Features**:
- 2 ADC channels (stereo input)
- 2 DAC channels (stereo output)
- Built-in microphone amplifier
- Built-in headphone amplifier
- Low power consumption

**Pin Assignments**:

**SAI Interface** (Audio data):
| Pin | Function |
|-----|----------|
| PE2 | SAI1_MCLK_A |
| PE5 | SAI1_SCK_A |
| PE4 | SAI1_FS_A |
| PE6 | SAI1_SD_A (DSDIN) |
| PE3 | SAI1_SD_B (ASDOUT) |

**I2C Interface** (Control):
| Pin | Function |
|-----|----------|
| PC0 | IIC_SCL1 |
| PC1 | IIC_SDA |

**Power Control**:
| Pin | Function |
|-----|----------|
| PA15 | AUDIO_PWR (RT9193-3.3 enable) |

**Note**: ⚠️ Must enable AUDIO_PWR (PA15) before using audio functions

---

## 🎮 User Interface

### 1. RGB LED

**Type**: Common anode RGB LED  
**Colors**: Red, Green, Blue

**Pin Assignments**:
| Pin | Color | Control |
|-----|-------|---------|
| PE7 | LED_R | Red |
| PE8 | LED_G | Green |
| PE9 | LED_B | Blue |

**Control**: Active low (0 = ON, 1 = OFF)

---

### 2. Buttons

**Count**: 4 push buttons

| Button | Pin | Function |
|--------|-----|----------|
| KEY0 | PD10 | User button |
| KEY1 | PD9 | User button |
| KEY2 | PD8 | User button |
| WK_UP | PC13 | Wake-up button |
| RESET | NRST | System reset |

**Features**:
- ✅ KEY0/1/2: Independent GPIO control
- ✅ WK_UP: Can be used for standby wake-up
- ✅ RESET: Hardware reset

---

### 3. Buzzer

**Type**: Passive buzzer  
**Pin**: PB2 (BEEP)  
**Control**: PWM or GPIO

---

### 4. Infrared (IR)

**IR Transmitter**:
- Pin: PB0 (EMISSION)
- Function: Infrared signal transmission

**IR Receiver**:
- Pin: PB1 (RECEPTION)
- Function: Infrared signal reception

**Applications**:
- Remote control
- IR communication
- IR proximity detection

---

## 🔧 Motor & Actuators

### Motor Driver (TC214B)

**Type**: Dual DC motor driver  
**Chip**: TC214B H-bridge driver

**Pin Assignments**:
| Pin | Function | Description |
|-----|----------|-------------|
| PA0 | MOTOR_B | Motor B control (IB) |
| PA1 | MOTOR_A | Motor A control (IA) |

**Features**:
- ✅ Drive 2 DC motors
- ✅ PWM speed control
- ✅ Bi-directional control

---

## ⚡ Power Management

### 1. Main Power

- **Input**: USB 5V or external 5V
- **Operating Voltage**: 3.3V (regulated)

### 2. Power Control

**Audio Power**:
- Chip: RT9193-3.3 LDO regulator
- Enable: PA15 (AUDIO_PWR)
- Purpose: Dedicated clean power for audio codec

**Display Power**:
- Control: PB7 (LCD_PWR)
- Purpose: LCD backlight and power control

---

## 🛠️ Debug & Programming

### ST-LINK V2.1 (On-board)

**Interface**: SWD (Serial Wire Debug)  
**Features**:
- ✅ Program download
- ✅ Real-time debugging
- ✅ Serial port communication (Virtual COM)

**Pin Assignments**:
| Pin | Function |
|-----|----------|
| PA13 | T_JTMS (SWDIO) |
| PA14 | T_JTCK (SWCLK) |

**UART Connection** (configurable):
| Pin | Function |
|-----|----------|
| PA9 | UART1_TX → ST-LINK RXD |
| PA10 | UART1_RX → ST-LINK TXD |

**Note**: UART1 connection to ST-LINK is configurable via solder jumpers

---

## 🔌 Expansion Interfaces

### 1. ATK-MODULE Interface

**Purpose**: ALIENTEK module expansion  
**Interface**: UART (GBC compatible)

**Pin Assignments**:
| Pin | Function |
|-----|----------|
| PA2 | GBC_RX |
| PA3 | GBC_TX |
| PE0 | GBC_LED |
| PE1 | GBC_KEY |

**Compatible Modules**:
- Bluetooth modules
- WiFi modules
- GPS modules
- Other UART-based modules

---

### 2. Independent GPIO

**Available Independent GPIOs**:

| Pin | Independent | Notes |
|-----|-------------|-------|
| PA4 | ✅ Yes | Fully independent |
| PA8 | ✅ Yes | Fully independent |
| PA9 | ✅ Yes | If ST-LINK UART not used |
| PA10 | ✅ Yes | If ST-LINK UART not used |
| PB8 | ✅ Yes | Fully independent |
| PB9 | ✅ Yes | Fully independent |
| PB10 | ✅ Yes | Fully independent |
| PB11 | ✅ Yes | Fully independent |
| PB12 | ✅ Yes | Fully independent |
| PB13 | ✅ Yes | If WIRELESS not used |
| PB14 | ✅ Yes | If WIRELESS not used |
| PB15 | ✅ Yes | If WIRELESS not used |
| PC2 | ✅ Yes | Fully independent |
| PC4 | ✅ Yes | Fully independent |
| PC6 | ✅ Yes | Fully independent |
| PC7 | ✅ Yes | Fully independent |
| PC13 | ✅ Yes | If WK_UP not pressed |
| PD3 | ✅ Yes | If WIRELESS not used |
| PD4 | ✅ Yes | If WIRELESS not used |
| PD5 | ✅ Yes | If WIRELESS not used |
| PD8 | ✅ Yes | If KEY2 not pressed |
| PD9 | ✅ Yes | If KEY1 not pressed |
| PD10 | ✅ Yes | If KEY0 not pressed |
| PD11-15 | ✅ Yes | Fully independent |
| PE0 | ✅ Yes | If ATK-MODULE not used |
| PE1 | ✅ Yes | If ATK-MODULE not used |

**Total**: ~30+ independent GPIOs available

---

## 📊 Communication Interfaces

### Summary Table

| Interface | Instance | Usage |
|-----------|----------|-------|
| **I2C** | I2C1 (PC0/PC1) | ES8388, AP3216C, ICM20608 |
| **I2C** | I2C2 (PD6/PC1) | AHT10 |
| **SPI** | SPI1 (PA5/6/7) | TF Card |
| **SPI** | SPI2 (PB13/14/15) | WIRELESS (NRF24L01) |
| **SPI** | SPI3 (PB3/4/5) | LCD Display |
| **QSPI** | QSPI (PE10-15) | W25Q128 Flash |
| **SDIO** | SDIO (PC8-12, PD2) | WiFi Module |
| **SAI** | SAI1 (PE2-6) | ES8388 Audio |
| **UART** | UART1 (PA9/10) | Debug / ST-LINK |
| **UART** | UART2 (PA2/3) | ATK-MODULE |
| **USB** | USB_OTG (PA11/12) | USB communication |

---

## 🎯 Key Features Summary

### ✅ What the Board HAS

| Category | Component | Status |
|----------|-----------|--------|
| **WiFi** | AP6181 (SDIO) | ✅ **YES** |
| **Bluetooth** | N/A | ❌ **NO** |
| **IMU** | ICM20608 | ✅ YES |
| **Light Sensor** | AP3216C | ✅ YES |
| **Temp/Humidity** | AHT10 | ✅ YES |
| **Audio Codec** | ES8388 | ✅ YES |
| **Flash** | W25Q128 (16MB) | ✅ YES |
| **TF Card** | MicroSD slot | ✅ YES |
| **LCD** | TFT display | ✅ YES |
| **Motor Driver** | TC214B | ✅ YES |
| **RGB LED** | 1x RGB | ✅ YES |
| **Buttons** | 4 buttons | ✅ YES |
| **IR** | TX + RX | ✅ YES |
| **Buzzer** | Passive | ✅ YES |
| **USB** | USB OTG | ✅ YES |
| **Debug** | ST-LINK V2.1 | ✅ YES |

---

## 📐 Pin Distribution

### By Peripheral Category

| Category | Pin Count | Dedicated/Shared |
|----------|-----------|------------------|
| WiFi (SDIO) | 8 pins | Dedicated |
| Audio (SAI) | 5 pins | Dedicated |
| LCD (SPI) | 6 pins | Dedicated |
| Flash (QSPI) | 6 pins | Dedicated |
| TF Card (SPI1) | 4 pins | Dedicated |
| Sensors (I2C) | 4 pins | Shared bus |
| Motor | 2 pins | Dedicated |
| RGB LED | 3 pins | Dedicated |
| IR | 2 pins | Dedicated |
| Buzzer | 1 pin | Dedicated |
| USB | 2 pins | Dedicated |
| Debug (SWD) | 2 pins | Dedicated |
| **Expansion** | 30+ pins | Available |

---

## 🔋 Power Specifications

| Parameter | Value |
|-----------|-------|
| **Input Voltage** | 5V DC (USB or external) |
| **Logic Voltage** | 3.3V |
| **MCU Operating** | 1.71V - 3.6V |
| **Current Consumption** | Varies by mode (μA to mA) |
| **Low Power Modes** | Multiple sleep/standby modes |

---

## 📦 Package Contents

### On-Board Components

1. ✅ STM32L475VET6 MCU
2. ✅ WiFi module (AP6181)
3. ✅ ICM20608 (IMU)
4. ✅ AP3216C (light/proximity)
5. ✅ AHT10 (temp/humidity)
6. ✅ ES8388 (audio codec)
7. ✅ W25Q128 (16MB flash)
8. ✅ TFT LCD display
9. ✅ ST-LINK V2.1 debugger
10. ✅ Motor driver (TC214B)
11. ✅ RGB LED, buttons, buzzer
12. ✅ IR transmitter/receiver
13. ✅ TF card slot
14. ✅ USB OTG port

### External Modules (Optional)

- ❌ Bluetooth module (not included, use ATK-MODULE)
- ❌ NRF24L01 (not included, use WIRELESS interface)

---

## 🎓 Application Scenarios

### Suitable For

1. ✅ **IoT Projects**
   - WiFi connectivity
   - Sensor data collection
   - Cloud communication

2. ✅ **Motion Tracking**
   - IMU-based applications
   - Tilt detection
   - Gesture recognition

3. ✅ **Audio Applications**
   - Music playback
   - Voice recording
   - Audio processing

4. ✅ **Display Projects**
   - GUI applications
   - Data visualization
   - Game development

5. ✅ **Motor Control**
   - Robot control
   - Automation projects

6. ✅ **Learning & Education**
   - Embedded systems learning
   - STM32 development
   - Sensor integration

---

## 📚 Documentation Files

Available in `resource/` directory:

1. **Pandora_STM32L4_Board_V3.4_sch.pdf**
   - Complete schematic diagram
   - Component values
   - Connection details

2. **Pandora_STM32L4_Board_V3.4_元器件位置.pdf**
   - Component placement
   - PCB layout
   - Physical locations

3. **潘多拉STM32L4开发板IO引脚分配表.xlsx**
   - Pin assignment table
   - IO resource allocation
   - Usage notes

---

## ⚠️ Important Notes

### 1. I2C Bus Sharing

- **IIC_SCL1 (PC0)**: ES8388, AP3216C, ICM20608
- **IIC_SDA (PC1)**: ES8388, AP3216C, ICM20608, AHT10
- **IIC_SCL2 (PD6)**: AHT10 only

⚠️ AHT10 has its own SCL line but shares the SDA line!

### 2. Power Control

- **Audio**: Must enable PA15 (AUDIO_PWR) before using ES8388
- **LCD**: Must enable PB7 (LCD_PWR) for display operation

### 3. Debug Configuration

- UART1 can be disconnected from ST-LINK via jumpers
- When disconnected, PA9/PA10 become fully independent

### 4. Bluetooth

- ❌ No built-in Bluetooth chip
- Use external modules via:
  - ATK-MODULE interface (UART)
  - WIRELESS interface (SPI)

---

## 🔗 Quick Reference Links

### Manufacturer

- **Company**: Guangzhou Alientek Electronics Technology Co., Ltd.
- **Phone**: 020-38271790
- **Fax**: 020-36773971
- **Website**: www.alientek.com
- **Forum**: www.openedv.com
- **Taobao**: 
  - shop62103354.taobao.com
  - shop62057469.taobao.com

---

## 📊 Summary Statistics

| Category | Count |
|----------|-------|
| **Total ICs** | 8+ major chips |
| **Sensors** | 3 (IMU, Light, Temp/Humidity) |
| **Communication** | 5 interfaces (WiFi, USB, 3x expansion) |
| **Storage** | 2 (Flash + TF card) |
| **Display** | 1 TFT LCD |
| **Audio** | 1 stereo codec |
| **User Interface** | 1 RGB LED + 4 buttons + 1 buzzer |
| **Motor Drivers** | 1 (dual channel) |
| **Independent GPIO** | 30+ pins |

---

**Generated**: 2026-01-18  
**Board Version**: V3.4  
**Document Version**: 1.0

---

## 🎯 Quick Answer to Your Questions

### ❓ Does it have Bluetooth?

**Answer**: ❌ **NO built-in Bluetooth chip**

- The board does NOT include a dedicated Bluetooth module
- You can add external Bluetooth via:
  - ATK-MODULE interface (UART-based modules)
  - WIRELESS interface (SPI-based modules)

### ❓ Does it have WiFi?

**Answer**: ✅ **YES - AP6181 WiFi module**

- Built-in WiFi module (AP6181 or compatible)
- Interface: SDIO
- Protocols: 802.11 b/g/n
- Frequency: 2.4 GHz
- Fully integrated on board

### ❓ What chips are on board?

**Main Chips**:
1. STM32L475VET6 - Main MCU
2. AP6181 - WiFi module ⭐
3. ICM20608 - 6-axis IMU
4. AP3216C - Light/proximity sensor
5. AHT10 - Temperature/humidity sensor
6. ES8388 - Audio codec
7. W25Q128 - 16MB Flash memory
8. TC214B - Motor driver

### ❓ What functional modules?

**Modules**:
- ✅ WiFi connectivity
- ✅ Motion sensing (IMU)
- ✅ Environmental sensing (light, temp, humidity)
- ✅ Audio input/output (codec)
- ✅ Data storage (Flash + TF card)
- ✅ Display (TFT LCD)
- ✅ Motor control (dual DC motors)
- ✅ User interface (RGB LED, buttons, buzzer)
- ✅ Infrared TX/RX
- ✅ USB communication
- ✅ On-board debugger

**Expansion**:
- 🔌 ATK-MODULE interface (for external modules)
- 🔌 WIRELESS interface (for NRF24L01 etc.)
- 🔌 30+ independent GPIO pins

---

**Board is ready for IoT, sensor, audio, and display projects! 🚀**
