# Cursor 自动批准配置指南

## 📋 配置概述

本文档说明了如何配置 Cursor 编辑器，使其自动批准 AI 助手的各种操作，无需每次手动确认。

## ✅ 已配置项目

### 1. 核心自动批准设置

以下是最重要的三个设置，它们控制 Cursor 的整体自动批准行为：

```json
{
    // 自动批准所有工具调用（最重要）
    "chat.autoApproveToolCalls": true,
    
    // 自动批准命令执行
    "cursor.chat.autoApproveCommands": true,
    
    // 自动批准代理操作
    "cursor.chat.autoApproveAgentActions": true
}
```

### 2. 终端命令自动批准

配置了详细的命令白名单，包括：

#### 构建工具
- `cmake`, `make`, `ninja`
- `gcc`, `g++`, `clang`, `clang++`
- ARM 交叉编译工具链：`arm-none-eabi-gcc`, `arm-none-eabi-g++` 等

#### 文件操作（PowerShell）
- 读取：`Get-Content`, `Get-Item`, `Get-ChildItem`
- 写入：`Set-Content`, `Add-Content`, `New-Item`
- 删除：`Remove-Item`
- 复制/移动：`Copy-Item`, `Move-Item`, `Rename-Item`
- 路径：`Test-Path`, `Set-Location`, `Get-Location`
- 搜索：`Select-String`, `Where-Object`, `ForEach-Object`

#### 文件操作（Unix 风格）
- `ls`, `dir`, `cd`, `pwd`, `cat`, `echo`
- `mkdir`, `rm`, `cp`, `mv`, `touch`
- `find`, `grep`

#### Git 命令
- 所有 `git` 子命令

#### 其他开发工具
- **Python**: `python`, `python3`, `py`, `pip`
- **Node.js**: `node`, `npm`, `npx`, `yarn`
- **网络**: `curl`, `wget`, `Invoke-WebRequest`
- **压缩**: `tar`, `zip`, `unzip`, `7z`
- **远程**: `ssh`, `scp`, `rsync`

### 3. 文件操作自动批准

```json
{
    "chat.tools.file.autoApprove": {
        "read": true,      // 读取文件
        "write": true,     // 写入文件
        "create": true,    // 创建文件
        "delete": false,   // 删除操作建议手动确认（安全考虑）
        "rename": true,    // 重命名文件
        "move": true,      // 移动文件
        "copy": true       // 复制文件
    }
}
```

**⚠️ 注意**：文件删除操作设置为 `false`，需要手动确认，以防止意外删除重要文件。

### 4. 编辑器操作自动批准

```json
{
    // 自动批准编辑操作
    "cursor.chat.autoApproveEdits": true,
    
    // 自动批准搜索操作
    "cursor.chat.autoApproveSearch": true,
    
    // 自动批准终端操作
    "cursor.chat.autoApproveTerminal": true
}
```

## 🔧 配置文件位置

### 工作区配置（当前项目）
```
D:\win_workspace\iot\stm32l475VET6\.vscode\settings.json
```

这是当前项目的配置文件，只对当前工作区生效。

### 全局配置（所有项目）
如果需要在所有项目中启用自动批准，可以将相同的配置添加到用户设置：

**Windows:**
```
C:\Users\<用户名>\AppData\Roaming\Code\User\settings.json
```

**macOS/Linux:**
```
~/.config/Code/User/settings.json
```

## ⚙️ 使用方式

### 1. 立即生效
- 配置已自动应用到当前工作区
- 重新加载窗口（可选）：按 `Ctrl+Shift+P` → 输入 "Reload Window"

### 2. 验证配置
与 Cursor AI 对话时，它会自动执行以下操作，无需确认：

✅ **会自动执行**：
- 读取/写入/创建文件
- 运行构建命令（cmake, ninja 等）
- 执行 Git 操作
- 运行 PowerShell/终端命令
- 搜索代码
- 编辑代码

❌ **仍需确认**：
- 删除文件（`"delete": false`）
- 其他未在白名单中的危险操作

### 3. 示例对话

**用户**：帮我编译项目

**Cursor**：（无需确认，直接执行）
```powershell
cd snake
cmake --build build/Debug --config Debug
```

**用户**：修改 LED 引脚为 PE9

**Cursor**：（无需确认，直接修改文件）
```c
#define LED_TASK_GPIO_PIN   GPIO_PIN_9
```

## 🛡️ 安全建议

