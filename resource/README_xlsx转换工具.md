# Excel 转 Markdown 工具使用指南

## 📋 工具简介

这是一个将 Excel (xlsx) 文件转换为 Markdown 表格的 Python 工具。

### ✨ 主要特性

- 🔄 自动转换 xlsx 文件为 markdown 表格
- 📊 支持多工作表（每个 sheet 单独生成一个表格）
- 🎨 自动格式化列宽，生成美观的表格
- 🚫 自动排除 Excel 临时文件（~$ 开头）
- 📝 支持中英文混合内容
- ⚡ 批量处理多个文件

## 🔧 安装依赖

### 方法 1：使用 pip 直接安装

```bash
pip install openpyxl
```

### 方法 2：使用 requirements.txt 安装

```bash
cd resource
pip install -r requirements.txt
```

### 验证安装

```bash
python -c "import openpyxl; print('安装成功！版本:', openpyxl.__version__)"
```

## 📖 使用方法

### 基本用法

在 `resource` 目录下运行：

```bash
# 转换当前目录的所有 xlsx 文件
python xlsx_to_markdown.py

# 转换指定目录的 xlsx 文件
python xlsx_to_markdown.py ./input_folder

# 指定输入和输出目录
python xlsx_to_markdown.py ./input_folder ./output_folder
```

### 在项目中使用

```bash
# 从项目根目录运行
cd D:/win_workspace/iot/stm32l475VET6

# 转换 resource 目录的文件
python resource/xlsx_to_markdown.py resource resource/markdown
```

### 在其他 Python 脚本中使用

```python
from xlsx_to_markdown import ExcelToMarkdownConverter

# 创建转换器
converter = ExcelToMarkdownConverter(
    input_dir="./resource",
    output_dir="./resource/markdown"
)

# 转换所有文件
output_files = converter.convert_all()

# 或转换单个文件
from pathlib import Path
output_file = converter.convert_file(Path("./resource/example.xlsx"))
```

## 📂 输出说明

### 默认输出位置

- 如果不指定输出目录，默认输出到 `input_dir/markdown/` 目录
- 文件名与原 xlsx 文件相同，扩展名改为 `.md`

### 输出格式示例

```markdown
# 潘多拉STM32L4开发板IO引脚分配表

> 来源文件: `潘多拉STM32L4开发板IO引脚分配表.xlsx`
> 生成时间: 2026-01-11 12:00:00

---

## Sheet1

| 引脚编号 | 引脚名称 | 功能说明 | 备注 |
|----------|----------|----------|------|
| 1 | PA0 | ADC_IN0 | 模拟输入 |
| 2 | PA1 | ADC_IN1 | 模拟输入 |
...
```

## 🎯 功能特点

### 1. 智能表格格式化

- 自动计算每列的最佳宽度
- 中文字符计为 2 个宽度单位
- 英文字符计为 1 个宽度单位

### 2. 数据类型处理

- **数字**: 整数不显示小数点，浮点数保留原格式
- **日期时间**: 格式化为 `YYYY-MM-DD HH:MM:SS`
- **空单元格**: 显示为空字符串
- **文本**: 自动去除首尾空格

### 3. 多工作表支持

如果 xlsx 文件包含多个工作表：
- 每个工作表生成一个独立的表格
- 使用二级标题标注工作表名称
- 空工作表会显示提示信息

### 4. 错误处理

- 跳过损坏的 xlsx 文件
- 自动排除 Excel 临时文件（~$ 开头）
- 显示详细的错误信息

## 📊 示例

### 输入文件

```
resource/
├── 潘多拉STM32L4开发板IO引脚分配表.xlsx
└── ~$潘多拉STM32L4开发板IO引脚分配表.xlsx  (临时文件，会被跳过)
```

### 运行命令

```bash
cd resource
python xlsx_to_markdown.py
```

### 输出结果

