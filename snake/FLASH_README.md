# STM32L475VET6 一键烧录脚本使用说明

## 📁 脚本文件说明

项目提供了两个版本的一键烧录脚本：

### 1. `flash.ps1` - PowerShell 版本（推荐）
- **优点：** 功能完整，输出美观，错误处理完善
- **要求：** Windows PowerShell 5.0+ 或 PowerShell Core
- **特点：** 
  - 彩色输出
  - 详细的进度提示
  - 自动检测错误并给出解决建议
  - 显示内存使用情况

### 2. `flash.bat` - 批处理版本（兼容性好）
- **优点：** 无需额外依赖，所有 Windows 版本都支持
- **要求：** Windows XP 及以上
- **特点：**
  - 简单易用
  - 兼容性最好
  - 适合不熟悉 PowerShell 的用户

---

## 🚀 快速开始

### 使用方法（二选一）

#### 方法 1：PowerShell 版本（推荐）

**直接双击运行：**
```
双击 flash.ps1 文件
```

**或在终端运行：**
```powershell
cd D:\win_workspace\iot\stm32l475VET6\snake
.\flash.ps1
```

**如果遇到执行策略限制：**
```powershell
# 临时允许运行脚本（仅当前会话）
Set-ExecutionPolicy -ExecutionPolicy Bypass -Scope Process
.\flash.ps1

# 或永久设置（需要管理员权限）
Set-ExecutionPolicy -ExecutionPolicy RemoteSigned -Scope CurrentUser
```

#### 方法 2：批处理版本

**直接双击运行：**
```
双击 flash.bat 文件
```

**或在命令提示符运行：**
```cmd
cd D:\win_workspace\iot\stm32l475VET6\snake
flash.bat
```

---

## ⚙️ 配置说明

如果您的工具链路径或目标盘符不同，需要修改脚本中的配置：

### 修改 PowerShell 版本 (flash.ps1)

打开 `flash.ps1`，修改开头的配置：

```powershell
# 配置参数（根据实际情况修改）
$TOOLCHAIN_PATH = "D:\arm_tool\bin"      # 修改为您的工具链路径
$TARGET_DRIVE = "E:"                     # 修改为您的开发板盘符
```

### 修改批处理版本 (flash.bat)

打开 `flash.bat`，修改开头的配置：

```batch
REM 配置参数
set "TOOLCHAIN_PATH=D:\arm_tool\bin"    REM 修改为您的工具链路径
set "TARGET_DRIVE=E:"                   REM 修改为您的开发板盘符
```

---

## 📊 脚本执行流程

两个脚本都会执行以下步骤：

1. **检查编译环境**
   - 验证工具链是否存在
   - 检查必要的编译工具

2. **编译固件**
   - 使用 CMake 编译项目
   - 显示编译结果和内存使用情况

3. **转换固件格式**
   - 将 ELF 格式转换为 BIN 格式
   - 显示固件大小

4. **检查开发板连接**
   - 检测 MBED 设备是否连接
   - 如果未连接，列出可用的可移动磁盘

5. **烧录固件**
   - 复制固件到开发板
   - 等待烧录完成
   - 显示成功信息

---

## 🎯 预期输出

### 成功时的输出示例：

```
========================================
  STM32L475VET6 一键烧录工具
========================================

项目路径: D:\win_workspace\iot\stm32l475VET6\snake
构建目录: D:\win_workspace\iot\stm32l475VET6\snake\build\Debug
目标设备: E:

► 步骤 1/5: 检查编译环境
✓ 工具链检查完成

► 步骤 2/5: 编译固件
✓ 编译成功

  内存使用情况:
    RAM:        8080 B        96 KB      8.22%
    FLASH:       19312 B       512 KB      3.68%

► 步骤 3/5: 转换固件格式 (ELF → BIN)
✓ 固件转换成功 (大小: 18.86 KB)

► 步骤 4/5: 检查开发板连接
✓ 开发板已连接: E:

► 步骤 5/5: 烧录固件到开发板
✓ 固件已复制到开发板

  正在烧录固件...... 完成

========================================
  烧录完成！
========================================

✓ 固件已成功烧录到 STM32L475VET6

固件信息:
  • 文件: snake.bin
  • 大小: 18.86 KB
  • LED引脚: PE9
  • 闪烁频率: 2Hz (每秒2次)

预期现象:
  ✓ 开发板自动复位
  ✓ PE9引脚的LED开始以2Hz频率闪烁
  ✓ LED亮250ms，灭250ms，循环闪烁

全部完成！请查看开发板LED是否闪烁 💡
```

