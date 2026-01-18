# Git 推送到 GitHub 指南

本项目已成功初始化为 Git 仓库，并创建了首次提交。现在需要将代码推送到 GitHub。

---

## 🚀 方法一：使用自动配置脚本（推荐）

### 步骤 1：运行配置脚本

```powershell
.\git_push_setup.ps1
```

### 步骤 2：按提示输入信息

```
请输入您的 GitHub 用户名:
Username: your_github_username

请输入仓库名称 (默认: stm32l475VET6):
Repository name: [按回车使用默认名称]
```

### 步骤 3：确认并推送

脚本会自动完成以下操作：
1. ✅ 配置远程仓库
2. ✅ 重命名分支为 main（如果需要）
3. ✅ 推送代码到 GitHub

---

## 📝 方法二：手动配置和推送

### 前提条件

1. **在 GitHub 上创建仓库**
   - 访问：https://github.com/new
   - 仓库名称：`stm32l475VET6` (或您喜欢的名称)
   - 可见性：Public 或 Private
   - ⚠️ **重要：不要**勾选 "Initialize this repository with a README"
   - 点击 "Create repository"

2. **确认 SSH 密钥已配置**
   ```powershell
   # 测试 SSH 连接
   ssh -T git@github.com
   ```
   
   应该看到：
   ```
   Hi username! You've successfully authenticated...
   ```

### 步骤 1：添加远程仓库

```bash
# 替换 YOUR_USERNAME 和 YOUR_REPO_NAME
git remote add origin git@github.com:YOUR_USERNAME/YOUR_REPO_NAME.git

# 示例：
# git remote add origin git@github.com:snake_hu/stm32l475VET6.git
```

### 步骤 2：重命名分支（可选）

GitHub 推荐使用 `main` 作为默认分支名：

```bash
git branch -M main
```

### 步骤 3：推送代码

```bash
# 首次推送（设置上游分支）
git push -u origin main

# 或者如果您保留 master 分支
# git push -u origin master
```

### 步骤 4：验证

访问您的 GitHub 仓库页面，应该能看到所有文件已成功上传。

---

## 🔧 常见问题

### 问题 1：Permission denied (publickey)

**原因：** SSH 密钥未正确配置

**解决方案：**
```powershell
# 1. 检查公钥是否已添加到 GitHub
# 访问 https://github.com/settings/keys

# 2. 测试 SSH 连接
ssh -T git@github.com

# 3. 如果失败，重新添加密钥
.\copy_ssh_key.ps1
# 然后将公钥添加到 GitHub
```

### 问题 2：Repository not found

**原因：** GitHub 上还没有创建仓库

**解决方案：**
1. 访问 https://github.com/new
2. 创建仓库（不要初始化 README）
3. 重新运行推送命令

### 问题 3：Updates were rejected

**原因：** 远程仓库有本地没有的提交

**解决方案：**
```bash
# 先拉取远程更改
git pull origin main --rebase

# 然后推送
git push origin main
```

### 问题 4：ssh: Could not resolve hostname

**原因：** 网络连接问题或 DNS 问题

**解决方案：**
```powershell
# 1. 检查网络连接
ping github.com

# 2. 刷新 DNS 缓存
ipconfig /flushdns

# 3. 使用 HTTPS 作为备选方案
git remote set-url origin https://github.com/USERNAME/REPO.git
```

---

## 📊 项目状态

### 当前 Git 配置

```powershell
# 查看当前配置
git config --list

# 查看远程仓库
git remote -v

# 查看提交历史
git log --oneline
```

### 提交统计

**首次提交包含：**
- 152 个文件
- 169,890 行代码
- 包括完整的 STM32 HAL 库、FreeRTOS、自定义任务和文档

---

## 🔄 后续工作流程

### 日常提交和推送

```bash
# 1. 修改代码后，查看状态
git status

# 2. 添加修改的文件
git add .
# 或添加特定文件
git add snake/Core/Src/led_task.c

# 3. 提交更改
git commit -m "feat: update LED blink frequency to 5Hz"

# 4. 推送到 GitHub
git push
```

### 提交信息规范（推荐）

