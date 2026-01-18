# 📺 通过 ST-Link 查看 Log 输出的完整指南

## ✅ 是的！您可以通过 ST-Link 查看打印的 log！

ST-Link 支持多种方式查看调试输出，您的项目已经配置好了！

---

## 🎯 **方法 1：SWO/ITM 输出** ⭐⭐⭐⭐⭐ 最佳方式

### **什么是 SWO/ITM？**

- **SWO** (Serial Wire Output) - ST-Link 的调试输出引脚
- **ITM** (Instrumentation Trace Macrocell) - ARM Cortex-M 的硬件调试模块
- **优点**：不占用 UART，速度快，专门用于调试

### **您的项目已经配置好了！**

在 `main.c` 中已经初始化：

```c
/* 启用 ITM 调试输出 */
Debug_Printf_Init();

/* 所有 printf 会自动通过 SWO 输出 */
printf("STM32L475VET6 启动成功！\r\n");
```

### **如何在 VSCode 中查看 SWO 输出？**

#### **位置 1：OUTPUT 窗口** ⭐ 主要查看位置

1. **启动调试**（按 F5）
2. **点击底部的 "OUTPUT" 标签**
3. **在下拉菜单中选择**：
   - `Adapter Output` - 查看 OpenOCD 和调试信息
   - `SWV: ITM [port 0, type console]` - 专门的 ITM 输出（如果有这个选项）

4. **您会看到**：
   ```
   ========================================
     STM32L475VET6 启动成功！
     编译时间: Jan 18 2026 15:35:00
     系统时钟: 80 MHz
   ========================================
   
   [LED Task] 任务启动
   [IMU Task] 初始化中...
   ```

#### **位置 2：DEBUG CONSOLE 窗口**

- 按 `Ctrl+Shift+Y` 打开
- 也会显示部分 printf 输出

---

## 🎯 **方法 2：ST-Link 虚拟串口 (Virtual COM Port)** ⭐⭐⭐⭐

### **您的开发板支持虚拟串口！**

STM32L475VET6 的 ST-Link 包含虚拟串口功能，USART1 已经连接到 ST-Link。

### **硬件连接**：

```
STM32L475VET6          ST-Link V2.1
─────────────          ─────────────
PA9 (USART1 TX)  ──→   VCP RX
PA10 (USART1 RX) ←──   VCP TX
                       │
                       └──→ USB to PC (COM3)
```

### **使用步骤**：

#### **步骤 1：确认 COM 口**

1. **打开设备管理器**（Windows 徽标键 + X → 设备管理器）
2. **展开 "端口 (COM 和 LPT)"**
3. **查找**：
   ```
   STMicroelectronics STLink Virtual COM Port (COM3)
   ```
   记住这个 COM 口号（如 COM3）

#### **步骤 2：修改 printf 输出到 UART**

当前 printf 输出到 SWO/ITM，如果想改为 UART 输出：

**选项 A：只用 UART 输出**

修改 `syscalls.c` 或在 `debug_printf.h` 中添加：

```c
#include "usart.h"

// 重定向 printf 到 UART
int _write(int file, char *ptr, int len)
{
    HAL_UART_Transmit(&huart1, (uint8_t*)ptr, len, 1000);
    return len;
}
```

**选项 B：同时输出到 SWO 和 UART** ⭐ 推荐

```c
#include "usart.h"

int _write(int file, char *ptr, int len)
{
    // 输出到 SWO/ITM
    for (int i = 0; i < len; i++)
    {
        while ((ITM->PORT[0].u32 == 0) && 
               (CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk));
        ITM_SendChar(ptr[i]);
    }
    
    // 同时输出到 UART
    HAL_UART_Transmit(&huart1, (uint8_t*)ptr, len, 1000);
    
    return len;
}
```

#### **步骤 3：使用串口工具查看**

使用任何串口工具：

**A. PuTTY（推荐）**
```
配置：
- Connection Type: Serial
- Serial Line: COM3
- Speed: 115200
```

**B. Tera Term**
```
Setup → Serial Port
- Port: COM3
- Baud rate: 115200
- Data: 8 bit
- Parity: none
- Stop: 1 bit
- Flow control: none
```

**C. Arduino IDE 串口监视器**
```
工具 → 串口监视器
- 选择 COM3
- 波特率 115200
```

**D. VSCode Serial Monitor 扩展**
```
安装扩展：Serial Monitor
点击底部状态栏的插头图标
选择 COM3, 115200
```

