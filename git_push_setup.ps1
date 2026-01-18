#!/usr/bin/env pwsh
# Git 远程仓库设置和推送脚本

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Git 远程仓库设置向导" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# 检查是否是 Git 仓库
if (!(Test-Path ".git")) {
    Write-Host "[ERROR] 当前目录不是 Git 仓库" -ForegroundColor Red
    Write-Host "请先运行: git init" -ForegroundColor Yellow
    exit 1
}

Write-Host "请输入您的 GitHub 用户名:" -ForegroundColor Yellow
$username = Read-Host "Username"

if ([string]::IsNullOrWhiteSpace($username)) {
    Write-Host "[ERROR] 用户名不能为空" -ForegroundColor Red
    exit 1
}

Write-Host ""
Write-Host "请输入仓库名称 (默认: stm32l475VET6):" -ForegroundColor Yellow
$repoName = Read-Host "Repository name"

if ([string]::IsNullOrWhiteSpace($repoName)) {
    $repoName = "stm32l475VET6"
}

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "配置信息：" -ForegroundColor Cyan
Write-Host "  GitHub用户: $username" -ForegroundColor White
Write-Host "  仓库名称: $repoName" -ForegroundColor White
Write-Host "  SSH地址: git@github.com:$username/$repoName.git" -ForegroundColor White
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

Write-Host "请确认以上信息是否正确？ (y/n)" -ForegroundColor Yellow
$confirm = Read-Host "Confirm"

if ($confirm -ne "y" -and $confirm -ne "Y") {
    Write-Host "[CANCELLED] 操作已取消" -ForegroundColor Yellow
    exit 0
}

Write-Host ""
Write-Host "[步骤 1/4] 检查远程仓库配置..." -ForegroundColor Yellow

# 检查是否已有远程仓库
$existingRemote = git remote get-url origin 2>$null

if ($existingRemote) {
    Write-Host "  当前远程仓库: $existingRemote" -ForegroundColor Gray
    Write-Host "  移除旧的远程配置..." -ForegroundColor Gray
    git remote remove origin
}

Write-Host ""
Write-Host "[步骤 2/4] 添加远程仓库..." -ForegroundColor Yellow
$remoteUrl = "git@github.com:$username/$repoName.git"
git remote add origin $remoteUrl

if ($LASTEXITCODE -eq 0) {
    Write-Host "  [SUCCESS] 远程仓库已添加: $remoteUrl" -ForegroundColor Green
} else {
    Write-Host "  [ERROR] 添加远程仓库失败" -ForegroundColor Red
    exit 1
}

Write-Host ""
Write-Host "[步骤 3/4] 设置默认分支..." -ForegroundColor Yellow

# 检查当前分支
$currentBranch = git branch --show-current

if ($currentBranch -eq "master") {
    Write-Host "  重命名分支 master -> main..." -ForegroundColor Gray
    git branch -M main
    $currentBranch = "main"
} elseif ($currentBranch -ne "main") {
    Write-Host "  当前分支: $currentBranch" -ForegroundColor Gray
    Write-Host "  建议使用 main 作为主分支，是否重命名？ (y/n)" -ForegroundColor Yellow
    $renameBranch = Read-Host "Rename"
    if ($renameBranch -eq "y" -or $renameBranch -eq "Y") {
        git branch -M main
        $currentBranch = "main"
    }
}

Write-Host "  [SUCCESS] 当前分支: $currentBranch" -ForegroundColor Green

Write-Host ""
Write-Host "[步骤 4/4] 推送到远程仓库..." -ForegroundColor Yellow
Write-Host "  正在推送..." -ForegroundColor Gray

# 配置 Git SSH
$env:GIT_SSH_COMMAND = "D:/Git/usr/bin/ssh.exe"

# 推送到远程
git push -u origin $currentBranch 2>&1 | Out-String | ForEach-Object {
    Write-Host $_ -ForegroundColor Gray
}

if ($LASTEXITCODE -eq 0) {
    Write-Host ""
    Write-Host "========================================" -ForegroundColor Green
    Write-Host "  推送成功！" -ForegroundColor Green
    Write-Host "========================================" -ForegroundColor Green
    Write-Host ""
    Write-Host "您的项目已成功推送到 GitHub！" -ForegroundColor White
    Write-Host ""
    Write-Host "仓库地址：" -ForegroundColor Cyan
    Write-Host "  https://github.com/$username/$repoName" -ForegroundColor White
    Write-Host ""
    Write-Host "后续推送命令：" -ForegroundColor Cyan
    Write-Host "  git add ." -ForegroundColor White
    Write-Host "  git commit -m `"your commit message`"" -ForegroundColor White
    Write-Host "  git push" -ForegroundColor White
    Write-Host ""
} else {
    Write-Host ""
    Write-Host "========================================" -ForegroundColor Red
    Write-Host "  推送失败！" -ForegroundColor Red
    Write-Host "========================================" -ForegroundColor Red
    Write-Host ""
    Write-Host "可能的原因：" -ForegroundColor Yellow
    Write-Host "  1. GitHub 上还没有创建仓库" -ForegroundColor White
    Write-Host "  2. SSH 密钥未正确配置" -ForegroundColor White
    Write-Host "  3. 网络连接问题" -ForegroundColor White
    Write-Host ""
    Write-Host "解决步骤：" -ForegroundColor Yellow
    Write-Host "  1. 访问 https://github.com/new 创建新仓库" -ForegroundColor White
    Write-Host "  2. 仓库名称输入: $repoName" -ForegroundColor White
    Write-Host "  3. 不要初始化 README (Keep it empty)" -ForegroundColor White
    Write-Host "  4. 创建后重新运行此脚本" -ForegroundColor White
    Write-Host ""
    Write-Host "测试 SSH 连接：" -ForegroundColor Yellow
    Write-Host "  ssh -T git@github.com" -ForegroundColor White
    Write-Host ""
    exit 1
}
