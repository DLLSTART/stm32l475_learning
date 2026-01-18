# LCD GUI 配置问题诊断报告

## ❌ **当前问题**

### **主要问题：缺少 SPI HAL 驱动文件**

编译失败，错误信息：
```
fatal error: stm32l4xx_hal_spi.h: No such file or directory
```

### **原因分析**

您在 STM32CubeMX 中配置了 SPI1 的引脚（PB3, PB5），但**没有启用 SPI1 外设**，导致：

1. ❌ 没有生成 `stm32l4xx_hal_spi.h`
2. ❌ 没有生成 `stm32l4xx_hal_spi.c`  
3. ❌ GPIO 配置了但 SPI 外设未初始化

---

## ✅ **解决方案：重新配置 STM32CubeMX**

### **步骤 1: 打开 STM32CubeMX 项目**

1. 打开 `snake.ioc` 文件
2. 进入图形化配置界面

---

### **步骤 2: 启用 SPI1 外设**

#### **2.1 在 Pinout & Configuration 中找到 SPI1**

1. 左侧导航栏：`Connectivity` → `SPI1`
2. 点击 `SPI1`

#### **2.2 配置 SPI1 模式**

```
Mode: Full-Duplex Master
Hardware NSS Signal: Disable
```

#### **2.3 配置 SPI1 参数**

在 `Parameter Settings` 标签中：

| 参数 | 值 | 说明 |
|------|---|------|
| Frame Format | Motorola | 标准 SPI |
| Data Size | 8 Bits | 8位数据 |
| First Bit | MSB First | 高位在前 |
| **Prescaler** | **2** | 波特率=80MHz/2=40MHz |
| Clock Polarity (CPOL) | Low | 空闲时低电平 |
| Clock Phase (CPHA) | 1 Edge | 第一个边沿采样 |
| CRC Calculation | Disabled | 不使用 CRC |
| NSS Signal Type | Software | 软件控制CS |

---

### **步骤 3: 配置 GPIO 引脚**

#### **3.1 SPI1 引脚（自动配置）**

启用 SPI1 后，以下引脚会自动配置：

| 引脚 | 功能 | 说明 |
|------|------|------|
| PB3 | SPI1_SCK | 时钟线 |
| PB5 | SPI1_MOSI | 数据输出 |

#### **3.2 LCD 控制引脚（手动配置）**

需要手动配置以下 GPIO 为输出：

| 引脚 | 标签名 | GPIO Mode | 说明 |
|------|--------|-----------|------|
| PD7 | LCD_CS | GPIO_Output | 片选 |
| PB4 | LCD_DC | GPIO_Output | 数据/命令 |
| PB6 | LCD_RST | GPIO_Output | 复位 |
| PB7 | LCD_PWR | GPIO_Output | 电源 |

**配置方法**：
1. 在引脚图中点击对应引脚
2. 选择 `GPIO_Output`
3. 在右侧 `User Label` 中填入标签名（如 `LCD_CS`）

#### **3.3 GPIO 初始状态**

在 `GPIO Settings` 中为每个引脚设置：

| 引脚 | GPIO output level | GPIO mode | GPIO Pull-up/Pull-down | Maximum output speed |
|------|-------------------|-----------|------------------------|---------------------|
| PD7 (CS) | Low | Output Push Pull | No pull-up and no pull-down | Low |
| PB4 (DC) | Low | Output Push Pull | No pull-up and no pull-down | Low |
| PB6 (RST) | Low | Output Push Pull | No pull-up and no pull-down | Low |
| PB7 (PWR) | Low | Output Push Pull | No pull-up and no pull-down | Low |

---

### **步骤 4: 生成代码**

1. 点击顶部菜单：`Project` → `Generate Code`
2. 等待代码生成完成
3. **重要**：选择 `Open Folder` 查看生成的文件

---

### **步骤 5: 验证生成的文件**

检查以下文件是否已生成：

#### **✅ 必须存在的文件**：

```
snake/Drivers/STM32L4xx_HAL_Driver/Inc/stm32l4xx_hal_spi.h
snake/Drivers/STM32L4xx_HAL_Driver/Src/stm32l4xx_hal_spi.c
snake/Core/Src/spi.c  (可能叫 stm32l4xx_hal_msp.c 中包含 SPI 初始化)
snake/Core/Inc/spi.h
```

#### **✅ main.c 中应该包含**：

```c
#include "spi.h"

int main(void) {
    // ...
    MX_GPIO_Init();
    MX_SPI1_Init();  // 这一行必须存在
    // ...
}
```

---

## 📋 **完整配置检查清单**

### **在 STM32CubeMX 中检查**

- [ ] SPI1 已启用 (`Connectivity` → `SPI1`)
- [ ] SPI1 模式设置为 `Full-Duplex Master`
- [ ] PB3 显示为 `SPI1_SCK`（蓝色或绿色）
- [ ] PB5 显示为 `SPI1_MOSI`（蓝色或绿色）
- [ ] PD7 设置为 `GPIO_Output`，User Label = `LCD_CS`
- [ ] PB4 设置为 `GPIO_Output`，User Label = `LCD_DC`
- [ ] PB6 设置为 `GPIO_Output`，User Label = `LCD_RST`
- [ ] PB7 设置为 `GPIO_Output`，User Label = `LCD_PWR`
- [ ] 已点击 `Generate Code`

