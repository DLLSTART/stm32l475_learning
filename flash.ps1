# STM32L475VET6 固件编译和烧录脚本
# 作者：自动生成
# 日期：2026-01-11

# 设置工作目录
$ProjectPath = "D:\win_workspace\iot\stm32l475VET6\snake"
$BuildPath = "$ProjectPath\build\Debug"
$ToolchainPath = "D:\arm_tool\bin"
$TargetDrive = "E:"

# 颜色输出函数
function Write-Step {
    param([string]$message, [string]$color = "Cyan")
    Write-Host "`n【$message】" -ForegroundColor $color
}

function Write-Success {
    param([string]$message)
    Write-Host "✓ $message" -ForegroundColor Green
}

function Write-Error {
    param([string]$message)
    Write-Host "✗ $message" -ForegroundColor Red
}

# 主流程
try {
    Write-Host "`n========================================" -ForegroundColor Yellow
    Write-Host "  STM32L475VET6 固件烧录工具" -ForegroundColor Yellow
    Write-Host "========================================`n" -ForegroundColor Yellow

    # 步骤 1：检查项目目录
    Write-Step "检查项目目录"
    if (!(Test-Path $ProjectPath)) {
        Write-Error "项目目录不存在：$ProjectPath"
        exit 1
    }
    Set-Location $ProjectPath
    Write-Success "项目目录：$ProjectPath"

    # 步骤 2：编译项目
    Write-Step "编译固件" "Yellow"
    $result = cmake --build $BuildPath -j8 2>&1
    if ($LASTEXITCODE -ne 0) {
        Write-Error "编译失败"
        Write-Host $result
        exit 1
    }
    Write-Success "编译成功"
    
    # 显示内存使用情况
    $memoryInfo = $result | Select-String -Pattern "RAM:|FLASH:"
    if ($memoryInfo) {
        Write-Host "`n内存使用情况：" -ForegroundColor Cyan
        $memoryInfo | ForEach-Object { Write-Host "  $_" -ForegroundColor White }
    }

    # 步骤 3：转换固件格式
    Write-Step "转换固件格式（ELF -> BIN）"
    $elfFile = "$BuildPath\snake.elf"
    $binFile = "$BuildPath\snake.bin"
    
    if (!(Test-Path $elfFile)) {
        Write-Error "找不到 ELF 文件：$elfFile"
        exit 1
    }
    
    & "$ToolchainPath\arm-none-eabi-objcopy.exe" -O binary $elfFile $binFile
    if ($LASTEXITCODE -ne 0) {
        Write-Error "固件转换失败"
        exit 1
    }
    
    $binSize = (Get-Item $binFile).Length
    Write-Success "固件转换成功，大小：$([math]::Round($binSize/1KB, 2)) KB"

    # 步骤 4：检查开发板连接
    Write-Step "检查开发板连接"
    if (!(Test-Path "$TargetDrive\")) {
        Write-Error "开发板未连接（找不到 $TargetDrive 盘）"
        Write-Host "请检查：" -ForegroundColor Yellow
        Write-Host "  1. USB 线是否连接到开发板" -ForegroundColor Yellow
        Write-Host "  2. 开发板是否上电" -ForegroundColor Yellow
        Write-Host "  3. 盘符是否为 $TargetDrive" -ForegroundColor Yellow
        
        # 列出所有可移动磁盘
        $removable = Get-Volume | Where-Object { $_.DriveType -eq "Removable" }
        if ($removable) {
            Write-Host "`n检测到的可移动磁盘：" -ForegroundColor Cyan
            $removable | Format-Table DriveLetter, FileSystemLabel, Size -AutoSize
        }
        exit 1
    }
    Write-Success "开发板已连接：$TargetDrive"

    # 步骤 5：烧录固件
    Write-Step "烧录固件到开发板" "Yellow"
    Copy-Item $binFile "$TargetDrive\" -Force
    if ($LASTEXITCODE -eq 0 -or $?) {
        Write-Success "固件已复制到开发板"
    } else {
        Write-Error "固件复制失败"
        exit 1
    }

    # 等待烧录完成
    Write-Host "`n正在烧录..." -ForegroundColor Yellow -NoNewline
    for ($i = 0; $i -lt 3; $i++) {
        Start-Sleep -Seconds 1
        Write-Host "." -ForegroundColor Yellow -NoNewline
    }
    Write-Host ""

    # 成功提示
    Write-Host "`n========================================" -ForegroundColor Green
    Write-Host "  烧录完成！" -ForegroundColor Green
    Write-Host "========================================" -ForegroundColor Green
    
    Write-Host "`n预期现象：" -ForegroundColor Cyan
    Write-Host "  • 开发板自动复位并运行新固件" -ForegroundColor White
    Write-Host "  • PE9 引脚的蓝色 LED 以 2Hz 频率闪烁" -ForegroundColor White
    Write-Host "  • 每秒闪烁 2 次（亮 250ms，灭 250ms）" -ForegroundColor White
    
    Write-Host "`n如果 LED 没有闪烁，请尝试：" -ForegroundColor Yellow
    Write-Host "  1. 按下开发板的复位按钮" -ForegroundColor White
    Write-Host "  2. 检查 LED 是否确实在 PE9 引脚" -ForegroundColor White
    Write-Host "  3. 重新运行此脚本" -ForegroundColor White
    Write-Host ""

} catch {
    Write-Host "`n========================================" -ForegroundColor Red
    Write-Host "  发生错误！" -ForegroundColor Red
    Write-Host "========================================" -ForegroundColor Red
    Write-Host $_.Exception.Message -ForegroundColor Red
    exit 1
}
