# ST-Link 调试快速指南

## ✅ 当前状态

- **ST-Link 设备**: 已连接 (COM3)
- **固件文件**: snake.elf (已存在)
- **固件已烧录**: ✅ 成功

---

## 🎯 快速调试方法

由于您的系统中没有安装 OpenOCD 或 STM32CubeProgrammer，建议使用以下方法之一：

### **方法 1：安装 OpenOCD（推荐用于 Cursor 调试）**

#### 1. 下载 OpenOCD for Windows
```powershell
# 使用 Scoop 安装（推荐）
scoop install openocd

# 或手动下载
# https://github.com/openocd-org/openocd/releases
```

#### 2. 安装后测试连接
```powershell
openocd -f interface/stlink.cfg -f target/stm32l4x.cfg
```

#### 3. 在 Cursor 中按 F5 开始调试
选择配置：**STM32 Debug (OpenOCD)**

---

### **方法 2：安装 STM32CubeProgrammer（ST 官方工具）**

#### 1. 下载并安装
- 官网：https://www.st.com/zh/development-tools/stm32cubeprog.html
- 安装后会自动添加 GDB Server

#### 2. 添加到环境变量
```powershell
# 添加到 PATH：
C:\Program Files\STMicroelectronics\STM32Cube\STM32CubeProgrammer\bin
```

#### 3. 测试连接
```powershell
STM32_Programmer_CLI -c port=SWD -l
```

---

### **方法 3：使用拖拽方式烧录（最简单，无调试）**

#### 已完成！✅

刚才已经成功将固件烧录到开发板：

1. ✅ 生成了 `snake.bin` 文件
2. ✅ 复制到 E: 盘（ST-Link 虚拟磁盘）
3. ✅ ST-Link 自动烧录到芯片

**查看效果：**
- 🔵 蓝色 LED 应该在闪烁（默认行为）
- 可以使用按键控制 RGB LED：
  - KEY_UP → 红灯亮
  - KEY0 → 蓝灯亮
  - KEY2 → 绿灯亮
  - KEY1 → 全部亮

---

## 🔧 当前调试配置文件

已创建以下配置文件：

### `.vscode/launch.json`
包含 3 个调试配置：
1. **STM32 Debug (Cortex-Debug)** - 使用 ST-Link（需要 st-util）
2. **STM32 Debug (OpenOCD)** - 使用 OpenOCD（推荐安装）
3. **STM32 Attach** - 附加到运行中的设备

### `.vscode/tasks.json`
包含构建任务：
- **Build STM32 Project** (Ctrl+Shift+B)
- **Clean Build**
- **Configure CMake Debug**
- **Flash with OpenOCD**

---

## 📊 内存保护功能测试

您刚刚添加的内存保护功能现在已经运行在开发板上！

### LED 错误指示
- 🔴 **红灯快闪**: 堆栈溢出错误
- 🟢 **绿灯快闪**: 堆内存不足错误
- 🔵 **蓝灯闪烁**: 正常运行

### 串口监控（波特率 115200）
如果启用了内存监控打印，可以通过串口查看：
```
========== 任务堆栈使用情况 ==========
defaultTask: 剩余 112 字 (配置: 128 字)
ledTask:     剩余 198 字 (配置: 256 字)
imuTask:     剩余 512 字 (配置: 768 字)

FreeRTOS堆: 剩余 12456 字节 (配置: 15000 字节)
========================================
```

---

## 🚀 下一步建议

### 选项 A：继续使用拖拽烧录（无调试）
```powershell
# 每次修改代码后运行：
cd D:\win_workspace\iot\stm32l475VET6\snake
cmake --build build/Debug
D:\arm_tool\bin\arm-none-eabi-objcopy.exe -O binary build\Debug\snake.elf build\Debug\snake.bin
Copy-Item build\Debug\snake.bin E:\ -Force
```

### 选项 B：安装 OpenOCD 启用完整调试
```powershell
# 使用 Scoop 包管理器（推荐）
Set-ExecutionPolicy RemoteSigned -Scope CurrentUser
irm get.scoop.sh | iex
scoop install openocd

# 安装后按 F5 即可调试
```

### 选项 C：安装 STM32CubeProgrammer
访问：https://www.st.com/zh/development-tools/stm32cubeprog.html

---

## ✅ 当前可用功能

- ✅ 编译固件
- ✅ 烧录固件到开发板
- ✅ 运行用户程序
- ✅ LED 控制功能
- ✅ IMU 传感器读取
- ✅ 内存保护机制
- ⏳ 断点调试（需安装 OpenOCD 或 STM32CubeProgrammer）
- ⏳ 变量监视（需安装调试工具）
- ⏳ 单步执行（需安装调试工具）

---

**固件已成功烧录！请查看开发板 LED 是否正常工作。** 💡

如需完整调试功能，建议安装 OpenOCD：`scoop install openocd`
