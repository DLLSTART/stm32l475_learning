# SSH 密钥对生成说明

## ✅ SSH 密钥对已成功生成

**生成时间：** 2026-01-11 21:32:34

---

## 📁 密钥文件位置

密钥文件保存在：`C:\Users\thinkpad\.ssh\`

### 文件列表：

1. **`id_ed25519`** - 私钥（411 字节）
   - ⚠️ **非常重要：绝对不要分享或公开此文件！**
   - 这是您的身份凭证，类似密码
   - 妥善保管，不要上传到任何地方

2. **`id_ed25519.pub`** - 公钥（100 字节）
   - ✅ 可以安全地分享给服务器
   - 用于添加到 GitHub、GitLab、服务器等

---

## 🔑 密钥信息

### 密钥类型：
- **算法：** ED25519
- **密钥长度：** 256 位
- **标识：** stm32_dev@thinkpad

### 密钥指纹：
```
SHA256:QyqJXVnyoKsk1O2OcaLSBpwgdKLnbbkSm3u6E7DCS04
```

### 公钥内容：
```
ssh-ed25519 AAAAC3NzaC1lZDI1NTE5AAAAIFawRCOcPzKa3ZnuhTdD9BqUIVZCRVXFiHexv9Hy2aVb stm32_dev@thinkpad
```

---

## 🚀 如何使用

### 1. 添加到 GitHub

#### 步骤 1：复制公钥
```powershell
# 方式 A：在终端复制
Get-Content "$env:USERPROFILE\.ssh\id_ed25519.pub" | Set-Clipboard
Write-Host "公钥已复制到剪贴板" -ForegroundColor Green

# 方式 B：直接查看并手动复制
Get-Content "$env:USERPROFILE\.ssh\id_ed25519.pub"
```

#### 步骤 2：添加到 GitHub
1. 访问 GitHub：https://github.com/settings/keys
2. 点击 **"New SSH key"**
3. 标题填写：`STM32 Development PC`
4. 密钥类型选择：**Authentication Key**
5. 在 "Key" 框中粘贴公钥内容
6. 点击 **"Add SSH key"**

#### 步骤 3：测试连接
```powershell
# 设置 Git SSH 路径
$env:GIT_SSH = "D:\Git\usr\bin\ssh.exe"

# 测试 GitHub 连接
ssh -T git@github.com
```

如果看到类似输出，说明成功：
```
Hi username! You've successfully authenticated, but GitHub does not provide shell access.
```

### 2. 添加到 GitLab

1. 访问 GitLab：https://gitlab.com/-/profile/keys
2. 在 "Key" 框中粘贴公钥内容
3. 标题填写：`STM32 Development PC`
4. 过期日期：可选（建议设置为 1 年后）
5. 点击 **"Add key"**

### 3. 添加到远程服务器

```bash
# 如果服务器是 Linux，使用以下命令：
ssh-copy-id -i ~/.ssh/id_ed25519.pub username@server_ip

# 或手动添加：
cat ~/.ssh/id_ed25519.pub | ssh username@server_ip "mkdir -p ~/.ssh && cat >> ~/.ssh/authorized_keys"
```

---

## 🔧 配置 Git 使用 SSH

### 全局配置 Git 使用 SSH

```powershell
# 设置 Git 默认使用的 SSH 程序
git config --global core.sshCommand "D:/Git/usr/bin/ssh.exe"

# 验证配置
git config --global --get core.sshCommand
```

### 克隆仓库时使用 SSH

```bash
# GitHub
git clone git@github.com:username/repository.git

# GitLab
git clone git@gitlab.com:username/repository.git

# 自定义服务器
git clone username@server_ip:/path/to/repo.git
```

### 修改现有仓库的远程地址

```bash
# 查看当前远程地址
git remote -v

# 修改为 SSH 地址（GitHub 示例）
git remote set-url origin git@github.com:username/repository.git

# 验证修改
git remote -v
```

---

## 📝 常用命令

### 查看密钥信息

```powershell
# 查看公钥
Get-Content "$env:USERPROFILE\.ssh\id_ed25519.pub"

# 复制公钥到剪贴板
Get-Content "$env:USERPROFILE\.ssh\id_ed25519.pub" | Set-Clipboard

# 查看密钥指纹
ssh-keygen -lf "$env:USERPROFILE\.ssh\id_ed25519.pub"

# 查看私钥权限（应该只有您自己能读取）
Get-Acl "$env:USERPROFILE\.ssh\id_ed25519" | Format-List
```

### SSH 连接测试

```powershell
# 测试 GitHub
ssh -T git@github.com

# 测试 GitLab
ssh -T git@gitlab.com

# 测试自定义服务器
ssh username@server_ip

# 详细调试模式
ssh -vT git@github.com
```

### 启动 SSH Agent（可选）

```powershell
# 启动 SSH Agent
Start-Service ssh-agent

# 添加密钥到 Agent
ssh-add "$env:USERPROFILE\.ssh\id_ed25519"

