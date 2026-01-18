# 潘多拉STM32L475开发板 LCD 显示屏使用指南

## 📺 **LCD 硬件连接信息**

### **LCD 引脚分配**

潘多拉开发板使用的是 **TFT LCD 显示屏**，采用 **SPI 接口**通信。

| 引脚编号 | GPIO | 功能 | 说明 |
|---------|------|------|------|
| 89 | **PB3** | LCD_SPI_SCK | SPI时钟线 (SCK) |
| 91 | **PB5** | LCD_SPI_SDA | SPI数据线 (MOSI) |
| 88 | **PD7** | LCD_CS | 片选信号 (Chip Select) |
| 90 | **PB4** | LCD_WR (DC/RS) | 数据/命令选择 (Data/Command) |
| 92 | **PB6** | LCD_RESET | 复位信号 (Reset) |
| 93 | **PB7** | LCD_PWR | 电源控制 (Power Enable) |

---

## 🔌 **通信协议**

### **SPI 接口**

LCD 使用 **SPI (Serial Peripheral Interface)** 进行通信：

```
协议类型: SPI
SPI 实例: SPI1
通信模式: 4线SPI (SCK, MOSI, CS, DC/RS)
          + RESET (硬件复位)
          + PWR (电源控制)
```

**特点**：
- ✅ 单向数据传输（只发送，不接收）
- ✅ 高速传输
- ✅ 需要 DC/RS 引脚区分命令和数据
- ✅ 需要独立的 CS 片选

---

## 🎨 **LCD 控制器芯片**

根据引脚命名和接口特征，推测使用的是 **ST7789** 或 **ILI9341** 控制器：

### **可能的型号**：
1. **ST7789V** (240x240 或 240x320)
2. **ILI9341** (240x320)
3. **ST7735** (128x160 或 160x128)

**典型规格**：
- 分辨率: 240x320 像素（最常见）
- 颜色: 65K/262K RGB
- 接口: SPI
- 驱动电压: 3.3V

---

## 📐 **引脚功能说明**

### **1. PB3 - LCD_SPI_SCK (时钟)**
```c
功能: SPI 时钟信号
作用: 同步数据传输
频率: 通常 10-80 MHz
```

### **2. PB5 - LCD_SPI_SDA (数据)**
```c
功能: SPI 数据输出 (MOSI)
作用: 向 LCD 发送命令和数据
单向: 仅 MCU → LCD
```

### **3. PD7 - LCD_CS (片选)**
```c
功能: 芯片选择信号
作用: 低电平有效，选中 LCD
用途: 在多 SPI 设备时区分不同设备
```

### **4. PB4 - LCD_WR (DC/RS)**
```c
功能: 数据/命令选择
作用: 
  - 低电平 (0): 发送命令
  - 高电平 (1): 发送数据
别名: DC (Data/Command) 或 RS (Register Select)
```

### **5. PB6 - LCD_RESET**
```c
功能: 硬件复位
作用: 低电平复位 LCD 控制器
初始化: 上电后需要复位时序
```

### **6. PB7 - LCD_PWR**
```c
功能: 电源控制
作用: 控制 LCD 背光或整体电源
使用: 高电平开启，低电平关闭
```

---

## 🚀 **如何使用 LCD 显示**

### **方案 1: 使用现成的驱动库（推荐）**

正点原子（ALIENTEK）通常会提供配套的 LCD 驱动库。

#### **步骤**：

1. **下载正点原子的潘多拉开发板例程**
   - 访问: http://www.openedv.com/
   - 下载潘多拉 STM32L4 开发板资料包
   - 找到 LCD 显示例程

2. **将 LCD 驱动移植到项目中**
   ```
   需要的文件：
   - lcd.c / lcd.h          (LCD 底层驱动)
   - lcd_init.c / lcd_init.h (LCD 初始化)
   - font.c / font.h        (字体库，可选)
   ```

3. **配置 SPI 接口**
   ```c
   SPI1 配置:
   - 模式: Master (主机模式)
   - 数据位: 8-bit
   - 时钟极性: CPOL=0 或 1 (根据芯片型号)
   - 时钟相位: CPHA=0 或 1
   - 波特率: 10-40 MHz
   ```

---

### **方案 2: 使用 LVGL 图形库（推荐，现代化）**

