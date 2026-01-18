# LCD 调试完整文档

## 📊 **当前状态**

### ✅ **已完成的工作**

1. **屏蔽了IMU详细日志输出**
   - 原来每秒输出大量传感器数据
   - 现在每10个采样周期输出一次简化状态
   - 减少串口拥塞，方便查看LCD日志

2. **增强了LCD初始化日志**
   - 详细的GPIO引脚配置信息
   - 硬件复位过程的每一步
   - SPI命令发送的完整记录
   - SPI通信错误检测

3. **优化了输出格式**
   - LCD日志使用 `[LCD]` 前缀
   - IMU简化日志使用 `[IMU]` 前缀
   - 清晰的分隔线和状态提示

---

## 📺 **LCD 型号确认**

根据潘多拉开发板的配置，LCD屏幕可能是以下型号之一：

### **方法 1: 查看硬件标签**

翻转LCD屏幕，查看背面是否有标签标注型号，常见的有：
- `ST7789V` (240×320, 最常见) ✅
- `ILI9341` (240×320)
- `ST7735` (128×160)

### **方法 2: 查看购买信息**

如果是正点原子（ALIENTEK）配套的LCD，通常是：
- **型号**: ST7789V
- **分辨率**: 240×320
- **接口**: SPI
- **颜色**: 65K RGB565

### **方法 3: 测试初始化命令**

当前驱动使用的是ST7789标准初始化序列：
```c
0x11 - Sleep Out
0x36 - Memory Access Control
0x3A - Pixel Format Set (16-bit)
0x21 - Display Inversion ON
0x29 - Display ON
```

这个序列兼容：
- ✅ ST7789V
- ✅ ILI9341
- ⚠️ ST7735 (需要修改分辨率)

---

## 🔍 **串口输出分析**

### **正常情况应该看到**：

```
========================================
[LCD] LCD Initialization Starting...
========================================
[LCD] GPIO Pin Configuration:
[LCD]   CS  (PD7): Chip Select
[LCD]   DC  (PB4): Data/Command
[LCD]   RST (PB6): Reset
[LCD]   PWR (PB7): Power Enable
[LCD]   SCK (PB3): SPI1 Clock
[LCD]   SDA (PB5): SPI1 MOSI

[LCD] Starting hardware reset sequence...
[LCD] Step 1: Turning on LCD power (PB7=HIGH)...
[LCD] LCD power ON, waiting 10ms
[LCD] Step 2: Asserting RESET (PB6=LOW)...
[LCD] RESET asserted, waiting 10ms
[LCD] Step 3: Releasing RESET (PB6=HIGH)...
[LCD] RESET released, waiting 120ms for LCD initialization
[LCD] Hardware reset sequence completed
[LCD] Sending initialization commands...
[LCD] CMD 0x11: Sleep Out
[LCD] Waiting 120ms after Sleep Out
[LCD] CMD 0x36: Memory Data Access Control (0x00)
[LCD] CMD 0x3A: Pixel Format = 16-bit/pixel (0x55)
[LCD] CMD 0x21: Display Inversion ON
[LCD] CMD 0x29: Display ON
[LCD] Waiting 10ms after Display ON
[LCD] Clearing screen to BLACK...
[LCD] ========================================
[LCD] LCD Initialization COMPLETED!
[LCD] ========================================

[IMU Task] LCD initialized
[IMU Task] I2C3 initialized
...
[IMU] Sample #10 - Roll: +0.1 deg
[IMU] Sample #20 - Roll: +0.2 deg
```

### **如果看到SPI错误**：

```
[LCD] [ERROR] SPI Transmit failed for CMD 0x11 (Status: 1)
```

**可能原因**：
1. SPI引脚连接错误（PB3, PB5）
2. SPI时钟未使能
3. 硬件连接不良

---

## ⚡ **当前驱动配置**

### **SPI1 配置**：
```
模式: Full-Duplex Master
数据位: 8-bit
时钟极性: Low (CPOL=0)
时钟相位: 1 Edge (CPHA=0)
波特率: Prescaler 2 (约 40MHz)
首位: MSB First
CS: 软件控制
```

### **LCD GPIO 配置**：
| 引脚 | 功能 | 初始状态 |
|------|------|---------|
| PD7 | CS (片选) | HIGH (空闲) |
| PB4 | DC (数据/命令) | - |
| PB6 | RST (复位) | HIGH (运行) |
| PB7 | PWR (电源) | HIGH (开启) |
| PB3 | SCK (时钟) | SPI控制 |
| PB5 | MOSI (数据) | SPI控制 |

