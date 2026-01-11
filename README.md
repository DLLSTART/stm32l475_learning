# STM32L475VET6 开发项目

基于 STM32L475VET6 微控制器的嵌入式开发项目，使用 FreeRTOS 实时操作系统。

## 📋 项目信息

- **芯片型号：** STM32L475VET6
- **开发板：** MBED 兼容开发板
- **RTOS：** FreeRTOS
- **构建系统：** CMake + Ninja
- **工具链：** arm-none-eabi-gcc 15.2.1

## ✨ 功能特性

- ✅ FreeRTOS 任务调度
- ✅ LED 闪烁控制（PE9 引脚，2Hz 频率）
- ✅ CMake 构建配置
- ✅ 一键烧录脚本
- ✅ 完整的开发文档

## 🚀 快速开始

### 环境要求

- Windows 10/11
- arm-none-eabi-gcc 工具链
- CMake 3.22+
- Ninja 构建工具
- Git (for Windows)

### 克隆项目

```bash
git clone git@github.com:YOUR_USERNAME/stm32l475VET6.git
cd stm32l475VET6
```

### 编译固件

```bash
cd snake
cmake --preset Debug
cmake --build build/Debug
```

### 烧录固件

#### 方法 1：一键烧录（推荐）
```powershell
cd snake
.\flash.ps1
```

#### 方法 2：手动烧录
```powershell
# 转换为 BIN 格式
arm-none-eabi-objcopy -O binary build/Debug/snake.elf build/Debug/snake.bin

# 复制到开发板（假设盘符是 E:）
copy build\Debug\snake.bin E:\
```

## 📁 项目结构

```
stm32l475VET6/
├── snake/                      # 主项目目录
│   ├── Core/                   # 核心代码
│   │   ├── Inc/               # 头文件
│   │   │   ├── led_task.h    # LED 任务
│   │   │   ├── gpio.h        # GPIO 配置
│   │   │   └── main.h        # 主程序
│   │   └── Src/               # 源文件
│   │       ├── led_task.c    # LED 任务实现
│   │       ├── freertos.c    # FreeRTOS 配置
│   │       ├── gpio.c        # GPIO 实现
│   │       └── main.c        # 主程序
│   ├── Drivers/               # HAL 驱动
│   │   ├── CMSIS/            # CMSIS 标准接口
│   │   └── STM32L4xx_HAL_Driver/
│   ├── Middlewares/           # 中间件
│   │   └── Third_Party/
│   │       └── FreeRTOS/     # FreeRTOS 源码
│   ├── cmake/                 # CMake 配置
│   ├── build/                 # 构建输出（不提交）
│   ├── flash.ps1             # 一键烧录脚本
│   ├── flash.bat             # 批处理烧录脚本
│   ├── FLASH_README.md       # 烧录说明
│   └── CMakeLists.txt        # CMake 配置
├── .vscode/                   # VSCode 配置
│   ├── launch.json           # 调试配置
│   ├── tasks.json            # 构建任务
│   └── settings.json         # 编辑器设置
├── 固件烧录操作指南.md        # 详细烧录文档
├── SSH_密钥使用指南.md        # SSH 配置文档
├── STM32_DEBUG_GUIDE.md      # 调试指南
├── copy_ssh_key.ps1          # SSH 公钥复制工具
├── .gitignore                # Git 忽略配置
└── README.md                 # 本文件
```

## 🎯 LED 闪烁任务

### 功能说明
- LED 引脚：PE9
- 闪烁频率：2Hz（每秒闪烁 2 次）
- 任务优先级：Low
- 堆栈大小：1024 字节

### 修改闪烁频率

编辑 `snake/Core/Inc/led_task.h`：

```c
// 修改这个值改变闪烁频率
#define LED_TASK_BLINK_FREQ_HZ          5    // 改为 5Hz

// 示例：
// 1Hz  - 每秒闪烁 1 次（慢）
// 2Hz  - 每秒闪烁 2 次（当前）
// 5Hz  - 每秒闪烁 5 次（快）
// 10Hz - 每秒闪烁 10 次（很快）
```

修改后运行 `.\flash.ps1` 重新烧录即可。

## 🔧 开发工具

### VSCode 扩展
- Cortex-Debug - ARM 调试
- STM32 VSCode Extension - ST 官方扩展
- CMake Tools - CMake 支持
- C/C++ - 代码智能提示

### 调试
按 `F5` 启动调试，支持：
- 断点调试
- 变量监视
- 外设寄存器查看
- FreeRTOS 任务查看
- 内存查看

## 📊 内存使用

当前固件内存使用情况：

```
Memory region         Used Size  Region Size  %age Used
             RAM:        8080 B        96 KB      8.22%
            RAM2:           0 B        32 KB      0.00%
           FLASH:       19312 B       512 KB      3.68%
```

## 📚 文档

- [固件烧录操作指南.md](固件烧录操作指南.md) - 完整的固件烧录说明
- [SSH_密钥使用指南.md](SSH_密钥使用指南.md) - SSH 密钥配置和使用
- [STM32_DEBUG_GUIDE.md](STM32_DEBUG_GUIDE.md) - 调试工具使用指南
- [snake/FLASH_README.md](snake/FLASH_README.md) - 烧录脚本使用说明

## 🛠️ 故障排查

### 编译失败
```bash
# 清理并重新配置
cd snake
Remove-Item -Recurse -Force build/Debug/CMakeFiles
cmake --preset Debug
```

### 烧录失败
1. 检查 USB 连接
2. 确认开发板盘符（默认 E:）
3. 运行 `.\flash.ps1` 查看详细错误

### LED 不闪烁
1. 按下开发板复位按钮
2. 检查 LED 是否在 PE9 引脚
3. 重新烧录固件

## 🤝 贡献

欢迎提交 Issue 和 Pull Request！

## 📄 许可证

本项目使用 MIT 许可证。详见 [LICENSE](LICENSE) 文件。

## 👨‍💻 作者

- **开发者：** STM32 Developer
- **联系方式：** stm32_dev@thinkpad

## 🙏 致谢

- STMicroelectronics - HAL 库和 CMSIS
- FreeRTOS - 实时操作系统
- ARM - Cortex-M4 架构

## 🔗 相关链接

- [STM32L4 系列官方文档](https://www.st.com/zh/microcontrollers-microprocessors/stm32l4-series.html)
- [FreeRTOS 官方网站](https://www.freertos.org/)
- [ARM Cortex-M4 技术文档](https://developer.arm.com/Processors/Cortex-M4)

---

**最后更新：** 2026-01-11
**固件版本：** v1.0
**项目状态：** 活跃开发中 🚀
