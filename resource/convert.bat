@echo off
REM Excel 转 Markdown 批处理脚本
REM 用于快速转换 resource 目录下的 xlsx 文件

echo ========================================
echo   Excel 转 Markdown 工具
echo ========================================
echo.

REM 切换到脚本所在目录
cd /d "%~dp0"

REM 检查 Python 是否安装
python --version >nul 2>&1
if errorlevel 1 (
    echo [错误] 未检测到 Python，请先安装 Python 3.7+
    pause
    exit /b 1
)

REM 检查 openpyxl 是否安装
python -c "import openpyxl" >nul 2>&1
if errorlevel 1 (
    echo [提示] 正在安装依赖库 openpyxl...
    pip install openpyxl
    if errorlevel 1 (
        echo [错误] 安装失败，请手动运行: pip install openpyxl
        pause
        exit /b 1
    )
)

echo [开始] 执行转换...
echo.

REM 执行转换脚本
python xlsx_to_markdown.py

echo.
echo ========================================
echo   转换完成！
echo ========================================
echo.
echo 输出目录: .\markdown\
echo.

REM 询问是否打开输出目录
set /p OPEN_DIR="是否打开输出目录？(Y/N): "
if /i "%OPEN_DIR%"=="Y" (
    start "" "markdown"
)

pause