**LVGL** (Light and Versatile Graphics Library) 是一个强大的嵌入式 GUI 库。

#### **优势**：
- ✅ 现代化 UI 组件
- ✅ 支持触摸屏
- ✅ 丰富的控件（按钮、滑块、图表等）
- ✅ 社区活跃，文档完善

#### **集成步骤**：
1. 下载 LVGL: https://lvgl.io/
2. 移植到 STM32 项目
3. 实现显示驱动接口（SPI 发送数据）
4. 配置 FreeRTOS 任务

---

### **方案 3: 从零手写驱动（学习用）**

如果想深入理解 LCD 工作原理：

#### **基本步骤**：

**1. 初始化 GPIO 和 SPI**
```c
/* GPIO 初始化 */
void LCD_GPIO_Init(void) {
    // PB3 - SCK (SPI1_SCK)
    // PB5 - MOSI (SPI1_MOSI)
    // PD7 - CS
    // PB4 - DC/RS
    // PB6 - RESET
    // PB7 - PWR
}

/* SPI 初始化 */
void LCD_SPI_Init(void) {
    // 配置 SPI1
    // 主机模式
    // 8-bit 数据
    // 时钟频率 ~20MHz
}
```

**2. LCD 硬件复位**
```c
void LCD_Reset(void) {
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);  // PWR ON
    HAL_Delay(10);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET); // RESET LOW
    HAL_Delay(10);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);   // RESET HIGH
    HAL_Delay(120);
}
```

**3. 发送命令/数据**
```c
/* 发送命令 */
void LCD_WriteCmd(uint8_t cmd) {
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, GPIO_PIN_RESET); // CS LOW
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET); // DC LOW (命令)
    HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, GPIO_PIN_SET);   // CS HIGH
}

/* 发送数据 */
void LCD_WriteData(uint8_t data) {
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, GPIO_PIN_RESET); // CS LOW
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_SET);   // DC HIGH (数据)
    HAL_SPI_Transmit(&hspi1, &data, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, GPIO_PIN_SET);   // CS HIGH
}
```

**4. 初始化序列（ST7789 示例）**
```c
void LCD_Init_ST7789(void) {
    LCD_Reset();
    
    LCD_WriteCmd(0x11);  // Sleep Out
    HAL_Delay(120);
    
    LCD_WriteCmd(0x3A);  // Pixel Format Set
    LCD_WriteData(0x55); // 16-bit/pixel (RGB565)
    
    LCD_WriteCmd(0x36);  // Memory Access Control
    LCD_WriteData(0x00); // 正常显示方向
    
    LCD_WriteCmd(0x29);  // Display ON
    HAL_Delay(10);
}
```

**5. 画点函数**
```c
void LCD_DrawPoint(uint16_t x, uint16_t y, uint16_t color) {
    LCD_SetWindow(x, y, x, y);  // 设置绘图窗口
    LCD_WriteData(color >> 8);   // 颜色高字节
    LCD_WriteData(color & 0xFF); // 颜色低字节
}
```

---

## 🎨 **显示 IMU 数据示例**

假设已经有了基本的 LCD 驱动：

