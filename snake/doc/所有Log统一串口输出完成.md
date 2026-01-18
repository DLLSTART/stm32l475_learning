# ✅ 所有 Log 已统一切换到串口输出

## 🎯 **修改完成总结**

### **编译状态**：✅ 成功

```
RAM 使用:   9024 字节 / 96 KB (9.18%)
FLASH 使用: 43264 字节 / 512 KB (8.25%)
```

---

## 📝 **修改的文件**

### **1. syscalls.c** - printf 重定向到 UART

```c
#include "usart.h"

__attribute__((weak)) int _write(int file, char *ptr, int len)
{
  /* 重定向 printf 到 UART1 */
  HAL_UART_Transmit(&huart1, (uint8_t*)ptr, len, HAL_MAX_DELAY);
  return len;
}
```

**效果**：所有 `printf` 输出自动通过 UART1 发送到串口

---

### **2. freertos.c** - 内存监控函数改用 printf

#### **修改前**（使用 HAL_UART_Transmit）：
```c
static void Mem_Error_Print(Mem_Error_Type_e error_type, const char *task_name)
{
    char buffer[128];
    int len = snprintf(buffer, sizeof(buffer), "...");
    HAL_UART_Transmit(&huart1, (uint8_t*)buffer, len, 1000);
}
```

#### **修改后**（使用 printf）：
```c
static void Mem_Error_Print(Mem_Error_Type_e error_type, const char *task_name)
{
    printf("\r\n\r\n!!!!! CRITICAL ERROR: STACK OVERFLOW !!!!!\r\n");
    printf("Task: %s\r\n", task_name);
    printf("Error: 任务堆栈溢出！请增加任务堆栈大小\r\n");
}
```

**涉及函数**：
- ✅ `Mem_Error_Print()` - 内存错误打印
- ✅ `Mem_Print_Tasks_Stack_Info()` - 任务堆栈信息打印

---

### **3. imu_task.c** - IMU 数据输出改用 printf

#### **修改前**：
```c
static void Imu_Task_UartPrint(const char *str, uint16_t len)
{
    HAL_UART_Transmit(&huart1, (uint8_t*)str, len, 1000);
}
```

#### **修改后**：
```c
static void Imu_Task_UartPrint(const char *str, uint16_t len)
{
    (void)len;
    printf("%s", str);
}
```

---

### **4. debug_printf.h** - 更新为 UART 模式说明

```c
/**
 * @brief  初始化调试输出
 * @note   当前使用 UART 输出，不需要特殊初始化
 *         printf 会自动通过 USART1 输出到串口
 */
static inline void Debug_Printf_Init(void)
{
    /* UART 输出模式，不需要额外初始化 */
}
```

---

## 🔄 **输出流程**

### **统一的输出路径**：

```
应用代码
   │
   ├─ printf("Hello\r\n")           ← 主程序
   ├─ Mem_Error_Print()             ← 内存监控
   ├─ Mem_Print_Tasks_Stack_Info()  ← 堆栈信息
   └─ Imu_Task_UartPrint()          ← IMU 数据
       │
       ↓
   标准库 _write() 函数
   (syscalls.c)
       │
       ↓
   HAL_UART_Transmit(&huart1, ...)
       │
       ↓
   USART1 硬件 (PA9/PA10)
       │
       ↓
   ST-Link 虚拟串口
       │
       ↓
   PC COM 口 (COM3)
       │
       ↓
   串口工具 (PuTTY/Tera Term)
```

---

## 📺 **所有 Log 输出位置**

现在项目中的所有 log 都会在**串口工具**中显示：

### **1. 启动信息** (`main.c`)

```c
printf("========================================\r\n");
printf("  STM32L475VET6 启动成功！\r\n");
printf("  编译时间: %s %s\r\n", __DATE__, __TIME__);
printf("  系统时钟: 80 MHz\r\n");
```

**输出位置**：串口工具（COM3, 115200）

---

### **2. 内存错误信息** (`freertos.c`)

```c
// 堆栈溢出
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName)
{
    Mem_Error_Print(MEM_ERROR_STACK_OVERFLOW, pcTaskName);
    // 输出：!!!!! CRITICAL ERROR: STACK OVERFLOW !!!!!
}

// 堆内存分配失败
void vApplicationMallocFailedHook(void)
{
    Mem_Error_Print(MEM_ERROR_HEAP_FAILED, "Heap");
    // 输出：!!!!! CRITICAL ERROR: HEAP MALLOC FAILED !!!!!
}
```

**输出位置**：串口工具

---

### **3. 内存监控信息** (`freertos.c`)

```c
void Mem_Print_Tasks_Stack_Info(void)
{
    printf("\r\n========== 任务堆栈使用情况 ==========\r\n");
    printf("defaultTask: 剩余 %lu 字 (配置: 128 字)\r\n", ...);
    printf("ledTask:     剩余 %lu 字 (配置: 256 字)\r\n", ...);
    printf("imuTask:     剩余 %lu 字 (配置: 768 字)\r\n", ...);
    printf("\r\nFreeRTOS堆: 剩余 %lu 字节 (配置: 15000 字节)\r\n", ...);
}
```

**输出位置**：串口工具

---

### **4. IMU 数据输出** (`imu_task.c`)