#### **步骤 4：查看输出**

烧录程序后，在串口工具中看到：

```
========================================
  STM32L475VET6 启动成功！
  编译时间: Jan 18 2026 15:35:00
  系统时钟: 80 MHz
========================================

[LED Task] 任务启动
[IMU Task] 初始化中...
```

---

## 🎯 **方法 3：OpenOCD + GDB 重定向** ⭐⭐⭐

### **通过调试器查看（当前配置）**

您的 `launch.json` 已经配置好 OpenOCD：

```json
"servertype": "openocd",
"configFiles": [
    "D:/openocd/.../interface/stlink.cfg",
    "D:/openocd/.../target/stm32l4x.cfg"
]
```

这个配置自动启用了 SWO/ITM 输出到 VSCode！

---

## 📊 **三种方式对比**

| 方式 | 优点 | 缺点 | 推荐度 |
|------|------|------|--------|
| **SWO/ITM** | 不占用UART，速度极快，调试器直接看 | 需要调试器连接 | ⭐⭐⭐⭐⭐ |
| **虚拟串口** | 独立运行，可脱离调试器，简单直观 | 占用USART1，速度较慢 | ⭐⭐⭐⭐ |
| **GDB 重定向** | 功能强大，可结合断点 | 配置复杂 | ⭐⭐⭐ |

---

## 🔧 **当前最佳实践：查看 SWO 输出**

### **立即查看 log 的步骤**：

```
1️⃣ 按 F5 启动调试
   
2️⃣ 点击底部的 "OUTPUT" 标签
   
3️⃣ 在下拉菜单选择 "Adapter Output"
   
4️⃣ 看到 printf 输出！
```

### **如果没看到输出？**

检查这些位置：

```
位置 1: OUTPUT 窗口 → "Adapter Output"
位置 2: OUTPUT 窗口 → "SWV: ITM [port 0]"（如果有）
位置 3: DEBUG CONSOLE 窗口 (Ctrl+Shift+Y)
```

---

## 🎬 **实战演示：添加更多 log**

### **在任务中添加调试输出**

#### **1. LED 任务中**（`led_task.c`）：

```c
void Led_Task_Entry(void *argument)
{
    printf("[LED Task] 任务启动，地址: 0x%08lX\r\n", 
           (unsigned long)argument);
    
    for(;;)
    {
        uint8_t key = Key_Scan(KEY_SCAN_MODE_SINGLE);
        
        if (key != KEY_NONE)
        {
            printf("[LED Task] 检测到按键: %d\r\n", key);
            
            switch(key)
            {
                case KEY_1:
                    printf("[LED Task] 按键1：红灯切换\r\n");
                    break;
                case KEY_2:
                    printf("[LED Task] 按键2：绿灯切换\r\n");
                    break;
            }
        }
        
        osDelay(1);
    }
}
```

#### **2. IMU 任务中**（`imu_task.c`）：

```c
void Imu_Task_Entry(void *argument)
{
    printf("[IMU Task] 开始初始化 ICM20608...\r\n");
    
    if (ICM20608_Init(&hi2c1) == 0)
    {
        printf("[IMU Task] ✅ ICM20608 初始化成功\r\n");
        printf("[IMU Task] 设备ID: 0x%02X\r\n", ICM20608_Read_Reg(0x75));
    }
    else
    {
        printf("[IMU Task] ❌ ICM20608 初始化失败\r\n");
    }
    
    for(;;)
    {
        ICM20608_AllData_t data;
        ICM20608_Read_All_Data(&data);
        
        printf("[IMU] 加速度 X:%6d Y:%6d Z:%6d | ", 
               data.accel_x, data.accel_y, data.accel_z);
        printf("陀螺仪 X:%6d Y:%6d Z:%6d\r\n",
               data.gyro_x, data.gyro_y, data.gyro_z);
        
        osDelay(1000);
    }
}
```

#### **3. 主任务中**（`freertos.c`）：

