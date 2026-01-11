# STM32L475VET6 调试与下载工具配置指南

## 已安装的扩展 ✓

您的 Cursor 已经安装了完整的 STM32 开发工具链：

### 调试工具
- ✅ **Cortex-Debug** (marus25.cortex-debug) - ARM Cortex 调试器
- ✅ **STM32 Cube Debug Core** - ST 官方调试核心
- ✅ **STM32 Cube Debug ST-LINK GDB Server** - ST-LINK 调试器支持
- ✅ **Memory View** - 内存查看器
- ✅ **Peripheral Viewer** - 外设寄存器查看器
- ✅ **RTOS Views** - FreeRTOS 任务查看器

### 构建工具
- ✅ **STM32 Cube IDE Build CMake** - CMake 构建支持
- ✅ **STM32 VSCode Extension** - ST 官方扩展
- ✅ **ARM CMSIS Solution** - ARM CMSIS 支持

---

## 需要安装的外部工具

### 1. STM32CubeProgrammer（推荐）

**用途：** 烧录固件、读写 Flash、芯片擦除

**下载地址：**
- 官方网站：https://www.st.com/zh/development-tools/stm32cubeprog.html
- 直接下载（需要注册 ST 账号）：https://www.st.com/content/st_com/en/products/development-tools/software-development-tools/stm32-software-development-tools/stm32-programmers/stm32cubeprog.html

**安装步骤：**
```powershell
# 下载后默认安装到：
# C:\Program Files\STMicroelectronics\STM32Cube\STM32CubeProgrammer
```

**命令行工具：**
```powershell
# 安装后将以下路径添加到系统 PATH：
# C:\Program Files\STMicroelectronics\STM32Cube\STM32CubeProgrammer\bin
```

### 2. ST-LINK 驱动程序

**检查驱动：**
```powershell
# 在设备管理器中查看是否有 "STMicroelectronics STLink dongle" 设备
```

**如需安装驱动：**
- 从 ST 官网下载：https://www.st.com/en/development-tools/stsw-link009.html
- 或使用 STM32CubeProgrammer 自带的驱动程序

---

## 快速使用指南

### 方法 1：使用 Cursor 内置调试功能（推荐）

#### 步骤 1：构建项目
```bash
# 方式 A：使用快捷键
Ctrl+Shift+B

# 方式 B：使用命令面板
Ctrl+Shift+P → Tasks: Run Build Task

# 方式 C：使用终端
cd snake
cmake --build build/Debug
```

#### 步骤 2：开始调试
```bash
# 1. 连接开发板到电脑（通过 USB ST-LINK 口）
# 2. 按 F5 或点击菜单：运行 → 启动调试
# 3. 选择调试配置：
#    - "STM32 Debug (Cortex-Debug)" - 使用 Cortex-Debug 扩展
#    - "STM32 Debug (STM32 VSCode Extension)" - 使用 ST 官方扩展
```

#### 调试功能：
- 🔴 **断点** - 在代码行号左侧点击设置断点
- ⏯️ **单步执行** - F10（单步跳过）/ F11（单步进入）
- ▶️ **继续运行** - F5
- ⏹️ **停止调试** - Shift+F5
- 🔍 **变量监视** - 左侧调试面板的"变量"和"监视"窗口
- 📊 **外设寄存器** - 查看 GPIO、定时器等外设状态

### 方法 2：使用 STM32CubeProgrammer（仅下载）

安装后使用命令行：
```powershell
# 连接并烧录固件
STM32_Programmer_CLI.exe -c port=SWD -w snake/build/Debug/snake.elf -v -rst

# 或使用 GUI 界面
STM32CubeProgrammer.exe
```

### 方法 3：使用扩展自带的烧录功能

```bash
# 按 Ctrl+Shift+P 打开命令面板
# 输入：STM32: Flash Device
# 选择编译好的 .elf 文件
```

---

## 验证配置