---

## ❗ 常见问题

### Q1: 提示"找不到工具链"

**原因：** 工具链路径配置错误

**解决：**
1. 检查 `D:\arm_tool\bin` 目录是否存在
2. 确认目录中有 `arm-none-eabi-gcc.exe` 和 `arm-none-eabi-objcopy.exe`
3. 修改脚本中的 `TOOLCHAIN_PATH` 为正确路径

### Q2: 提示"开发板未连接"

**原因：** 找不到目标盘符

**解决：**
1. 检查 USB 线是否连接到开发板
2. 确认开发板已上电
3. 在"此电脑"中查看实际盘符
4. 如果盘符不是 E:，修改脚本中的 `TARGET_DRIVE`

### Q3: PowerShell 脚本无法运行

**原因：** 执行策略限制

**解决：**
```powershell
# 临时解决（推荐）
Set-ExecutionPolicy -ExecutionPolicy Bypass -Scope Process
.\flash.ps1

# 或使用批处理版本
.\flash.bat
```

### Q4: 编译失败

**原因：** 代码有错误或 CMake 配置问题

**解决：**
1. 检查代码是否有语法错误
2. 尝试清理并重新配置：
   ```powershell
   Remove-Item -Recurse -Force build\Debug\CMakeFiles
   cmake --preset Debug
   .\flash.ps1
   ```

### Q5: LED 不闪烁

**原因：** 可能是引脚配置或硬件问题

**解决：**
1. 按下开发板的复位按钮
2. 检查 `Core/Inc/led_task.h` 中的引脚配置
3. 确认 LED 确实在 PE9 引脚
4. 用万用表测量 PE9 引脚电压

---

## 🔧 高级用法

### 修改闪烁频率

编辑 `Core/Inc/led_task.h`：

```c
// 修改这个值改变闪烁频率
#define LED_TASK_BLINK_FREQ_HZ          5    // 改为 5Hz（更快）

// 其他示例：
// 1Hz  - 每秒闪烁 1 次（慢）
// 2Hz  - 每秒闪烁 2 次（当前）
// 5Hz  - 每秒闪烁 5 次（快）
// 10Hz - 每秒闪烁 10 次（很快）
```

修改后运行脚本重新烧录即可。

### 更换 LED 引脚

如果要更换 LED 引脚，编辑 `Core/Inc/led_task.h`：

```c
// 修改这些定义
#define LED_TASK_GPIO_PORT              GPIOE        // GPIO 端口
#define LED_TASK_GPIO_PIN               GPIO_PIN_9   // GPIO 引脚号
#define LED_TASK_GPIO_CLK_ENABLE()      __HAL_RCC_GPIOE_CLK_ENABLE()  // 时钟使能
```

### 只编译不烧录

如果只想编译固件而不烧录：

```powershell
# PowerShell
cmake --build build/Debug -j8

# 或批处理
cd build\Debug
cmake --build . -j8
```

### 只烧录不编译

如果固件已经编译好，只需烧录：

```powershell
# PowerShell
Copy-Item build/Debug/snake.bin E:\

# 或批处理
copy /Y build\Debug\snake.bin E:\
```

---

## 📝 脚本对比

| 特性 | flash.ps1 | flash.bat |
|------|-----------|-----------|
| 彩色输出 | ✅ | ❌ |
| 内存使用显示 | ✅ | ✅ |
| 错误检测 | ✅ 详细 | ✅ 基本 |
| 磁盘列表 | ✅ | ❌ |
| 兼容性 | PowerShell 5.0+ | 所有 Windows |
| 推荐度 | ⭐⭐⭐⭐⭐ | ⭐⭐⭐⭐ |

---

## 🎓 总结

- **推荐使用：** `flash.ps1`（功能更强大）
- **备用方案：** `flash.bat`（兼容性更好）
- **执行位置：** 项目根目录 `snake/` 下
- **配置要求：** 根据实际情况修改工具链路径和盘符

如有问题，请参考：
- `固件烧录操作指南.md` - 详细的故障排查
- `STM32_DEBUG_GUIDE.md` - 调试功能说明

---

**现在就试试吧！双击 `flash.ps1` 或 `flash.bat` 开始烧录！** 🚀