使用语义化提交信息：

```
feat: 新功能
fix: 修复 bug
docs: 文档更新
style: 代码格式（不影响功能）
refactor: 重构代码
test: 添加测试
chore: 构建过程或辅助工具的变动
```

**示例：**
```bash
git commit -m "feat: add temperature sensor task"
git commit -m "fix: correct LED pin configuration"
git commit -m "docs: update README with build instructions"
```

---

## 🌿 分支管理

### 创建功能分支

```bash
# 创建新分支
git checkout -b feature/new-sensor

# 开发完成后合并到主分支
git checkout main
git merge feature/new-sensor

# 推送新分支到远程
git push origin feature/new-sensor
```

### 查看分支

```bash
# 查看本地分支
git branch

# 查看所有分支（包括远程）
git branch -a
```

---

## 📚 Git 命令速查

### 基本操作

```bash
# 查看状态
git status

# 查看提交历史
git log
git log --oneline --graph

# 查看差异
git diff
git diff HEAD~1

# 撤销修改
git checkout -- <file>
git restore <file>
```

### 远程操作

```bash
# 查看远程仓库
git remote -v

# 添加远程仓库
git remote add origin <url>

# 修改远程地址
git remote set-url origin <new-url>

# 拉取更新
git pull

# 推送更改
git push
```

### 标签管理

```bash
# 创建标签
git tag v1.0.0
git tag -a v1.0.0 -m "Version 1.0.0"

# 推送标签
git push origin v1.0.0
git push origin --tags

# 查看标签
git tag
```

---

## 🎯 最佳实践

### 1. 经常提交

小步快跑，频繁提交：
```bash
# 好的做法：每完成一个小功能就提交
git commit -m "feat: add LED initialization function"
git commit -m "feat: implement LED toggle logic"
git commit -m "test: verify LED frequency is 2Hz"
```

### 2. 写清晰的提交信息

```bash
# ❌ 不好的提交信息
git commit -m "update"
git commit -m "fix bug"

# ✅ 好的提交信息
git commit -m "fix: correct GPIO pin from PE5 to PE9"
git commit -m "feat: add FreeRTOS task for LED control"
```

### 3. 使用 .gitignore

项目已包含完善的 `.gitignore` 文件，自动忽略：
- 编译输出（`build/`, `*.o`, `*.elf`）
- IDE 配置（`.vscode/`）
- 临时文件（`*.tmp`, `*.swp`）

### 4. 定期推送

```bash
# 每天结束前推送
git push

# 或完成一个功能后推送
git push origin feature/new-sensor
```

---

## 🔐 安全提示

### 不要提交敏感信息

如果不小心提交了密钥或密码：

```bash
# 1. 从历史记录中删除文件
git filter-branch --force --index-filter \
  "git rm --cached --ignore-unmatch path/to/secret/file" \
  --prune-empty --tag-name-filter cat -- --all

# 2. 强制推送（⚠️ 谨慎使用）
git push origin --force --all
```

### 保护私钥

`.gitignore` 已配置忽略：
- `*.key`
- `*.pem`
- `secrets/`
- `.env`

---

## 📞 获取帮助

### GitHub 资源

- GitHub 文档：https://docs.github.com/zh
- Git 官方文档：https://git-scm.com/doc
- GitHub 学习实验室：https://lab.github.com/

### 项目相关

- SSH 配置：查看 `SSH_密钥使用指南.md`
- 构建指南：查看 `README.md`
- 烧录指南：查看 `固件烧录操作指南.md`

---

## ✅ 检查清单

推送前的检查：

- [ ] Git 仓库已初始化
- [ ] 首次提交已创建
- [ ] SSH 密钥已添加到 GitHub
- [ ] SSH 连接测试成功
- [ ] GitHub 上已创建仓库
- [ ] 远程仓库地址已配置
- [ ] 代码已成功推送

---

**现在就开始推送您的代码吧！** 🚀

运行：
```powershell
.\git_push_setup.ps1
```

或手动执行：
```bash
git remote add origin git@github.com:YOUR_USERNAME/stm32l475VET6.git
git branch -M main
git push -u origin main
```
