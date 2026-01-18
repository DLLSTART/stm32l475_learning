#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""
Excel 转 Markdown 工具 - GUI 版本
提供图形化界面选择文件和目录
"""

import tkinter as tk
from tkinter import filedialog, messagebox, scrolledtext
from pathlib import Path
import sys
import os

# 导入转换器
from xlsx_to_markdown import ExcelToMarkdownConverter


class ConverterGUI:
    """Excel 转 Markdown GUI 应用"""
    
    def __init__(self, root):
        self.root = root
        self.root.title("Excel 转 Markdown 工具")
        self.root.geometry("700x500")
        
        # 输入目录
        tk.Label(root, text="输入目录:").grid(row=0, column=0, sticky="w", padx=10, pady=5)
        self.input_dir = tk.StringVar(value=str(Path.cwd()))
        tk.Entry(root, textvariable=self.input_dir, width=50).grid(row=0, column=1, padx=5, pady=5)
        tk.Button(root, text="浏览...", command=self.browse_input).grid(row=0, column=2, padx=5, pady=5)
        
        # 输出目录
        tk.Label(root, text="输出目录:").grid(row=1, column=0, sticky="w", padx=10, pady=5)
        self.output_dir = tk.StringVar(value=str(Path.cwd() / "markdown"))
        tk.Entry(root, textvariable=self.output_dir, width=50).grid(row=1, column=1, padx=5, pady=5)
        tk.Button(root, text="浏览...", command=self.browse_output).grid(row=1, column=2, padx=5, pady=5)
        
        # 转换按钮
        tk.Button(root, text="开始转换", command=self.convert, 
                 bg="#4CAF50", fg="white", font=("Arial", 12, "bold"),
                 width=20, height=2).grid(row=2, column=0, columnspan=3, pady=15)
        
        # 日志输出区域
        tk.Label(root, text="转换日志:").grid(row=3, column=0, sticky="w", padx=10, pady=5)
        self.log_text = scrolledtext.ScrolledText(root, width=80, height=15, state="disabled")
        self.log_text.grid(row=4, column=0, columnspan=3, padx=10, pady=5)
        
        # 配置日志颜色标签
        self.log_text.tag_config("success", foreground="green")
        self.log_text.tag_config("error", foreground="red")
        self.log_text.tag_config("info", foreground="blue")
    
    def browse_input(self):
        """浏览输入目录"""
        directory = filedialog.askdirectory(initialdir=self.input_dir.get())
        if directory:
            self.input_dir.set(directory)
    
    def browse_output(self):
        """浏览输出目录"""
        directory = filedialog.askdirectory(initialdir=self.output_dir.get())
        if directory:
            self.output_dir.set(directory)
    
    def log(self, message, tag=None):
        """输出日志"""
        self.log_text.config(state="normal")
        self.log_text.insert(tk.END, message + "\n", tag)
        self.log_text.see(tk.END)
        self.log_text.config(state="disabled")
        self.root.update()
    
    def convert(self):
        """执行转换"""
        input_path = Path(self.input_dir.get())
        output_path = Path(self.output_dir.get())
        
        # 验证输入
        if not input_path.exists():
            messagebox.showerror("错误", f"输入目录不存在: {input_path}")
            return
        
        # 清空日志
        self.log_text.config(state="normal")
        self.log_text.delete(1.0, tk.END)
        self.log_text.config(state="disabled")
        
        self.log("=" * 60, "info")
        self.log(f"输入目录: {input_path}", "info")
        self.log(f"输出目录: {output_path}", "info")
        self.log("=" * 60, "info")
        self.log("")
        
        try:
            # 创建转换器
            converter = ExcelToMarkdownConverter(str(input_path), str(output_path))
            
            # 查找 xlsx 文件
            xlsx_files = converter.find_xlsx_files()
            
            if not xlsx_files:
                self.log(f"在目录 '{input_path}' 中未找到 xlsx 文件", "error")
                messagebox.showwarning("提示", "未找到 xlsx 文件")
                return
            
            self.log(f"找到 {len(xlsx_files)} 个 xlsx 文件\n", "info")
            
            # 转换每个文件
            success_count = 0
            for xlsx_file in xlsx_files:
                self.log(f"正在处理: {xlsx_file.name}")
                output_file = converter.convert_file(xlsx_file)
                
                if output_file:
                    self.log(f"  -> 成功: {output_file.name}", "success")
                    success_count += 1
                else:
                    self.log(f"  -> 失败", "error")
                self.log("")
            
            # 显示总结
            self.log("=" * 60, "info")
            self.log(f"转换完成！", "success")
            self.log(f"  - 总计: {len(xlsx_files)} 个文件", "info")
            self.log(f"  - 成功: {success_count} 个文件", "success")
            self.log(f"  - 失败: {len(xlsx_files) - success_count} 个文件", 
                    "error" if len(xlsx_files) - success_count > 0 else "info")
            self.log(f"  - 输出目录: {output_path}", "info")
            self.log("=" * 60, "info")
            
            # 显示成功消息
            messagebox.showinfo("完成", 
                              f"转换完成！\n\n"
                              f"成功: {success_count} 个\n"
                              f"失败: {len(xlsx_files) - success_count} 个\n\n"
                              f"输出目录: {output_path}")
            
            # 询问是否打开输出目录
            if messagebox.askyesno("打开目录", "是否打开输出目录？"):
                os.startfile(str(output_path))
        
        except Exception as e:
            self.log(f"发生错误: {str(e)}", "error")
            messagebox.showerror("错误", f"转换失败:\n{str(e)}")


def main():
    """主函数"""
    root = tk.Tk()
    app = ConverterGUI(root)
    root.mainloop()


if __name__ == "__main__":
    main()
