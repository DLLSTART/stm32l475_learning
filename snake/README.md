# STM32L475VET6 项目目录结构

## 📁 目录说明

```
stm32l475VET6/snake/
├── script/              # 脚本目录
│   ├── flash_simple.ps1 # 烧录脚本（推荐）
│   ├── flash.ps1        # 完整烧录脚本
│   ├── auto_submit.ps1  # 自动提交脚本
│   └── ...
│
├── doc/                 # 文档目录
│   ├── TF卡功能开发完成报告.md
│   ├── TF卡快速使用指南.md
│   ├── 项目修改总结.md
│   └── ...
│
├── Core/                # 核心代码
│   ├── Inc/             # 头文件
│   └── Src/             # 源文件
│
├── build/               # 编译输出
│   └── Debug/
│       ├── snake.elf
│       └── snake.bin
│
└── ...
```

## 🚀 快速开始

### 编译项目
```powershell
cd build\Debug
cmake --build .
```

### 烧录固件
```powershell
# 方法1：简化脚本（推荐）
.\script\flash_simple.ps1

# 方法2：完整脚本
.\script\flash.ps1
```

### 查看串口输出
- 波特率：115200
- 数据位：8
- 停止位：1
- 校验：无

## 📖 主要功能

### TF卡功能
- ✅ SPI1驱动
- ✅ SD卡读写
- ✅ 串口命令系统
- ✅ FatFS文件系统支持

### LCD显示
- ✅ SPI3驱动
- ✅ ST7789控制器
- ✅ 240x320分辨率

### 传感器
- ✅ ICM20608 (I2C)
- ✅ 姿态解算

## 📝 串口命令

```bash
help                      # 显示帮助
sd init                   # 初始化SD卡
sd info                   # 显示卡信息
sd read <sector>          # 读取扇区
sd write <sector>         # 写入测试数据
sd scan <start> <count>   # 扫描扇区
```

## 📚 文档

所有文档位于 `doc/` 目录：
- **TF卡功能开发完成报告.md** - 详细技术文档
- **TF卡快速使用指南.md** - 用户使用手册
- **项目修改总结.md** - 修改清单
- **LCD调试完整文档.md** - LCD调试指南
- **ICM20608使用指南.md** - IMU传感器指南

## ⚙️ 配置文件

### 烧录脚本配置
编辑 `script/flash_simple.ps1`：
```powershell
$TOOLCHAIN_PATH = "D:\arm_tool\bin"  # 工具链路径
$TARGET_DRIVE = "E:"                  # 开发板驱动器
```

## 🔧 开发工具

- **编译器**: ARM GCC
- **构建系统**: CMake
- **调试器**: ST-LINK
- **IDE**: Cursor/VSCode

## 📌 引脚配置

### TF卡 (SPI1)
- PA5: SPI1_SCK
- PA6: SPI1_MISO
- PA7: SPI1_MOSI
- PC3: SD_CS

### LCD (SPI3)
- PB3: SPI3_SCK
- PB5: SPI3_MOSI
- PD7: LCD_CS
- PB4: LCD_DC
- PB6: LCD_RST
- PB7: LCD_PWR

### 串口 (UART1)
- PA9: UART1_TX
- PA10: UART1_RX

## 🐛 故障排查

### 编译失败
```powershell
# 清理并重新编译
cd build\Debug
cmake --build . --clean-first
```

### 烧录失败
1. 检查USB连接
2. 确认开发板电源
3. 查看驱动器盘符是否为E:

### 串口无输出
1. 波特率设置115200
2. 检查ST-LINK虚拟COM口
3. 按复位按钮

## 📄 许可证

本项目基于STM32Cube HAL库开发。

---

**版本**: 1.0  
**最后更新**: 2026-01-18  
**芯片**: STM32L475VET6  
**开发板**: Pandora IOT Board
