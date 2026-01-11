# STM32L475VET6 固件烧录指南

## ✅ 开发板连接状态
检测到：**MBED microcontroller USB Device** - 开发板已连接

---

## 🚀 方法一：使用 Cursor 调试功能烧录（最简单）

### 步骤：
1. **确保固件已编译**
   ```
   snake/build/Debug/snake.elf ✓
   ```

2. **在 Cursor 中按 F5**
   - 或点击顶部菜单：运行 → 启动调试
   - 或按 `Ctrl+Shift+D` 打开调试面板，点击绿色播放按钮

3. **选择调试配置**
   选择：**"STM32 Debug (Cortex-Debug)"**

4. **自动烧录**
   - Cursor 会自动将固件烧录到开发板
   - 烧录完成后自动运行
   - 蓝色 LED (PE5) 开始闪烁

5. **停止调试**
   - 按 `Shift+F5` 停止调试
   - 程序会继续在开发板上运行

---

## 💻 方法二：使用命令行烧录（OpenOCD）

### 使用 OpenOCD（如果已安装）：

```powershell
# 创建烧录脚本
cd D:\win_workspace\iot\stm32l475VET6\snake
```

创建文件 `flash.sh` 或直接运行：
```bash
openocd -f interface/stlink.cfg -f target/stm32l4x.cfg -c "program build/Debug/snake.elf verify reset exit"
```

---

## 📦 方法三：使用 MBED 拖放烧录（最快捷）

您的开发板显示为 **MBED microcontroller**，可以使用拖放方式：

### 步骤：
1. **转换 ELF 为 BIN 格式**
   ```powershell
   cd D:\win_workspace\iot\stm32l475VET6\snake
   arm-none-eabi-objcopy -O binary build/Debug/snake.elf build/Debug/snake.bin
   ```

2. **找到 MBED 盘符**
   - 在"此电脑"中应该能看到一个名为 "MBED" 或类似名称的 U 盘
   - 记下盘符（例如 E:、F: 等）

3. **拖放或复制固件**
   ```powershell
   # 方式 A：使用命令复制（假设 MBED 盘符是 E:）
   Copy-Item build/Debug/snake.bin E:\
   
   # 方式 B：使用文件管理器
   # 直接将 snake.bin 拖放到 MBED 盘符
   ```

4. **等待烧录完成**
   - LED 闪烁表示正在烧录
   - 烧录完成后 MBED 盘会自动断开并重新连接
   - 蓝色 LED 开始按 2Hz 频率闪烁

---

## 🛠️ 方法四：使用 STM32CubeProgrammer（专业工具）

### 如果已安装 STM32CubeProgrammer：

#### GUI 方式：
1. 打开 STM32CubeProgrammer
2. 右上角选择连接方式：**ST-LINK**
3. 点击 **Connect（连接）**
4. 点击 **Open file（打开文件）**，选择 `snake.elf`
5. 点击 **Download（下载）** 开始烧录
6. 烧录完成后点击 **Disconnect（断开）**

#### 命令行方式：
```powershell
STM32_Programmer_CLI.exe -c port=SWD -w build/Debug/snake.elf -v -rst
```

### 如果未安装：
下载地址：https://www.st.com/zh/development-tools/stm32cubeprog.html

---

## 🎯 推荐方案（按简单程度排序）

### 1️⃣ 最简单：MBED 拖放（推荐新手）
```powershell
# 一键转换并准备烧录
cd D:\win_workspace\iot\stm32l475VET6\snake
arm-none-eabi-objcopy -O binary build/Debug/snake.elf build/Debug/snake.bin

# 然后拖放 snake.bin 到 MBED 盘符
```

### 2️⃣ 最方便：Cursor 调试（推荐开发调试）
```
直接按 F5，自动烧录 + 调试
```

### 3️⃣ 最灵活：命令行工具
```powershell
# 使用项目中的任务
Ctrl+Shift+P → Tasks: Run Task → Flash with ST-LINK
```

---

## ⚡ 快速烧录命令（复制即用）

### 立即执行 MBED 方式烧录：

```powershell
# 1. 转换固件格式
cd D:\win_workspace\iot\stm32l475VET6\snake
D:\arm_tool\bin\arm-none-eabi-objcopy.exe -O binary build/Debug/snake.elf build/Debug/snake.bin

# 2. 查找 MBED 盘符
Get-Volume | Where-Object { $_.FileSystemLabel -match "MBED|DIS|NODE" }

# 3. 复制固件（替换 X: 为实际盘符）
# Copy-Item build/Debug/snake.bin X:\
```

---

## 📊 验证烧录成功

烧录成功的标志：
1. ✅ 烧录过程没有报错
2. ✅ 开发板自动复位
3. ✅ **蓝色 LED (PE5) 开始以 2Hz 频率闪烁**
   - 每秒闪烁 2 次
   - 亮 250ms，灭 250ms

如果 LED 不闪烁：
- 检查 PE5 是否为开发板的蓝色 LED 引脚
- 按下开发板复位按钮重新启动
- 重新烧录固件

---

## 🔧 故障排查

### 问题 1：找不到 MBED 盘符
**解决方案：**
```powershell
# 检查所有可移动磁盘
Get-Volume | Where-Object { $_.DriveType -eq "Removable" }
```

### 问题 2：烧录失败
**解决方案：**
1. 重新插拔 USB 线
2. 按下开发板复位按钮
3. 尝试使用不同的 USB 端口
4. 检查 USB 线是否支持数据传输（有些只支持充电）

### 问题 3：Cursor 调试无法连接
**解决方案：**
```powershell
# 检查调试器连接
Get-PnpDevice | Where-Object { $_.FriendlyName -match "ST-LINK" }
```

如果没有显示 ST-LINK，说明可能需要安装驱动。

---

## 📝 当前项目信息

- **固件位置：** `D:\win_workspace\iot\stm32l475VET6\snake\build\Debug\snake.elf`
- **目标芯片：** STM32L475VET6
- **LED 引脚：** PE5（蓝色 LED）
- **闪烁频率：** 2Hz（每秒 2 次）
- **连接状态：** ✅ MBED microcontroller 已连接

---

## 🎉 开始烧录！

选择最适合您的方式开始烧录吧！我推荐先尝试 **方法三（MBED 拖放）**，最简单快捷。
