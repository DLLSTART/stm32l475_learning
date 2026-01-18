# ✅ 已切换到 UART 输出模式

## 🎯 **修改内容**

### ✅ **已完成的修改**：

1. **syscalls.c** - 重定向 printf 到 UART1
2. **debug_printf.h** - 更新为 UART 模式说明
3. **编译成功** - FLASH 使用 43280 字节

---

## 📺 **如何查看 UART 输出**

### **方法 1：使用串口工具** ⭐⭐⭐⭐⭐ 推荐

#### **步骤 1：找到 COM 口**

1. **打开设备管理器**（Win + X → 设备管理器）
2. **展开 "端口 (COM 和 LPT)"**
3. **找到**：
   ```
   STMicroelectronics STLink Virtual COM Port (COM3)
   ```
   记住这个端口号（可能是 COM3、COM4 等）

#### **步骤 2：打开串口工具**

**选项 A：使用 PuTTY（推荐）**

1. 下载 PuTTY（如果还没有）：https://www.putty.org/
2. 打开 PuTTY，配置：
   ```
   Connection Type: Serial
   Serial Line: COM3          ← 您的 COM 口号
   Speed: 115200
   ```
3. 点击 "Open"

**选项 B：使用 Tera Term**

1. 下载 Tera Term：https://ttssh2.osdn.jp/
2. Setup → Serial Port：
   ```
   Port: COM3
   Baud rate: 115200
   Data: 8 bit
   Parity: none
   Stop: 1 bit
   Flow control: none
   ```

**选项 C：使用 Arduino IDE 串口监视器**

1. 打开 Arduino IDE
2. 工具 → 串口 → 选择 COM3
3. 工具 → 串口监视器
4. 右下角设置波特率：115200

**选项 D：VSCode 串口监视器扩展**

1. 安装扩展：`Serial Monitor`（by Microsoft）
2. 点击底部状态栏的插头图标 🔌
3. 选择端口：COM3
4. 选择波特率：115200

#### **步骤 3：烧录并运行程序**

**方式 1：通过调试烧录**
```
1. 按 F5 启动调试
2. 程序会自动烧录到开发板
3. 查看串口工具，看到输出
```

**方式 2：直接烧录（不调试）**
```
1. 在 VSCode 终端运行：
   cd D:\win_workspace\iot\stm32l475VET6\snake
   openocd -f "D:/openocd/xpack-openocd-0.12.0-2/openocd/scripts/interface/stlink.cfg" -f "D:/openocd/xpack-openocd-0.12.0-2/openocd/scripts/target/stm32l4x.cfg" -c "program build/Debug/snake.elf verify reset exit"

2. 查看串口工具，看到输出
```

#### **步骤 4：查看输出**

在串口工具中您会看到：

```
========================================
  STM32L475VET6 启动成功！
  编译时间: Jan 18 2026 16:30:00
  系统时钟: 80 MHz
  RAM使用: 9024 / 98304 字节
  FLASH使用: 43280 / 524288 字节
========================================

[LED Task] 任务启动
[IMU Task] 初始化 ICM20608...
[LED Task] 运行中... counter=2000
```

---

## 🔧 **UART 配置信息**

### **硬件连接**：

```
STM32L475VET6          ST-Link V2.1
─────────────          ─────────────
PA9 (USART1 TX)  ──→   VCP RX
PA10 (USART1 RX) ←──   VCP TX
                       │
                       └──→ USB to PC (显示为 COM3)
```

### **UART 参数**（已配置）：

```
波特率：115200
数据位：8
停止位：1
校验位：无
流控制：无
模式：异步
```

---

## 💡 **代码说明**

### **syscalls.c 中的修改**：

```c
__attribute__((weak)) int _write(int file, char *ptr, int len)
{
  (void)file;
  
  /* 重定向 printf 到 UART1 */
  HAL_UART_Transmit(&huart1, (uint8_t*)ptr, len, HAL_MAX_DELAY);
  return len;
}
```

**工作原理**：
- 所有 `printf`、`puts` 等函数最终都会调用 `_write`
- `_write` 现在直接通过 UART1 发送数据
- 数据通过 ST-Link 的虚拟串口传到电脑

---

## 🎯 **优缺点对比**

### **UART 输出的优点**：

✅ **独立运行** - 不需要调试器连接
✅ **简单直观** - 任何串口工具都能查看
✅ **通用性强** - 支持所有操作系统
✅ **实时性好** - 立即看到输出
✅ **易于记录** - 串口工具可以保存日志文件

### **UART 输出的缺点**：