# 查看已添加的密钥
ssh-add -l
```

---

## 🔒 安全建议

### 1. 保护私钥
```powershell
# 设置私钥文件权限（仅当前用户可读）
icacls "$env:USERPROFILE\.ssh\id_ed25519" /inheritance:r
icacls "$env:USERPROFILE\.ssh\id_ed25519" /grant:r "$env:USERNAME:(R)"
```

### 2. 定期备份
```powershell
# 备份密钥到安全位置（USB 或加密云盘）
Copy-Item "$env:USERPROFILE\.ssh\id_ed25519*" "D:\Backup\ssh_keys\" -Force
```

### 3. 使用密码保护（可选）

如果需要为现有密钥添加密码：
```powershell
ssh-keygen -p -f "$env:USERPROFILE\.ssh\id_ed25519"
```

### 4. 不要做的事情
- ❌ **不要**将私钥（`id_ed25519`）上传到 GitHub 或任何公开位置
- ❌ **不要**通过邮件或聊天工具发送私钥
- ❌ **不要**在多台不可信的电脑上使用同一个私钥
- ❌ **不要**将私钥提交到 Git 仓库

---

## 🎯 高级用法

### 为不同服务使用不同的密钥

#### 生成额外的密钥对：
```powershell
# 为 GitLab 生成专用密钥
ssh-keygen -t ed25519 -C "gitlab@thinkpad" -f "$env:USERPROFILE\.ssh\id_ed25519_gitlab"

# 为公司服务器生成专用密钥
ssh-keygen -t ed25519 -C "work@thinkpad" -f "$env:USERPROFILE\.ssh\id_ed25519_work"
```

#### 配置 SSH Config：

创建或编辑 `C:\Users\thinkpad\.ssh\config`：

```
# GitHub
Host github.com
    HostName github.com
    User git
    IdentityFile C:\Users\thinkpad\.ssh\id_ed25519
    PreferredAuthentications publickey

# GitLab
Host gitlab.com
    HostName gitlab.com
    User git
    IdentityFile C:\Users\thinkpad\.ssh\id_ed25519_gitlab
    PreferredAuthentications publickey

# 公司服务器
Host work-server
    HostName server.company.com
    User your_username
    IdentityFile C:\Users\thinkpad\.ssh\id_ed25519_work
    Port 22
```

---

## 🐛 故障排查

### 问题 1：Permission denied (publickey)

**原因：** 公钥未正确添加到服务器

**解决：**
1. 确认公钥已添加到 GitHub/GitLab
2. 检查公钥内容是否完整
3. 测试连接：`ssh -vT git@github.com`

### 问题 2：Could not open a connection to your authentication agent

**原因：** SSH Agent 未运行

**解决：**
```powershell
# 启动 SSH Agent
Start-Service ssh-agent

# 设置自动启动
Set-Service ssh-agent -StartupType Automatic

# 添加密钥
ssh-add "$env:USERPROFILE\.ssh\id_ed25519"
```

### 问题 3：Host key verification failed

**原因：** 服务器指纹未保存或已改变

**解决：**
```powershell
# 删除旧的指纹（如果是已知服务器）
ssh-keygen -R github.com

# 重新连接并接受新指纹
ssh -T git@github.com
```

### 问题 4：ssh-keygen 命令找不到

**解决：**
```powershell
# 临时添加 Git SSH 到 PATH
$env:Path = "D:\Git\usr\bin;$env:Path"

# 或永久添加（需重启终端）
[Environment]::SetEnvironmentVariable("Path", "D:\Git\usr\bin;" + $env:Path, "User")
```

---

## 📚 相关资源

### 官方文档：
- GitHub SSH 文档：https://docs.github.com/zh/authentication/connecting-to-github-with-ssh
- GitLab SSH 文档：https://docs.gitlab.com/ee/user/ssh.html
- OpenSSH 文档：https://www.openssh.com/manual.html

### 快速链接：
- GitHub SSH Keys 设置：https://github.com/settings/keys
- GitLab SSH Keys 设置：https://gitlab.com/-/profile/keys

---

## 💡 提示

### 快速复制公钥脚本

创建文件 `copy_ssh_key.ps1`：

```powershell
# 快速复制 SSH 公钥到剪贴板
Get-Content "$env:USERPROFILE\.ssh\id_ed25519.pub" | Set-Clipboard
Write-Host "✓ SSH 公钥已复制到剪贴板！" -ForegroundColor Green
Write-Host ""
Write-Host "现在可以粘贴到：" -ForegroundColor Cyan
Write-Host "  • GitHub: https://github.com/settings/keys" -ForegroundColor White
Write-Host "  • GitLab: https://gitlab.com/-/profile/keys" -ForegroundColor White
Write-Host ""
Write-Host "公钥内容：" -ForegroundColor Yellow
Get-Content "$env:USERPROFILE\.ssh\id_ed25519.pub"
```

使用：
```powershell
.\copy_ssh_key.ps1
```

---

## ✅ 检查清单

完成以下步骤，确保 SSH 密钥配置正确：

- [ ] SSH 密钥对已生成
- [ ] 公钥已添加到 GitHub/GitLab
- [ ] 测试 SSH 连接成功
- [ ] Git 配置了正确的 SSH 命令
- [ ] 私钥权限设置正确
- [ ] 密钥已备份到安全位置
- [ ] 已创建 SSH config 文件（如需多密钥）

---

## 📞 下一步

### 如果要使用 SSH 克隆 STM32 项目：

```bash
# 示例：克隆一个使用 SSH 的仓库
git clone git@github.com:username/stm32-project.git

# 或修改当前项目使用 SSH
cd D:\win_workspace\iot\stm32l475VET6
git remote set-url origin git@github.com:username/stm32l475VET6.git
```

### 测试配置：

```powershell
# 1. 测试 SSH 连接
ssh -T git@github.com

# 2. 测试 Git 操作
cd D:\win_workspace\iot\stm32l475VET6
git remote -v
git fetch
```

---

**SSH 密钥对已成功生成并配置完毕！现在您可以安全地使用 SSH 进行 Git 操作了。** 🔐✨

**重要提醒：**
- 🔒 **私钥文件请妥善保管，不要泄露！**
- ✅ **公钥可以安全地分享给需要的服务**
- 💾 **建议定期备份密钥文件**