```
找到 1 个 xlsx 文件

============================================================
正在处理: 潘多拉STM32L4开发板IO引脚分配表.xlsx
  - 处理工作表: Sheet1
✓ 已生成: 潘多拉STM32L4开发板IO引脚分配表.md

============================================================

转换完成！
  - 总计: 1 个文件
  - 成功: 1 个文件
  - 失败: 0 个文件
  - 输出目录: resource/markdown
```

### 生成的文件

```
resource/
├── xlsx_to_markdown.py
├── 潘多拉STM32L4开发板IO引脚分配表.xlsx
└── markdown/
    └── 潘多拉STM32L4开发板IO引脚分配表.md  ✓ 新生成
```

## 🛠️ 高级用法

### 自定义转换器

```python
from xlsx_to_markdown import ExcelToMarkdownConverter

class CustomConverter(ExcelToMarkdownConverter):
    def cell_value_to_string(self, cell_value):
        """自定义单元格格式化"""
        # 添加自定义逻辑
        return super().cell_value_to_string(cell_value)
    
    def create_markdown_table(self, data, sheet_name=None):
        """自定义表格生成"""
        # 添加自定义逻辑
        return super().create_markdown_table(data, sheet_name)

converter = CustomConverter("./input", "./output")
converter.convert_all()
```

### 批处理脚本

创建一个 `convert_all.bat` 文件（Windows）：

```batch
@echo off
cd /d D:\win_workspace\iot\stm32l475VET6\resource
python xlsx_to_markdown.py
pause
```

或 `convert_all.sh` 文件（Linux/Mac）：

```bash
#!/bin/bash
cd /path/to/resource
python3 xlsx_to_markdown.py
```

## ⚠️ 注意事项

### 1. 文件编码
- 输出文件使用 UTF-8 编码
- 支持中文、英文和其他 Unicode 字符

### 2. Excel 版本
- 支持 `.xlsx` 格式（Excel 2007+）
- 不支持旧版 `.xls` 格式（需要先转换）

### 3. 复杂格式
- 不保留单元格颜色和样式
- 不保留合并单元格信息
- 不保留图片和图表
- 只提取纯文本数据

### 4. 性能
- 大文件（>10MB）可能需要较长时间
- 建议一次处理不超过 100 个文件

## 🐛 常见问题

### Q1: 提示 "ModuleNotFoundError: No module named 'openpyxl'"

**解决方案**：
```bash
pip install openpyxl
```

### Q2: 中文字符显示为乱码

**解决方案**：
- 确保使用支持 UTF-8 的文本编辑器查看
- 推荐使用 VSCode、Cursor、Notepad++ 等

### Q3: 表格格式不整齐

**解决方案**：
- 使用支持 Markdown 表格的查看器（如 VSCode、Typora）
- GitHub/GitLab 会自动渲染表格

### Q4: 转换失败

**可能原因**：
1. xlsx 文件已损坏
2. 文件被其他程序占用
3. 权限不足

**解决方案**：
1. 尝试在 Excel 中重新保存文件
2. 关闭正在打开该文件的程序
3. 检查文件和目录的读写权限

### Q5: 想要排除某些工作表

**解决方案**：
修改 `create_markdown_table` 方法，添加工作表过滤逻辑：

```python
def convert_file(self, xlsx_path: Path) -> Optional[Path]:
    # ...
    for sheet_name in workbook.sheetnames:
        # 跳过特定工作表
        if sheet_name in ["临时", "备份", "Sheet2"]:
            continue
        # ... 处理其他工作表
```

## 📝 更新日志

### v1.0.0 (2026-01-11)
- ✅ 初始版本发布
- ✅ 支持基本的 xlsx 到 markdown 转换
- ✅ 支持多工作表
- ✅ 自动格式化表格
- ✅ 支持批量处理

## 📄 许可证

MIT License

## 👨‍💻 作者

STM32L475VET6 项目组

---

**项目路径**: `D:\win_workspace\iot\stm32l475VET6\resource`  
**文档生成时间**: 2026-01-11
