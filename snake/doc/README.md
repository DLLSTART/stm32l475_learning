# 文档索引 (Documentation Index)

本目录包含STM32L475VET6项目的所有文档。

## 📚 文档分类

### 🎯 TF卡功能 (SD Card)
- **TF卡功能开发完成报告.md** - 详细技术文档，包含完整的开发过程和实现细节
- **TF卡快速使用指南.md** - 用户使用手册，快速上手指南
- **项目修改总结.md** - 代码修改清单和变更说明

### 🖥️ LCD显示 (LCD Display)
- **LCD调试完整文档.md** - LCD调试全流程文档
- **LCD深度诊断报告.md** - LCD问题诊断和解决方案
- **LCD屏幕诊断指南.md** - LCD屏幕故障排查
- **LCD配置问题诊断和解决方案.md** - LCD配置相关问题
- **LCD显示屏使用指南.md** - LCD使用说明

### 📡 IMU传感器 (ICM20608)
- **ICM20608使用指南.md** - ICM20608传感器使用说明
- **ICM20608功能完成总结.md** - IMU功能开发总结
- **IMU增强日志说明.md** - IMU日志功能说明
- **I2C问题诊断报告.md** - I2C通信问题排查

### 🔧 调试与开发 (Debug & Development)
- **STM32调试完全指南.md** - STM32完整调试指南
- **STM32_DEBUG_GUIDE.md** - STM32调试快速参考
- **ST-Link调试快速指南.md** - ST-Link使用说明
- **调试启动指南.md** - 调试环境启动
- **调试状态检查指南.md** - 调试状态诊断
- **调试输出使用指南.md** - 调试输出配置
- **调试工具安装完成报告.md** - 工具安装说明
- **准备调试.md** - 调试准备工作

### 🔨 编译与烧录 (Build & Flash)
- **编译烧录完成报告.md** - 编译烧录流程
- **固件烧录报告.md** - 固件烧录说明
- **固件烧录操作指南.md** - 烧录操作步骤
- **FLASH_GUIDE.md** - Flash烧录指南
- **FLASH_README.md** - Flash功能说明

### 📝 日志与输出 (Logging)
- **UART输出配置完成.md** - UART输出配置
- **所有Log统一串口输出完成.md** - 日志系统统一
- **英文Log和完整陀螺仪输出完成.md** - 日志格式说明
- **按键操作Log添加完成.md** - 按键日志功能
- **通过ST-Link查看Log指南.md** - 日志查看方法

### 🎮 按键与LED (Key & LED)
- **按键控制RGB_LED开发文档.md** - RGB LED控制开发
- **按键控制RGB_LED功能总结.md** - LED功能总结

### 🛡️ 内存保护 (Memory Protection)
- **内存保护机制使用指南.md** - 内存保护功能说明
- **内存保护机制完成总结.md** - 内存保护实现总结

### 🔧 开发工具配置 (Development Tools)
- **CLANGD_FIX_GUIDE.md** - Clangd配置指南
- **CURSOR_自动批准配置指南.md** - Cursor IDE配置
- **GIT_PUSH_GUIDE.md** - Git推送指南
- **SSH_密钥使用指南.md** - SSH密钥配置
- **AUTO_SUBMIT_README.md** - 自动提交说明

### 📦 资源工具 (Resource Tools)
- **resource_README_xlsx工具.md** - Excel转Markdown工具
- **resource_完成总结_xlsx工具.md** - 工具完成总结
- **resource_项目总结.md** - 资源项目总结
- **resource_快速开始.md** - 资源工具快速开始

### 📋 项目管理 (Project Management)
- **项目整理完成总结.md** - 项目结构整理总结

---

## 📖 推荐阅读顺序

### 新手入门
1. 先阅读 **项目根目录的 README.md** 了解项目概况
2. **TF卡快速使用指南.md** - 快速上手TF卡功能
3. **固件烧录操作指南.md** - 学习如何烧录固件
4. **UART输出配置完成.md** - 配置串口输出

### 功能开发
1. **TF卡功能开发完成报告.md** - 详细技术实现
2. **ICM20608使用指南.md** - IMU传感器使用
3. **LCD调试完整文档.md** - LCD显示开发

### 问题排查
1. **STM32调试完全指南.md** - 完整调试流程
2. **LCD深度诊断报告.md** - LCD问题解决
3. **I2C问题诊断报告.md** - I2C故障排查

---

## 🔗 相关资源

### 硬件资料
- 引脚分配表：`../resource/markdown/潘多拉STM32L4开发板IO引脚分配表.md`

### 代码
- 源代码：`../Core/Src/`
- 头文件：`../Core/Inc/`

### 脚本
- 烧录脚本：`../script/flash_simple.ps1`
- 其他脚本：`../script/`

---

## 📝 文档编写规范

所有新建的.md文档都应放在此目录（`doc/`）下，以保持项目结构清晰。

### 文档命名规范
- 使用有意义的中文或英文名称
- 功能相关的文档以功能名开头（如：LCD_xxx.md）
- 工具相关的文档以 resource_ 开头
- 英文文档使用大写加下划线（如：DEBUG_GUIDE.md）

---

**文档总数**: 41个  
**最后更新**: 2026-01-18  
**维护人**: 开发团队

如需添加新文档，请遵循以上分类和命名规范。