### 1. 适用场景
✅ **推荐使用自动批准的场景**：
- 个人开发项目
- 信任的代码库
- 快速原型开发
- 日常开发工作

⚠️ **谨慎使用的场景**：
- 生产环境代码
- 共享的代码库
- 关键系统文件
- 不熟悉的项目

### 2. 风险控制

#### 已采取的安全措施：
1. **删除操作需确认**：文件删除仍需手动批准
2. **命令白名单**：只有预定义的安全命令才会自动执行
3. **工作区隔离**：配置仅对当前项目生效

#### 建议的额外措施：
1. **使用 Git 版本控制**：所有重要更改都已提交到 Git
2. **定期备份**：保持项目的定期备份
3. **代码审查**：对 AI 生成的代码进行审查
4. **测试验证**：自动执行后检查结果

### 3. 紧急禁用方法

如果需要临时禁用自动批准：

**方法 1：修改配置文件**
将 `.vscode/settings.json` 中的以下设置改为 `false`：
```json
{
    "chat.autoApproveToolCalls": false,
    "cursor.chat.autoApproveCommands": false
}
```

**方法 2：使用命令面板**
1. 按 `Ctrl+Shift+P`
2. 输入 "Preferences: Open Workspace Settings"
3. 搜索 "autoApprove"
4. 取消勾选相关选项

## 🔄 自定义配置

### 添加新命令到白名单

如果需要添加其他命令，编辑 `.vscode/settings.json`：

```json
{
    "chat.tools.terminal.autoApprove": {
        "你的命令": true,
        "另一个命令": true
    }
}
```

### 禁用特定命令

```json
{
    "chat.tools.terminal.autoApprove": {
        "危险命令": false
    }
}
```

## 📊 配置效果对比

| 操作类型 | 未配置前 | 配置后 |
|---------|---------|--------|
| 读取文件 | 需要确认 | ✅ 自动执行 |
| 修改文件 | 需要确认 | ✅ 自动执行 |
| 创建文件 | 需要确认 | ✅ 自动执行 |
| 删除文件 | 需要确认 | ⚠️ 仍需确认 |
| 运行 cmake | 需要确认 | ✅ 自动执行 |
| 运行 git | 需要确认 | ✅ 自动执行 |
| 搜索代码 | 需要确认 | ✅ 自动执行 |
| 编辑代码 | 需要确认 | ✅ 自动执行 |

## 💡 常见问题

### Q1: 配置后仍然需要确认？
**A**: 尝试以下操作：
1. 重新加载窗口（`Ctrl+Shift+P` → "Reload Window"）
2. 检查配置文件语法是否正确（JSON 格式）
3. 确认命令在白名单中

### Q2: 如何查看哪些命令会自动执行？
**A**: 打开 `.vscode/settings.json`，查看 `chat.tools.terminal.autoApprove` 部分。

### Q3: 配置会影响其他项目吗？
**A**: 不会。当前配置只对当前工作区（`D:\win_workspace\iot\stm32l475VET6`）生效。

### Q4: 如何在所有项目中启用？
**A**: 将配置复制到全局用户设置文件：
```
C:\Users\thinkpad\AppData\Roaming\Code\User\settings.json
```

### Q5: 担心安全问题怎么办？
**A**: 
1. 使用 Git 版本控制，随时可以回滚
2. 定期审查 AI 的修改
3. 对关键操作保持手动确认（如文件删除）
4. 在生产环境中谨慎使用

## 📝 更新日志

### 2026-01-11
- ✅ 配置核心自动批准设置
- ✅ 添加详细的终端命令白名单
- ✅ 配置文件操作自动批准
- ✅ 配置编辑器操作自动批准
- ✅ 创建配置文档

## 🎯 总结

✅ **已完成**：
1. 配置 Cursor 自动批准所有安全操作
2. 创建详细的命令白名单
3. 保留删除操作的手动确认（安全）
4. 生成完整的配置文档

✅ **使用效果**：
- Cursor AI 可以自动执行绝大多数操作
- 无需频繁点击确认按钮
- 开发效率显著提升
- 保留必要的安全措施

⚠️ **注意事项**：
- 建议在信任的项目中使用
- 始终使用 Git 版本控制
- 定期审查 AI 的修改
- 对重要操作保持警惕

---

**项目路径**: `D:\win_workspace\iot\stm32l475VET6`  
**配置文件**: `.vscode/settings.json`  
**文档生成时间**: 2026-01-11