```c
void Display_IMU_Data(Icm20608_Data_t *imu, Icm20608_Quaternion_t *quat) {
    char buffer[50];
    
    // 显示标题
    LCD_ShowString(10, 10, "IMU Sensor Data", WHITE, BLACK);
    
    // 显示加速度
    sprintf(buffer, "Accel X: %+.2f m/s2", imu->accel_x);
    LCD_ShowString(10, 40, buffer, YELLOW, BLACK);
    
    sprintf(buffer, "Accel Y: %+.2f m/s2", imu->accel_y);
    LCD_ShowString(10, 60, buffer, YELLOW, BLACK);
    
    sprintf(buffer, "Accel Z: %+.2f m/s2", imu->accel_z);
    LCD_ShowString(10, 80, buffer, YELLOW, BLACK);
    
    // 显示陀螺仪
    sprintf(buffer, "Gyro X: %+.2f deg/s", imu->gyro_x);
    LCD_ShowString(10, 110, buffer, CYAN, BLACK);
    
    sprintf(buffer, "Gyro Y: %+.2f deg/s", imu->gyro_y);
    LCD_ShowString(10, 130, buffer, CYAN, BLACK);
    
    sprintf(buffer, "Gyro Z: %+.2f deg/s", imu->gyro_z);
    LCD_ShowString(10, 150, buffer, CYAN, BLACK);
    
    // 显示姿态角
    sprintf(buffer, "Roll:  %+.2f deg", quat->roll);
    LCD_ShowString(10, 180, buffer, GREEN, BLACK);
    
    sprintf(buffer, "Pitch: %+.2f deg", quat->pitch);
    LCD_ShowString(10, 200, buffer, GREEN, BLACK);
    
    sprintf(buffer, "Yaw:   %+.2f deg", quat->yaw);
    LCD_ShowString(10, 220, buffer, GREEN, BLACK);
    
    // 显示倾斜状态
    if (quat->roll < -15.0f) {
        LCD_ShowString(10, 250, "Tilt: LEFT ", WHITE, GREEN);
    } else if (quat->roll > 15.0f) {
        LCD_ShowString(10, 250, "Tilt: RIGHT", WHITE, RED);
    } else {
        LCD_ShowString(10, 250, "Tilt: LEVEL", WHITE, BLUE);
    }
    
    // 显示温度
    sprintf(buffer, "Temp: %.2f C", imu->temperature);
    LCD_ShowString(10, 280, buffer, MAGENTA, BLACK);
}
```

---

## 📚 **推荐资料**

### **1. 正点原子官方资料**
- 网站: http://www.openedv.com/
- 下载: 潘多拉 STM32L4 开发板配套资料
- 内容: 原理图、例程、驱动库

### **2. LCD 控制器数据手册**
- ST7789V: https://www.st.com/
- ILI9341: https://www.ilitek.com/

### **3. LVGL 图形库**
- 官网: https://lvgl.io/
- 文档: https://docs.lvgl.io/
- GitHub: https://github.com/lvgl/lvgl

### **4. STM32 SPI 配置**
- STM32CubeMX SPI 配置教程
- HAL 库 SPI 使用手册

---

## ⚙️ **STM32CubeMX 配置步骤**

1. **配置 SPI1**
   - Mode: Full-Duplex Master
   - Data Size: 8 Bits
   - First Bit: MSB First
   - Baud Rate: 20-40 Mbits/s

2. **配置 GPIO**
   ```
   PB3 → SPI1_SCK (Alternate Function)
   PB5 → SPI1_MOSI (Alternate Function)
   PD7 → GPIO_Output (LCD_CS)
   PB4 → GPIO_Output (LCD_DC)
   PB6 → GPIO_Output (LCD_RST)
   PB7 → GPIO_Output (LCD_PWR)
   ```

3. **生成代码**
   - 选择 FreeRTOS 支持
   - 生成 HAL 库代码

---

## 🎯 **快速开始建议**

### **最简单的方案**：

1. **下载正点原子的例程代码**
   - 找到 LCD 驱动库
   - 复制到您的项目中

2. **集成到 IMU 任务**
   ```c
   void Imu_Task_Entry(void *argument) {
       LCD_Init();  // 初始化 LCD
       LCD_Clear(BLACK);  // 清屏
       
       for(;;) {
           Icm20608_ReadData(&imu_data);
           Icm20608_UpdateQuaternion(&imu_data, &quaternion, dt);
           
           Display_IMU_Data(&imu_data, &quaternion);  // 显示到 LCD
           
           osDelay(100);  // 100ms 刷新一次
       }
   }
   ```

3. **测试显示效果**
   - 编译烧录
   - 观察 LCD 显示
   - 倾斜开发板查看数据变化

---

## 📝 **总结**

| 项目 | 信息 |
|------|------|
| **LCD 接口** | SPI1 |
| **引脚** | PB3(SCK), PB5(MOSI), PD7(CS), PB4(DC), PB6(RST), PB7(PWR) |
| **控制器** | 可能是 ST7789/ILI9341 |
| **分辨率** | 预计 240x320 |
| **推荐方案** | 使用正点原子官方驱动库 |
| **高级方案** | 移植 LVGL 图形库 |

---

**下一步操作**：
1. 决定使用哪种方案（官方驱动/LVGL/手写）
2. 获取驱动代码
3. 配置 SPI1 和 GPIO
4. 集成到 IMU 任务中
5. 测试显示效果

需要我帮您配置 LCD 驱动吗？ 🎨