```c
void StartDefaultTask(void *argument)
{
    uint32_t counter = 0;
    
    printf("[Default Task] 系统初始化完成\r\n");
    printf("[Default Task] FreeRTOS 版本: %s\r\n", tskKERNEL_VERSION_NUMBER);
    
    for(;;)
    {
        if (counter % 10000 == 0)  // 每 10 秒
        {
            printf("\r\n");
            printf("╔════════════════════════════════════╗\r\n");
            printf("║        系统状态监控                ║\r\n");
            printf("╠════════════════════════════════════╣\r\n");
            printf("║ 运行时间: %lu 秒\r\n", counter / 1000);
            printf("║ FreeRTOS堆剩余: %lu 字节\r\n", 
                   (unsigned long)xPortGetFreeHeapSize());
            
            if (led_task_handle)
                printf("║ LED任务栈剩余: %lu 字\r\n",
                       (unsigned long)uxTaskGetStackHighWaterMark(led_task_handle));
            
            if (imu_task_handle)
                printf("║ IMU任务栈剩余: %lu 字\r\n",
                       (unsigned long)uxTaskGetStackHighWaterMark(imu_task_handle));
            
            printf("╚════════════════════════════════════╝\r\n");
            printf("\r\n");
        }
        
        counter++;
        osDelay(1);
    }
}
```

---

## 📺 **预期的输出效果**

### **在 OUTPUT 窗口（Adapter Output）中看到**：

```
========================================
  STM32L475VET6 启动成功！
  编译时间: Jan 18 2026 16:00:00
  系统时钟: 80 MHz
  RAM使用: 9024 / 98304 字节
========================================

[Default Task] 系统初始化完成
[Default Task] FreeRTOS 版本: V10.3.1
[LED Task] 任务启动，地址: 0x00000000
[IMU Task] 开始初始化 ICM20608...
[IMU Task] ✅ ICM20608 初始化成功
[IMU Task] 设备ID: 0xAF

[LED Task] 检测到按键: 1
[LED Task] 按键1：红灯切换

[IMU] 加速度 X:   123 Y:  -456 Z: 16384 | 陀螺仪 X:    12 Y:   -34 Z:    56

╔════════════════════════════════════╗
║        系统状态监控                ║
╠════════════════════════════════════╣
║ 运行时间: 10 秒
║ FreeRTOS堆剩余: 14200 字节
║ LED任务栈剩余: 220 字
║ IMU任务栈剩余: 650 字
╚════════════════════════════════════╝
```

---

## 🚀 **立即测试**

### **快速测试 SWO 输出**：

1. **确保已编译最新代码**
   ```powershell
   cd D:\win_workspace\iot\stm32l475VET6\snake
   cmake --build build/Debug
   ```

2. **按 F5 启动调试**

3. **打开 OUTPUT 窗口**
   - 点击底部的 "OUTPUT" 标签
   - 下拉菜单选择 "Adapter Output"

4. **查看输出**
   - 应该能看到启动信息
   - 如果没看到，按 F5 继续运行（可能停在断点）

5. **如果还是没输出**
   - 检查 DEBUG CONSOLE 窗口
   - 或者截图给我看看

---

## 💡 **故障排除**

### **Q1: OUTPUT 窗口没有 printf 输出？**

**解决方案**：

1. **检查程序是否在运行**
   - 按 F5 继续运行（可能停在断点）
   - 清除所有断点试试

2. **查看其他输出位置**
   - DEBUG CONSOLE 窗口
   - OUTPUT → 选择不同的下拉选项

3. **确认 ITM 初始化**
   - 检查 `main.c` 中是否调用了 `Debug_Printf_Init()`

---

### **Q2: 想要独立于调试器查看输出？**

**解决方案**：改用 UART 虚拟串口

修改 `debug_printf.h`，添加 UART 输出（见上面"方法 2"）

---

## ✅ **总结**

### **通过 ST-Link 查看 log 的方式**：

```
✅ 方式 1: VSCode OUTPUT 窗口（SWO/ITM）⭐ 最方便
   └─ 按 F5 调试 → OUTPUT → "Adapter Output"

✅ 方式 2: 串口工具（虚拟串口）⭐ 独立运行
   └─ PuTTY/Tera Term → COM3 → 115200

✅ 方式 3: DEBUG CONSOLE 窗口
   └─ Ctrl+Shift+Y → 查看 GDB 输出
```

### **当前配置（已就绪）**：

- ✅ ITM 输出已配置（`debug_printf.h`）
- ✅ OpenOCD 支持 SWO（`launch.json`）
- ✅ USART1 已配置（可选用虚拟串口）
- ✅ printf 已重定向

**现在按 F5 启动调试，在 OUTPUT 窗口就能看到 log 了！** 🎯✨