⚠️ **占用 UART** - 如果需要用 UART1 通信，会有冲突
⚠️ **速度限制** - 115200 bps，大量输出会慢
⚠️ **需要串口工具** - 不能直接在 VSCode 看（除非用扩展）

---

## 🔄 **如何切换回 SWO/ITM 输出**

如果想切换回调试器输出（SWO/ITM），修改 `syscalls.c`：

```c
__attribute__((weak)) int _write(int file, char *ptr, int len)
{
  (void)file;
  
  /* 方式 1: 只用 SWO/ITM */
  for (int i = 0; i < len; i++)
  {
    while ((ITM->PORT[0].u32 == 0) && 
           (CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk));
    ITM_SendChar(ptr[i]);
  }
  return len;
  
  /* 方式 2: 同时输出到 UART 和 SWO */
  /*
  // 输出到 UART
  HAL_UART_Transmit(&huart1, (uint8_t*)ptr, len, HAL_MAX_DELAY);
  
  // 同时输出到 SWO
  for (int i = 0; i < len; i++)
  {
    while ((ITM->PORT[0].u32 == 0) && 
           (CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk));
    ITM_SendChar(ptr[i]);
  }
  return len;
  */
}
```

并恢复 `debug_printf.h` 中的 SWO 初始化代码。

---

## 🎬 **完整测试流程**

### **1. 准备工作**

```
✅ 开发板通过 USB 连接到电脑
✅ 设备管理器中看到 COM 口
✅ 编译完成（刚才已完成）
```

### **2. 打开串口工具**

```
1. 打开 PuTTY 或其他串口工具
2. 配置 COM3, 115200
3. 连接
```

### **3. 烧录程序**

```
1. 按 F5 启动调试（自动烧录）
2. 或运行 OpenOCD 命令手动烧录
```

### **4. 查看输出**

```
串口工具中立即显示启动信息和任务日志
```

---

## 📊 **预期输出示例**

### **启动时**：

```
========================================
  STM32L475VET6 启动成功！
  编译时间: Jan 18 2026 16:30:00
  系统时钟: 80 MHz
  RAM使用: 9024 / 98304 字节
  FLASH使用: 43280 / 524288 字节
========================================
```

### **运行中**：

```
[LED Task] 任务启动
[IMU Task] 初始化 ICM20608...
[LED Task] 按键按下: 1
[LED Task] LED 切换

=== 内存监控 ===
FreeRTOS堆剩余: 14200 字节
LED任务栈剩余: 220 字
IMU任务栈剩余: 650 字
================
```

---

## 🚨 **常见问题**

### **Q1: 串口工具显示乱码？**

**原因**：波特率不匹配

**解决**：
- 确保串口工具设置为 115200
- 检查数据位：8，停止位：1，无校验

### **Q2: 没有 COM 口显示？**

**原因**：ST-Link 驱动未安装

**解决**：
1. 下载 ST-Link 驱动：https://www.st.com/en/development-tools/stsw-link009.html
2. 安装驱动
3. 重新插拔 USB
4. 检查设备管理器

### **Q3: 串口工具提示 "端口已被占用"？**

**原因**：其他程序占用了串口

**解决**：
1. 关闭所有串口工具
2. 检查是否有其他 Arduino IDE、PuTTY 在运行
3. 重新打开串口工具

### **Q4: 输出不完整或丢失？**

**原因**：发送速度太快，缓冲区溢出

**解决**：
1. 减少 printf 频率
2. 增加延时
3. 或使用 DMA 模式的 UART

---

## ✅ **总结**

### **当前状态**：

```
✅ printf 已重定向到 UART1
✅ 编译成功（FLASH: 43280 字节）
✅ 波特率：115200
✅ COM 口：COM3（ST-Link 虚拟串口）
```

### **下一步**：

```
1️⃣ 打开串口工具（PuTTY/Tera Term）
2️⃣ 配置 COM3, 115200
3️⃣ 按 F5 烧录程序
4️⃣ 查看输出！
```

---

## 🎯 **立即测试**

**最快的测试方法**：

```powershell
# 1. 打开 PuTTY，配置 COM3, 115200

# 2. 在 VSCode 中按 F5

# 3. 在 PuTTY 中看到输出！
```

**祝您使用愉快！** 🚀✨

---

## 📖 **参考文档**

- 串口工具下载：
  - PuTTY: https://www.putty.org/
  - Tera Term: https://ttssh2.osdn.jp/
  
- ST-Link 驱动：
  - https://www.st.com/en/development-tools/stsw-link009.html

- 如需帮助，查看完整指南：`通过ST-Link查看Log指南.md`
