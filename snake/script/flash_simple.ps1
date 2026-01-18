# STM32L475VET6 Flash Script
$ErrorActionPreference = "Stop"

# Configuration
$TOOLCHAIN_PATH = "D:\arm_tool\bin"
$TARGET_DRIVE = "E:"

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  STM32L475VET6 Flash Tool" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""

# Get paths
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$ProjectPath = Split-Path -Parent $ScriptDir
$BuildPath = Join-Path $ProjectPath "build\Debug"

Write-Host "Project: $ProjectPath"
Write-Host "Build: $BuildPath"
Write-Host ""

# Step 1: Build
Write-Host ">> Step 1: Building firmware..." -ForegroundColor Yellow
Set-Location $BuildPath
$result = cmake --build . -j8 2>&1
if ($LASTEXITCODE -ne 0) {
    Write-Host "[ERROR] Build failed" -ForegroundColor Red
    exit 1
}
Write-Host "[OK] Build completed" -ForegroundColor Green

# Step 2: Convert to BIN
Write-Host ">> Step 2: Converting to BIN..." -ForegroundColor Yellow
$objcopy = Join-Path $TOOLCHAIN_PATH "arm-none-eabi-objcopy.exe"
$elfFile = "snake.elf"
$binFile = "snake.bin"

& $objcopy -O binary $elfFile $binFile
if ($LASTEXITCODE -ne 0) {
    Write-Host "[ERROR] Conversion failed" -ForegroundColor Red
    exit 1
}

$size = [math]::Round((Get-Item $binFile).Length / 1KB, 2)
Write-Host "[OK] Firmware: $binFile ($size KB)" -ForegroundColor Green

# Step 3: Check drive
Write-Host ">> Step 3: Checking board..." -ForegroundColor Yellow
if (!(Test-Path "$TARGET_DRIVE\")) {
    Write-Host "[ERROR] Board not connected (Drive $TARGET_DRIVE not found)" -ForegroundColor Red
    Write-Host ""
    Write-Host "Detected drives:" -ForegroundColor Yellow
    Get-Volume | Where-Object { $_.DriveType -eq "Removable" } | Format-Table DriveLetter, FileSystemLabel, Size -AutoSize
    exit 1
}
Write-Host "[OK] Board connected: $TARGET_DRIVE" -ForegroundColor Green

# Step 4: Flash
Write-Host ">> Step 4: Flashing firmware..." -ForegroundColor Yellow
Copy-Item $binFile "$TARGET_DRIVE\" -Force
Write-Host "[OK] Firmware copied" -ForegroundColor Green

Write-Host ""
Write-Host "Waiting for flash..." -NoNewline
Start-Sleep -Seconds 3
Write-Host " Done" -ForegroundColor Green

Write-Host ""
Write-Host "========================================" -ForegroundColor Cyan
Write-Host "  Flash Complete!" -ForegroundColor Cyan
Write-Host "========================================" -ForegroundColor Cyan
Write-Host ""
Write-Host "[OK] Firmware flashed successfully" -ForegroundColor Green
Write-Host "     Open serial port (115200 8N1) to see output" -ForegroundColor Yellow
Write-Host ""
