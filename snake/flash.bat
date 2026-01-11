@echo off
REM ========================================
REM   STM32L475VET6 一键烧录脚本 (批处理版本)
REM   项目：snake
REM   芯片：STM32L475VET6
REM   LED引脚：PE9
REM ========================================

setlocal enabledelayedexpansion

REM 配置参数
set "TOOLCHAIN_PATH=D:\arm_tool\bin"
set "TARGET_DRIVE=E:"

REM 获取脚本所在目录
set "PROJECT_PATH=%~dp0"
set "BUILD_PATH=%PROJECT_PATH%build\Debug"

echo.
echo ========================================
echo   STM32L475VET6 一键烧录工具
echo ========================================
echo.
echo 项目路径: %PROJECT_PATH%
echo 构建目录: %BUILD_PATH%
echo 目标设备: %TARGET_DRIVE%
echo.

REM ========================================
REM 步骤 1: 检查环境
REM ========================================
echo [步骤 1/5] 检查编译环境...

if not exist "%TOOLCHAIN_PATH%\arm-none-eabi-gcc.exe" (
    echo [错误] 找不到工具链: %TOOLCHAIN_PATH%\arm-none-eabi-gcc.exe
    echo 请检查 TOOLCHAIN_PATH 配置
    pause
    exit /b 1
)

if not exist "%TOOLCHAIN_PATH%\arm-none-eabi-objcopy.exe" (
    echo [错误] 找不到 objcopy: %TOOLCHAIN_PATH%\arm-none-eabi-objcopy.exe
    pause
    exit /b 1
)

echo [成功] 工具链检查完成
echo.

REM ========================================
REM 步骤 2: 编译固件
REM ========================================
echo [步骤 2/5] 编译固件...

if not exist "%BUILD_PATH%" (
    echo [错误] 构建目录不存在: %BUILD_PATH%
    echo 请先运行: cmake --preset Debug
    pause
    exit /b 1
)

cd /d "%PROJECT_PATH%"
cmake --build "%BUILD_PATH%" -j8
if errorlevel 1 (
    echo [错误] 编译失败
    pause
    exit /b 1
)

echo [成功] 编译成功
echo.

REM ========================================
REM 步骤 3: 转换固件格式
REM ========================================
echo [步骤 3/5] 转换固件格式 (ELF -^> BIN)...

set "ELF_FILE=%BUILD_PATH%\snake.elf"
set "BIN_FILE=%BUILD_PATH%\snake.bin"

if not exist "%ELF_FILE%" (
    echo [错误] 找不到 ELF 文件: %ELF_FILE%
    pause
    exit /b 1
)

"%TOOLCHAIN_PATH%\arm-none-eabi-objcopy.exe" -O binary "%ELF_FILE%" "%BIN_FILE%"
if errorlevel 1 (
    echo [错误] 固件格式转换失败
    pause
    exit /b 1
)

if not exist "%BIN_FILE%" (
    echo [错误] BIN 文件未生成
    pause
    exit /b 1
)

for %%A in ("%BIN_FILE%") do set BIN_SIZE=%%~zA
set /a BIN_SIZE_KB=!BIN_SIZE! / 1024
echo [成功] 固件转换成功 (大小: !BIN_SIZE_KB! KB)
echo.

REM ========================================
REM 步骤 4: 检查开发板连接
REM ========================================
echo [步骤 4/5] 检查开发板连接...

if not exist "%TARGET_DRIVE%\" (
    echo [错误] 开发板未连接 (找不到 %TARGET_DRIVE% 盘^)
    echo.
    echo 可能的原因:
    echo   1. USB 线未连接到开发板
    echo   2. 开发板未上电
    echo   3. 盘符不是 %TARGET_DRIVE%
    echo.
    echo 请检查连接后重试
    pause
    exit /b 1
)

echo [成功] 开发板已连接: %TARGET_DRIVE%
echo.

REM ========================================
REM 步骤 5: 烧录固件
REM ========================================
echo [步骤 5/5] 烧录固件到开发板...

copy /Y "%BIN_FILE%" "%TARGET_DRIVE%\" >nul
if errorlevel 1 (
    echo [错误] 固件复制失败
    pause
    exit /b 1
)

echo [成功] 固件已复制到开发板
echo.
echo 正在烧录固件...
timeout /t 3 /nobreak >nul
echo.

REM ========================================
REM 烧录完成
REM ========================================
echo ========================================
echo   烧录完成！
echo ========================================
echo.
echo [成功] 固件已成功烧录到 STM32L475VET6
echo.
echo 固件信息:
echo   * 文件: snake.bin
echo   * 大小: !BIN_SIZE_KB! KB
echo   * LED引脚: PE9
echo   * 闪烁频率: 2Hz (每秒2次)
echo.
echo 预期现象:
echo   - 开发板自动复位
echo   - PE9引脚的LED开始以2Hz频率闪烁
echo   - LED亮250ms，灭250ms，循环闪烁
echo.
echo 如果LED没有闪烁，请尝试:
echo   1. 按下开发板的复位按钮
echo   2. 检查LED是否在PE9引脚
echo   3. 重新运行此脚本
echo.
echo 全部完成！请查看开发板LED是否闪烁
echo.

pause