### 检查开发板连接
```powershell
# 在 PowerShell 中运行：
Get-PnpDevice | Where-Object { $_.FriendlyName -match "ST" }
```

应该显示类似：
```
Status  Class   FriendlyName
------  -----   ------------
OK      USB     STMicroelectronics STLink dongle
```

### 测试编译和烧录流程

1. **编译项目：**
   ```bash
   cd D:\win_workspace\iot\stm32l475VET6\snake
   cmake --build build/Debug
   ```

2. **烧录固件（使用 Cursor）：**
   - 按 `F5` 开始调试
   - 固件会自动烧录并运行

3. **观察 LED：**
   - 开发板上的蓝色 LED (PE5) 应该以 2Hz 频率闪烁
   - 每秒闪烁 2 次

---

## 已创建的配置文件

### `.vscode/launch.json` - 调试配置
包含 3 个调试配置：
1. **STM32 Debug (Cortex-Debug)** - 完整调试功能，支持 SWO 追踪
2. **STM32 Debug (STM32 VSCode Extension)** - ST 官方调试器
3. **STM32 Attach (Cortex-Debug)** - 附加到运行中的设备

### `.vscode/tasks.json` - 构建任务
包含 4 个任务：
1. **Build Project** (Ctrl+Shift+B) - 构建项目
2. **Clean Build** - 清理构建
3. **Configure CMake** - 重新配置 CMake
4. **Flash with ST-LINK** - 使用 ST-LINK 烧录

---

## 常见问题

### Q1: 找不到调试器
**解决方案：**
1. 检查 USB 线是否连接到 ST-LINK 口（不是普通 USB 口）
2. 在设备管理器中查看驱动是否正常
3. 重新拔插 USB 线

### Q2: 调试时提示找不到 GDB Server
**解决方案：**
```powershell
# 检查扩展是否正确安装
code --list-extensions | Select-String "cortex-debug"

# 如果需要重新安装
code --install-extension marus25.cortex-debug
```

### Q3: 烧录失败
**解决方案：**
1. 确保开发板已上电
2. 尝试按下开发板的复位按钮
3. 检查 BOOT0 引脚是否正确配置（应该接地）

### Q4: 下载 STM32CubeProgrammer
如果官网下载慢，可以使用以下镜像：
- 国内镜像：https://mirrors.tuna.tsinghua.edu.cn/

---

## 下一步操作

### 1. 如果还没有安装 STM32CubeProgrammer：

**快速安装（推荐使用 Cursor 内置功能）：**
您已经有完整的调试扩展，可以直接使用 Cursor 的调试功能，不需要单独安装 STM32CubeProgrammer。

**仅在需要独立烧录工具时安装：**
访问：https://www.st.com/zh/development-tools/stm32cubeprog.html

### 2. 测试当前配置：

```bash
# 1. 确保开发板已连接
# 2. 在 Cursor 中按 F5
# 3. 选择 "STM32 Debug (Cortex-Debug)"
# 4. 观察是否成功启动调试器
```

### 3. 如果调试失败：

请运行以下命令并提供输出结果：
```powershell
# 检查 ST-LINK 连接
Get-PnpDevice | Where-Object { $_.FriendlyName -match "ST" }

# 检查已安装的调试扩展
code --list-extensions | Select-String "debug"
```

---

## 总结

✅ **已配置：**
- Cortex-Debug 扩展
- STM32 官方调试扩展
- 调试配置文件 (launch.json)
- 构建任务 (tasks.json)
- FreeRTOS 任务查看器
- 外设寄存器查看器

⚠️ **待确认：**
- ST-LINK 驱动是否正常
- 开发板是否已连接

📝 **建议操作：**
1. 按 F5 尝试启动调试
2. 如果失败，检查驱动和连接
3. 如需独立烧录工具，安装 STM32CubeProgrammer

---

现在您可以直接按 **F5** 开始调试了！