---

## 🛠️ **问题诊断流程**

### **步骤 1: 检查串口输出**

连接串口（115200 baud），复位开发板，观察输出：

#### ✅ **情况A: 看到完整的LCD初始化日志，无错误**
- 说明程序正常运行
- SPI通信成功
- 继续检查步骤 2

#### ❌ **情况B: 看到SPI错误**
```
[LCD] [ERROR] SPI Transmit failed for CMD 0x11 (Status: 1)
```
- **检查SPI引脚连接**：
  - PB3 → LCD SCK
  - PB5 → LCD MOSI/SDA
- **检查SPI时钟**：确认`HAL_SPI_MODULE_ENABLED`已启用
- **尝试降低SPI速度**：将`BaudRatePrescaler`从`2`改为`4`或`8`

#### ❌ **情况C: 没有LCD日志，程序运行但只有IMU日志**
- LCD初始化可能崩溃
- 检查`Imu_Task_Init()`是否被调用
- 检查FreeRTOS堆空间是否足够

#### ❌ **情况D: 完全没有输出**
- 程序未运行
- 检查固件是否烧录成功
- 检查串口连接和波特率

---

### **步骤 2: 检查LCD屏幕**

#### ✅ **情况A: 屏幕显示黑色背景 + 白色/彩色文字**
- **恭喜！LCD正常工作！**
- 应该能看到：
  ```
  IMU Sensor Monitor
  --------------------
  Accel: X:+1.86 Y:+1.65 Z:+9.99
  Gyro:  X:+0.1 Y:-0.1 Z:+0.0
  Angle: R:+0.1 P:-0.6 Y:+0.0
  Tilt:  LEVEL
  Temp:  29.2C
  Count: 123
  ```

#### ⚠️ **情况B: 屏幕发白/发灰，无内容**
- **背光工作，但无数据**
- 可能原因：
  1. SPI通信失败（检查串口是否有错误）
  2. LCD控制器型号不匹配
  3. 初始化命令不正确
- **解决方案**：
  - 检查串口日志中的SPI错误
  - 确认LCD型号
  - 尝试其他初始化序列

#### ❌ **情况C: 屏幕完全黑屏，无反应**
- **背光未工作**
- 检查清单：
  1. LCD VCC 连接到 3.3V
  2. LCD GND 连接到 GND
  3. LCD 背光引脚连接到 PB7
  4. 用万用表测量 PB7 电压（应该是 3.3V）
  5. 某些LCD需要外接电阻（通常 100Ω - 1KΩ）

---

### **步骤 3: 硬件电压测量**

使用万用表直流档测量（相对于GND）：

| 测量点 | 预期电压 | 说明 |
|--------|---------|------|
| **PB7** | **3.3V** | 背光电源，必须为高 |
| **PB6** | **3.3V** | 复位完成后为高 |
| **PD7** | **3.3V** | 空闲时CS为高 |
| **PB4** | **跳变** | 数据传输时跳变 |
| **PB3** | **跳变** | SPI时钟，快速跳变 |
| **LCD VCC** | **3.3V** | LCD电源 |

---

## 🔧 **驱动适配指南**

### **如果LCD型号不匹配**

#### **方案 1: ST7735 (128×160)**

修改 `lcd.h`:
```c
#define LCD_WIDTH       128
#define LCD_HEIGHT      160
```

修改 `lcd.c` 中的 `LCD_Init()`:
```c
void LCD_Init(void)
{
    LCD_Reset();
    
    LCD_WriteCmd(0x11);  // Sleep out
    HAL_Delay(120);
    
    LCD_WriteCmd(0xB1);  // Frame rate control
    LCD_WriteData(0x01); LCD_WriteData(0x2C); LCD_WriteData(0x2D);
    
    LCD_WriteCmd(0xB2);  // Frame rate control
    LCD_WriteData(0x01); LCD_WriteData(0x2C); LCD_WriteData(0x2D);
    
    LCD_WriteCmd(0xB3);  // Frame rate control
    LCD_WriteData(0x01); LCD_WriteData(0x2C); LCD_WriteData(0x2D);
    LCD_WriteData(0x01); LCD_WriteData(0x2C); LCD_WriteData(0x2D);
    
    LCD_WriteCmd(0xB4);  // Display inversion
    LCD_WriteData(0x07);
    
    LCD_WriteCmd(0x3A);  // Pixel format
    LCD_WriteData(0x05);  // 16-bit
    
    LCD_WriteCmd(0x29);  // Display on
    HAL_Delay(10);
    
    LCD_Clear(BLACK);
}
```

