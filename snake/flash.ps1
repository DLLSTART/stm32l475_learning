#!/usr/bin/env pwsh
# ========================================
#   STM32L475VET6 一键烧录脚本
#   项目：snake
#   芯片：STM32L475VET6
#   LED引脚：PE9
# ========================================

# 配置参数（根据实际情况修改）
$TOOLCHAIN_PATH = "D:\arm_tool\bin"
$TARGET_DRIVE = "E:"

# ========================================
# 辅助函数
# ========================================

function Write-Title {
    param([string]$title)
    Write-Host ""
    Write-Host "========================================" -ForegroundColor Cyan
    Write-Host "  $title" -ForegroundColor Cyan
    Write-Host "========================================" -ForegroundColor Cyan
    Write-Host ""
}

function Write-Step {
    param([string]$message)
    Write-Host "► $message" -ForegroundColor Yellow
}

function Write-Success {
    param([string]$message)
    Write-Host "✓ $message" -ForegroundColor Green
}

function Write-Error {
    param([string]$message)
    Write-Host "✗ $message" -ForegroundColor Red
}

function Write-Info {
    param([string]$message)
    Write-Host "  $message" -ForegroundColor White
}

# ========================================
# 主流程
# ========================================

try {
    # 获取脚本所在目录
    $ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
    $ProjectPath = $ScriptDir
    $BuildPath = "$ProjectPath\build\Debug"
    
    Write-Title "STM32L475VET6 一键烧录工具"
    
    Write-Info "项目路径: $ProjectPath"
    Write-Info "构建目录: $BuildPath"
    Write-Info "目标设备: $TARGET_DRIVE"
    Write-Host ""
    
    # ========================================
    # 步骤 1: 检查环境
    # ========================================
    Write-Step "步骤 1/5: 检查编译环境"
    
    # 检查工具链
    $gccPath = "$TOOLCHAIN_PATH\arm-none-eabi-gcc.exe"
    if (!(Test-Path $gccPath)) {
        Write-Error "找不到工具链: $gccPath"
        Write-Info "请检查 TOOLCHAIN_PATH 配置"
        exit 1
    }
    
    $objcopyPath = "$TOOLCHAIN_PATH\arm-none-eabi-objcopy.exe"
    if (!(Test-Path $objcopyPath)) {
        Write-Error "找不到 objcopy: $objcopyPath"
        exit 1
    }
    
    Write-Success "工具链检查完成"
    
    # ========================================
    # 步骤 2: 编译固件
    # ========================================
    Write-Step "步骤 2/5: 编译固件"
    
    if (!(Test-Path $BuildPath)) {
        Write-Error "构建目录不存在: $BuildPath"
        Write-Info "请先运行: cmake --preset Debug"
        exit 1
    }
    
    # 编译项目
    $buildOutput = cmake --build $BuildPath -j8 2>&1
    
    if ($LASTEXITCODE -ne 0) {
        Write-Error "编译失败"
        Write-Host $buildOutput -ForegroundColor Red
        exit 1
    }
    
    Write-Success "编译成功"
    
    # 显示内存使用情况
    $memoryLines = $buildOutput | Select-String -Pattern "RAM:|FLASH:" | ForEach-Object { $_.Line.Trim() }
    if ($memoryLines) {
        Write-Host ""
        Write-Info "内存使用情况:"
        foreach ($line in $memoryLines) {
            Write-Info "  $line"
        }
    }
    
    # ========================================
    # 步骤 3: 转换固件格式
    # ========================================
    Write-Step "步骤 3/5: 转换固件格式 (ELF → BIN)"
    
    $elfFile = "$BuildPath\snake.elf"
    $binFile = "$BuildPath\snake.bin"
    
    if (!(Test-Path $elfFile)) {
        Write-Error "找不到 ELF 文件: $elfFile"
        exit 1
    }
    
    # 转换为 BIN 格式
    & $objcopyPath -O binary $elfFile $binFile 2>&1 | Out-Null
    
    if ($LASTEXITCODE -ne 0 -or !(Test-Path $binFile)) {
        Write-Error "固件格式转换失败"
        exit 1
    }
    
    $binSize = (Get-Item $binFile).Length
    $binSizeKB = [math]::Round($binSize / 1KB, 2)
    Write-Success "固件转换成功 (大小: $binSizeKB KB)"
    
    # ========================================
    # 步骤 4: 检查开发板连接
    # ========================================
    Write-Step "步骤 4/5: 检查开发板连接"
    
    if (!(Test-Path "$TARGET_DRIVE\")) {
        Write-Error "开发板未连接 (找不到 $TARGET_DRIVE 盘)"
        Write-Host ""
        Write-Info "可能的原因:"
        Write-Info "  1. USB 线未连接到开发板"
        Write-Info "  2. 开发板未上电"
        Write-Info "  3. 盘符不是 $TARGET_DRIVE"
        Write-Host ""
        
        # 列出所有可移动磁盘
        $removable = Get-Volume | Where-Object { $_.DriveType -eq "Removable" }
        if ($removable) {
            Write-Info "检测到的可移动磁盘:"
            $removable | Format-Table DriveLetter, FileSystemLabel, @{Label="Size(KB)";Expression={[math]::Round($_.Size/1KB,0)}} -AutoSize | Out-String | ForEach-Object { Write-Info $_ }
            Write-Info "如果盘符不是 $TARGET_DRIVE，请修改脚本中的 TARGET_DRIVE 变量"
        } else {
            Write-Info "未检测到任何可移动磁盘"
        }
        
        exit 1
    }
    
    Write-Success "开发板已连接: $TARGET_DRIVE"
    
    # ========================================
    # 步骤 5: 烧录固件
    # ========================================
    Write-Step "步骤 5/5: 烧录固件到开发板"
    
    # 复制固件
    try {
        Copy-Item $binFile "$TARGET_DRIVE\" -Force -ErrorAction Stop
        Write-Success "固件已复制到开发板"
    }
    catch {
        Write-Error "固件复制失败: $_"
        exit 1
    }
    
    # 等待烧录完成
    Write-Host ""
    Write-Info "正在烧录固件..." -NoNewline
    for ($i = 0; $i -lt 5; $i++) {
        Start-Sleep -Milliseconds 600
        Write-Host "." -NoNewline -ForegroundColor Yellow
    }
    Write-Host " 完成" -ForegroundColor Green
    
    # ========================================
    # 烧录完成
    # ========================================
    Write-Host ""
    Write-Title "烧录完成！"
    
    Write-Success "固件已成功烧录到 STM32L475VET6"
    Write-Host ""
    
    Write-Info "固件信息:"
    Write-Info "  • 文件: snake.bin"
    Write-Info "  • 大小: $binSizeKB KB"
    Write-Info "  • LED引脚: PE9"
    Write-Info "  • 闪烁频率: 2Hz (每秒2次)"
    Write-Host ""
    
    Write-Info "预期现象:"
    Write-Host "  ✓ 开发板自动复位" -ForegroundColor Green
    Write-Host "  ✓ PE9引脚的LED开始以2Hz频率闪烁" -ForegroundColor Green
    Write-Host "  ✓ LED亮250ms，灭250ms，循环闪烁" -ForegroundColor Green
    Write-Host ""
    
    Write-Host "如果LED没有闪烁，请尝试:" -ForegroundColor Yellow
    Write-Info "  1. 按下开发板的复位按钮"
    Write-Info "  2. 检查LED是否在PE9引脚"
    Write-Info "  3. 重新运行此脚本"
    Write-Host ""
    
    Write-Success "全部完成！请查看开发板LED是否闪烁 💡"
    Write-Host ""
    
}
catch {
    Write-Host ""
    Write-Title "发生错误！"
    Write-Error $_.Exception.Message
    Write-Host ""
    Write-Info "详细错误信息:"
    Write-Host $_.ScriptStackTrace -ForegroundColor Gray
    Write-Host ""
    exit 1
}
