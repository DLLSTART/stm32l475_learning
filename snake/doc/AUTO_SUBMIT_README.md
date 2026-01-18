# Git自动提交工具使用说明

## 快速开始

在项目目录下直接运行：

```powershell
.\auto_submit.ps1
```

## 功能特性

✅ **一键提交推送**：自动完成 add → commit → branch → push 全流程  
✅ **智能分支管理**：自动创建带时间戳的功能分支  
✅ **错误自动回滚**：推送失败时自动恢复到原始状态  
✅ **彩色进度显示**：清晰展示每个步骤的执行状态  
✅ **灵活参数配置**：支持自定义commit消息和分支名称  

## 基本用法

### 1. 默认方式（推荐）
```powershell
# 自动生成commit消息和分支名称
.\auto_submit.ps1
```

### 2. 自定义commit消息
```powershell
.\auto_submit.ps1 -CommitMessage "添加新功能"
```

### 3. 自定义分支名称
```powershell
.\auto_submit.ps1 -BranchName "feature/my-feature"
```

### 4. 完整自定义
```powershell
.\auto_submit.ps1 -CommitMessage "修复bug" -BranchName "hotfix/fix-led"
```

## 执行流程

```
[1/7] 检查Git状态
[2/7] 添加所有改动
[3/7] 创建本地提交
[4/7] 创建新分支
[5/7] 推送到远程仓库
[6/7] 检查远程分支
[7/7] 完成
```

## 参数说明

| 参数 | 类型 | 默认值 | 说明 |
|------|------|--------|------|
| `-CommitMessage` | String | "Update code - 时间戳" | 自定义提交信息 |
| `-BranchName` | String | "feature/update-时间戳" | 自定义分支名称 |
| `-Force` | Switch | false | 强制推送（慎用） |

## 注意事项

⚠️ **执行前检查**
- 确保已配置Git SSH密钥或HTTPS凭证
- 确保代码已经过本地测试
- 确认当前改动是你想要提交的

⚠️ **执行后**
- 脚本执行完成后，你将处于新创建的分支上
- 如需切换回main分支：`git checkout main`
- 建议在GitHub上创建Pull Request进行代码审查

## 常见问题

### Q1: 如何切换回原分支？
```powershell
git checkout main
```

### Q2: 推送失败了怎么办？
脚本会自动回滚，不会影响本地代码。请检查：
- SSH密钥是否正确配置
- 网络连接是否正常
- 远程仓库权限是否足够

### Q3: 如何查看创建的分支？
```powershell
git branch -a
```

## 完整文档

详细文档请参考：`d:\win_workspace\AI_CMD\submit_for_me.mdc`

---

**作者**：AI Assistant  
**日期**：2026-01-17  
**版本**：v1.0
