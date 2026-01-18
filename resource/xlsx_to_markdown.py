#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Excel 转 Markdown 工具
将 xlsx 文件转换为 markdown 表格格式

功能：
1. 读取指定目录下的所有 xlsx 文件
2. 将每个 sheet 转换为 markdown 表格
3. 自动格式化列宽
4. 生成美观的 markdown 文档

使用方法：
    python xlsx_to_markdown.py [输入目录] [输出目录]
    
示例：
    python xlsx_to_markdown.py ./resource ./resource/markdown
"""

import os
import sys
from pathlib import Path
from typing import List, Optional
import openpyxl
from openpyxl.utils import get_column_letter
from datetime import datetime


class ExcelToMarkdownConverter:
    """Excel 转 Markdown 转换器"""
    
    def __init__(self, input_dir: str = None, output_dir: str = None):
        """
        初始化转换器
        
        Args:
            input_dir: 输入目录路径，默认为当前目录
            output_dir: 输出目录路径，默认为 input_dir/markdown
        """
        self.input_dir = Path(input_dir) if input_dir else Path.cwd()
        self.output_dir = Path(output_dir) if output_dir else self.input_dir / "markdown"
        
        # 确保输出目录存在
        self.output_dir.mkdir(parents=True, exist_ok=True)
        
    def find_xlsx_files(self) -> List[Path]:
        """
        查找输入目录下的所有 xlsx 文件（排除临时文件）
        
        Returns:
            xlsx 文件路径列表
        """
        xlsx_files = []
        for file in self.input_dir.glob("*.xlsx"):
            # 排除 Excel 临时文件（以 ~$ 开头）
            if not file.name.startswith("~$"):
                xlsx_files.append(file)
        return xlsx_files
    
    def cell_value_to_string(self, cell_value) -> str:
        """
        将单元格值转换为字符串
        
        Args:
            cell_value: 单元格值
            
        Returns:
            格式化后的字符串
        """
        if cell_value is None:
            return ""
        if isinstance(cell_value, (int, float)):
            # 如果是整数，不显示小数点
            if isinstance(cell_value, float) and cell_value.is_integer():
                return str(int(cell_value))
            return str(cell_value)
        if isinstance(cell_value, datetime):
            return cell_value.strftime("%Y-%m-%d %H:%M:%S")
        return str(cell_value).strip()
    
    def get_sheet_data(self, sheet) -> List[List[str]]:
        """
        获取工作表数据
        
        Args:
            sheet: openpyxl 工作表对象
            
        Returns:
            二维列表，表示表格数据
        """
        data = []
        for row in sheet.iter_rows(values_only=True):
            # 转换每个单元格的值为字符串
            row_data = [self.cell_value_to_string(cell) for cell in row]
            # 只保留非空行或包含数据的行
            if any(cell for cell in row_data):
                data.append(row_data)
        return data
    
    def calculate_column_widths(self, data: List[List[str]]) -> List[int]:
        """
        计算每列的最大宽度（字符数）
        
        Args:
            data: 表格数据
            
        Returns:
            每列的宽度列表
        """
        if not data:
            return []
        
        # 获取最大列数
        max_cols = max(len(row) for row in data)
        
        # 初始化列宽（最小宽度为 3）
        col_widths = [3] * max_cols
        
        # 计算每列的最大字符宽度
        for row in data:
            for i, cell in enumerate(row):
                # 中文字符算 2 个宽度，英文算 1 个
                width = sum(2 if ord(char) > 127 else 1 for char in cell)
                col_widths[i] = max(col_widths[i], width)
        
        return col_widths
    
    def create_markdown_table(self, data: List[List[str]], 
                             sheet_name: str = None) -> str:
        """
        创建 Markdown 表格
        
        Args:
            data: 表格数据
            sheet_name: 工作表名称
            
        Returns:
            Markdown 格式的表格字符串
        """
        if not data:
            return ""
        
        # 计算列宽
        col_widths = self.calculate_column_widths(data)
        max_cols = len(col_widths)
        
        # 确保所有行的列数一致
        normalized_data = []
        for row in data:
            normalized_row = list(row) + [""] * (max_cols - len(row))
            normalized_data.append(normalized_row)
        
        markdown_lines = []
        
        # 添加工作表名称作为标题
        if sheet_name:
            markdown_lines.append(f"## {sheet_name}\n")
        
        # 如果第一行看起来像表头（可以自定义判断逻辑）
        if normalized_data:
            # 表头
            header = normalized_data[0]
            header_line = "| " + " | ".join(header) + " |"
            markdown_lines.append(header_line)
            
            # 分隔符
            separator = "|" + "|".join(["-" * (w + 2) for w in col_widths]) + "|"
            markdown_lines.append(separator)
            
            # 数据行
            for row in normalized_data[1:]:
                row_line = "| " + " | ".join(row) + " |"
                markdown_lines.append(row_line)
        
        return "\n".join(markdown_lines) + "\n"
    
    def convert_file(self, xlsx_path: Path) -> Optional[Path]:
        """
        转换单个 xlsx 文件
        
        Args:
            xlsx_path: xlsx 文件路径
            
        Returns:
            生成的 markdown 文件路径，失败返回 None
        """
        try:
            print(f"正在处理: {xlsx_path.name}")
            
            # 加载工作簿
            workbook = openpyxl.load_workbook(xlsx_path, data_only=True)
            
            # 生成输出文件名
            output_filename = xlsx_path.stem + ".md"
            output_path = self.output_dir / output_filename
            
            # 创建 markdown 内容
            markdown_content = []
            
            # 添加文档标题
            markdown_content.append(f"# {xlsx_path.stem}\n")
            markdown_content.append(f"> 来源文件: `{xlsx_path.name}`\n")
            markdown_content.append(f"> 生成时间: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}\n")
            markdown_content.append("---\n")
            
            # 处理每个工作表
            for sheet_name in workbook.sheetnames:
                print(f"  - 处理工作表: {sheet_name}")
                sheet = workbook[sheet_name]
                
                # 获取工作表数据
                data = self.get_sheet_data(sheet)
                
                if data:
                    # 创建表格
                    table = self.create_markdown_table(
                        data, 
                        sheet_name if len(workbook.sheetnames) > 1 else None
                    )
                    markdown_content.append(table)
                    markdown_content.append("\n")
                else:
                    markdown_content.append(f"## {sheet_name}\n")
                    markdown_content.append("*（此工作表为空）*\n\n")
            
            # 写入文件
            with open(output_path, 'w', encoding='utf-8') as f:
                f.write("\n".join(markdown_content))
            
            print(f"[OK] 已生成: {output_path.name}\n")
            return output_path
            
        except Exception as e:
            print(f"[ERROR] 转换失败: {xlsx_path.name}")
            print(f"  错误信息: {str(e)}\n")
            return None
    
    def convert_all(self) -> List[Path]:
        """
        转换所有 xlsx 文件
        
        Returns:
            成功生成的 markdown 文件路径列表
        """
        xlsx_files = self.find_xlsx_files()
        
        if not xlsx_files:
            print(f"在目录 '{self.input_dir}' 中未找到 xlsx 文件")
            return []
        
        print(f"找到 {len(xlsx_files)} 个 xlsx 文件\n")
        print("=" * 60)
        
        output_files = []
        for xlsx_file in xlsx_files:
            output_file = self.convert_file(xlsx_file)
            if output_file:
                output_files.append(output_file)
        
        print("=" * 60)
        print(f"\n转换完成！")
        print(f"  - 总计: {len(xlsx_files)} 个文件")
        print(f"  - 成功: {len(output_files)} 个文件")
        print(f"  - 失败: {len(xlsx_files) - len(output_files)} 个文件")
        print(f"  - 输出目录: {self.output_dir}\n")
        
        return output_files


def main():
    """主函数"""
    # 解析命令行参数
    if len(sys.argv) >= 2:
        input_dir = sys.argv[1]
    else:
        input_dir = None  # 使用当前目录
    
    if len(sys.argv) >= 3:
        output_dir = sys.argv[2]
    else:
        output_dir = None  # 使用默认输出目录
    
    # 创建转换器并执行转换
    converter = ExcelToMarkdownConverter(input_dir, output_dir)
    converter.convert_all()


if __name__ == "__main__":
    main()