### **在代码中检查**

- [ ] `stm32l4xx_hal_spi.c` 文件存在于 `Drivers/STM32L4xx_HAL_Driver/Src/`
- [ ] `stm32l4xx_hal_spi.h` 文件存在于 `Drivers/STM32L4xx_HAL_Driver/Inc/`
- [ ] `stm32l4xx_hal_conf.h` 中 `HAL_SPI_MODULE_ENABLED` 已取消注释
- [ ] `main.c` 中包含 `#include "spi.h"`
- [ ] `main.c` 中包含 `MX_SPI1_Init()` 调用

---

## 🎯 **我已经为您准备好的文件**

我已经创建了以下文件，在您重新生成 STM32CubeMX 代码后，这些文件将可以使用：

1. ✅ `Core/Inc/lcd.h` - LCD 驱动头文件
2. ✅ `Core/Src/lcd.c` - LCD 驱动实现
3. ✅ `Core/Inc/spi.h` - SPI 驱动头文件（备用）
4. ✅ `Core/Src/spi.c` - SPI 驱动实现（备用）
5. ✅ `CMakeLists.txt` - 已添加 LCD 和 SPI 源文件

**注意**：如果 CubeMX 生成了 `spi.c` 和 `spi.h`，您可以删除我创建的版本。

---

## 🖥️ **LCD 驱动功能说明**

我创建的 LCD 驱动包含以下功能：

### **基础函数**

```c
void LCD_Init(void);                    // 初始化LCD
void LCD_Clear(uint16_t color);         // 清屏
void LCD_Fill(...);                     // 填充矩形
void LCD_DrawPoint(x, y, color);        // 画点
void LCD_DrawLine(...);                 // 画线
void LCD_DrawRectangle(...);            // 画矩形
void LCD_DrawCircle(...);               // 画圆
```

### **文本显示函数**

```c
void LCD_ShowChar(...);                 // 显示单个字符
void LCD_ShowString(...);               // 显示字符串
void LCD_ShowNum(...);                  // 显示整数
void LCD_ShowFloat(...);                // 显示浮点数
```

### **工具函数**

```c
void LCD_SetDirection(...);             // 设置显示方向
void LCD_SetBacklight(...);             // 设置背光
```

---

## 💡 **使用示例：在 IMU 任务中显示数据**

配置完成后，您可以在 `imu_task.c` 中这样使用：

```c
#include "lcd.h"

void Imu_Task_Entry(void *argument)
{
    // 初始化 LCD
    LCD_Init();
    LCD_Clear(BLACK);
    LCD_ShowString(10, 10, "IMU Sensor", 16, WHITE, BLACK);
    
    for(;;)
    {
        // 读取 IMU 数据
        Icm20608_ReadData(&imu_data);
        Icm20608_UpdateQuaternion(&imu_data, &quaternion, dt);
        
        // 显示加速度
        char buf[32];
        sprintf(buf, "Accel X: %+.2f", imu_data.accel_x);
        LCD_ShowString(10, 40, buf, 16, YELLOW, BLACK);
        
        // 显示 Roll 角度
        sprintf(buf, "Roll: %+.2f deg", quaternion.roll);
        LCD_ShowString(10, 70, buf, 16, GREEN, BLACK);
        
        // 显示倾斜状态
        if (quaternion.roll < -15.0f) {
            LCD_ShowString(10, 100, "LEFT ", 16, WHITE, GREEN);
        } else if (quaternion.roll > 15.0f) {
            LCD_ShowString(10, 100, "RIGHT", 16, WHITE, RED);
        } else {
            LCD_ShowString(10, 100, "LEVEL", 16, WHITE, BLUE);
        }
        
        osDelay(100);
    }
}
```

---

## 🚀 **下一步操作**

### **立即执行**：

1. **打开 `snake.ioc`**（使用 STM32CubeMX）
2. **启用 SPI1** (`Connectivity` → `SPI1` → `Mode: Full-Duplex Master`)
3. **配置 LCD GPIO** (PD7, PB4, PB6, PB7 为 `GPIO_Output`)
4. **生成代码** (`Project` → `Generate Code`)
5. **重新编译** (`cmake --build build/Debug`)

### **预期结果**：

- ✅ 编译成功
- ✅ LCD 驱动可用
- ✅ 可以在 LCD 上显示 IMU 数据

---

## 📞 **如果还有问题**

完成 STM32CubeMX 配置后：

1. 告诉我"已重新生成代码"
2. 我会帮您检查生成的文件
3. 集成 LCD 显示到 IMU 任务
4. 测试显示效果

---

**总结**：您的 GPIO 配置是正确的，但缺少 SPI1 外设的启用。请按照上述步骤在 STM32CubeMX 中启用 SPI1，然后重新生成代码即可！