#### **方案 2: ILI9341 (240×320)**

当前驱动已兼容，如果不工作，尝试修改`LCD_Init()`:
```c
void LCD_Init(void)
{
    LCD_Reset();
    
    LCD_WriteCmd(0xCB);  // Power control A
    LCD_WriteData(0x39); LCD_WriteData(0x2C); LCD_WriteData(0x00);
    LCD_WriteData(0x34); LCD_WriteData(0x02);
    
    LCD_WriteCmd(0xCF);  // Power control B
    LCD_WriteData(0x00); LCD_WriteData(0xC1); LCD_WriteData(0x30);
    
    LCD_WriteCmd(0xE8);  // Driver timing control A
    LCD_WriteData(0x85); LCD_WriteData(0x00); LCD_WriteData(0x78);
    
    LCD_WriteCmd(0x11);  // Sleep out
    HAL_Delay(120);
    
    LCD_WriteCmd(0x3A);  // Pixel format
    LCD_WriteData(0x55);  // 16-bit
    
    LCD_WriteCmd(0x29);  // Display on
    HAL_Delay(10);
    
    LCD_Clear(BLACK);
}
```

---

## 📋 **完整检查清单**

### **硬件连接**

- [ ] LCD VCC → STM32 3.3V
- [ ] LCD GND → STM32 GND
- [ ] LCD SCK → PB3
- [ ] LCD SDA/MOSI → PB5
- [ ] LCD CS → PD7
- [ ] LCD DC/RS → PB4
- [ ] LCD RST → PB6
- [ ] LCD BL/LED → PB7 (背光)
- [ ] 所有连接牢固无松动

### **软件配置**

- [ ] `HAL_SPI_MODULE_ENABLED` 已启用
- [ ] `MX_SPI1_Init()` 在main中调用
- [ ] SPI1 配置正确（8-bit, Master, MSB First）
- [ ] GPIO配置正确（PB3, PB5为SPI; PD7, PB4, PB6, PB7为Output）
- [ ] FreeRTOS堆空间足够（20000 bytes）

### **测试验证**

- [ ] 串口能正常输出（115200 baud）
- [ ] 能看到LCD初始化日志
- [ ] 无SPI错误信息
- [ ] PB7测量电压为3.3V
- [ ] LCD屏幕有背光
- [ ] LCD屏幕显示内容

---

## 📊 **当前日志输出格式**

### **启动阶段**：
```
[Main] System initialized
[Main] Initializing FreeRTOS kernel...
[Main] Creating FreeRTOS tasks...
[FreeRTOS] ledTask created successfully
[FreeRTOS] imuTask created successfully
[Main] Starting FreeRTOS scheduler...

[IMU Task] Initializing LCD display...
[LCD] LCD Initialization Starting...
[LCD] GPIO Pin Configuration:...
[LCD] LCD Initialization COMPLETED!
[IMU Task] LCD initialized
```

### **运行阶段**（每10个采样周期）：
```
[IMU] Sample #10 - Roll: +0.1 deg
[IMU] Sample #20 - Roll: -0.3 deg
[IMU] Sample #30 - Roll: +1.2 deg
```

### **倾斜检测**（状态变化时）：
```
[IMU] ** TILT: LEVEL **    (Roll在±15度内)
[IMU] ** TILT: LEFT **     (Roll < -15度)
[IMU] ** TILT: RIGHT **    (Roll > +15度)
```

---

## 🎯 **下一步操作**

1. **连接串口**，波特率115200
2. **复位开发板**
3. **观察串口输出**，对照上面的正常日志
4. **检查LCD屏幕**，应该显示IMU数据
5. **将串口输出发给我**，我会帮您分析问题

---

## 📞 **报告问题时请提供**

1. **完整的串口输出**（从启动到运行的所有日志）
2. **LCD屏幕状态描述**：
   - 完全黑屏（无背光）
   - 发白/发灰（有背光无内容）
   - 显示内容但异常
   - 正常显示
3. **LCD型号**（如果知道的话）
4. **PB7电压测量结果**（如果有万用表）

---

**祝调试顺利！如有问题随时反馈！** 🚀