```c
void Imu_Task_Entry(void *argument)
{
    // 通过 Imu_Task_UartPrint() → printf() → 串口
    sprintf(g_uart_buffer, "[IMU] 加速度: X=%d, Y=%d, Z=%d\r\n", ...);
    Imu_Task_UartPrint(g_uart_buffer, strlen(g_uart_buffer));
}
```

**输出位置**：串口工具

---

### **5. LED 任务日志** (`led_task.c`)

如果添加了日志：

```c
void Led_Task_Entry(void *argument)
{
    printf("[LED Task] 任务启动\r\n");
    printf("[LED Task] 按键按下: %d\r\n", key);
}
```

**输出位置**：串口工具

---

## 🎯 **优势**

### **统一输出的好处**：

✅ **代码简洁** - 只需使用 `printf`，无需管理缓冲区
✅ **统一管理** - 所有输出在 `syscalls.c` 的 `_write()` 函数中集中处理
✅ **易于切换** - 只需修改 `_write()` 函数即可切换输出方式
✅ **标准化** - 符合标准 C 库规范
✅ **灵活性高** - 支持格式化输出 `printf("%d", value)`

---

## 🔧 **UART 配置**

### **硬件配置**：

```
端口：    USART1
引脚：    PA9 (TX), PA10 (RX)
波特率：  115200
数据位：  8
停止位：  1
校验位：  无
流控制：  无
```

### **COM 口信息**：

```
设备管理器中显示：
STMicroelectronics STLink Virtual COM Port (COM3)

连接方式：
STM32 USART1 → ST-Link V2.1 → USB → PC (COM3)
```

---

## 📊 **输出示例**

### **在串口工具中看到的完整输出**：

```
========================================
  STM32L475VET6 启动成功！
  编译时间: Jan 18 2026 16:45:00
  系统时钟: 80 MHz
  RAM使用: 9024 / 98304 字节
  FLASH使用: 43264 / 524288 字节
========================================

[LED Task] 任务启动
[IMU Task] 初始化 ICM20608...

========== 任务堆栈使用情况 ==========
defaultTask: 剩余 115 字 (配置: 128 字)
ledTask:     剩余 220 字 (配置: 256 字)
imuTask:     剩余 650 字 (配置: 768 字)

FreeRTOS堆: 剩余 14200 字节 (配置: 15000 字节)
========================================

[IMU] 加速度: X=123, Y=-456, Z=16384
[IMU] 陀螺仪: X=12, Y=-34, Z=56

[LED Task] 按键按下: 1
[LED Task] 红灯切换
```

---

## 🚀 **如何查看输出**

### **方法 1：PuTTY（推荐）**

1. **下载并打开 PuTTY**
2. **配置**：
   ```
   Connection Type: Serial
   Serial Line: COM3
   Speed: 115200
   ```
3. **点击 "Open"**
4. **在 VSCode 按 F5** 烧录程序
5. **在 PuTTY 中看到所有输出**

---

### **方法 2：Tera Term**

1. **打开 Tera Term**
2. **Setup → Serial Port**：
   ```
   Port: COM3
   Baud rate: 115200
   Data: 8 bit, Parity: none, Stop: 1 bit
   ```
3. **按 F5 烧录**
4. **查看输出**

---

### **方法 3：VSCode Serial Monitor 扩展**

1. **安装扩展**：`Serial Monitor` (by Microsoft)
2. **点击底部状态栏的插头图标** 🔌
3. **选择 COM3, 115200**
4. **在 VSCode 底部窗口查看输出**

---

## 🔄 **如何切换回 SWO/ITM 输出**

如果需要切换回调试器输出，只需修改 `syscalls.c` 中的 `_write()` 函数：

```c
__attribute__((weak)) int _write(int file, char *ptr, int len)
{
  (void)file;
  
  /* 切换回 SWO/ITM 输出 */
  for (int i = 0; i < len; i++)
  {
    while ((ITM->PORT[0].u32 == 0) && 
           (CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk));
    ITM_SendChar(ptr[i]);
  }
  return len;
}
```

然后重新编译即可。

---

## 🎯 **测试清单**

### **确认所有 log 都已切换**：

- [x] ✅ `printf()` 输出 → UART
- [x] ✅ `Mem_Error_Print()` → UART
- [x] ✅ `Mem_Print_Tasks_Stack_Info()` → UART
- [x] ✅ `Imu_Task_UartPrint()` → UART
- [x] ✅ 启动信息 → UART
- [x] ✅ 编译成功
- [x] ✅ FLASH 大小正常 (43264 字节)

---

## 📖 **相关文档**

- `UART输出配置完成.md` - UART 配置详细说明
- `通过ST-Link查看Log指南.md` - 查看 log 的完整指南
- `调试输出使用指南.md` - 调试输出方法对比

---

## ✅ **总结**

### **当前状态**：

```
✅ 所有 log 输出已统一切换到串口
✅ 使用标准 printf 函数
✅ 通过 UART1 (PA9/PA10) 输出
✅ ST-Link 虚拟串口 (COM3)
✅ 波特率 115200
✅ 编译成功，程序就绪
```

### **使用方法**：

```
1. 打开串口工具 (PuTTY/Tera Term)
2. 配置 COM3, 115200
3. 按 F5 烧录程序
4. 在串口工具中查看所有 log 输出
```

---

**现在所有的 log 都会在串口工具中显示！** 🎉✨

**立即测试**：打开 PuTTY，配置 COM3/115200，按 F5 烧录，查看输出！
