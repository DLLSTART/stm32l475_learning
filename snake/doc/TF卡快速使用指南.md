# STM32L475 TF卡功能快速使用指南

## 一、引脚配置总结

### TF卡接口（SPI1）
```
PA5  → SPI1_SCK   (时钟)
PA6  → SPI1_MISO  (数据输入)
PA7  → SPI1_MOSI  (数据输出)
PC3  → SD_CS      (片选)
```

### LCD接口（SPI3）
```
PB3  → SPI3_SCK   (时钟)
PB5  → SPI3_MOSI  (数据输出)
PC11 → SPI3_MISO  (数据输入，LCD不使用)
PD7  → LCD_CS     (片选)
PB4  → LCD_DC     (数据/命令选择)
PB6  → LCD_RST    (复位)
PB7  → LCD_PWR    (电源控制)
```

### 串口（UART1）
```
PA9  → UART1_TX   (发送，连接ST-LINK)
PA10 → UART1_RX   (接收，连接ST-LINK)
波特率: 115200, 8N1
```

---

## 二、编译与烧录

### 编译项目
```bash
cd D:\win_workspace\iot\stm32l475VET6\snake\build\Debug
cmake --build .
```

### 烧录到开发板
```powershell
cd D:\win_workspace\iot\stm32l475VET6\snake
.\flash.ps1
```

---

## 三、串口命令使用

### 1. 打开串口工具
- 端口：ST-Link Virtual COM Port（自动检测）
- 波特率：115200
- 数据位：8，停止位：1，校验：无

### 2. 基础命令

#### 显示帮助
```bash
> help
```

#### 初始化SD卡
```bash
> sd init
```

#### 查看卡信息
```bash
> sd info
```

#### 读取扇区
```bash
> sd read 0          # 读取扇区0（十进制）
> sd read 0x100      # 读取扇区256（十六进制）
```

#### 写入测试数据
```bash
> sd write 1000      # 写入测试数据到扇区1000
```

#### 扫描扇区
```bash
> sd scan 0 10       # 从扇区0开始扫描10个扇区
```

---

## 四、配置说明

### 在STM32CubeMX中的配置

如果需要重新生成代码，确保以下配置：

#### SPI1配置（TF卡）
- Mode: Full-Duplex Master
- Data Size: 8 Bits
- Clock Polarity: High
- Clock Phase: 2 Edge
- Baud Rate Prescaler: 256（初始化）→ 2（工作）
- NSS: Software

#### SPI3配置（LCD）
- Mode: Full-Duplex Master
- Data Size: 8 Bits
- Clock Polarity: High
- Clock Phase: 2 Edge
- Baud Rate Prescaler: 2
- NSS: Software

#### UART1配置
- Mode: Asynchronous
- Baud Rate: 115200
- Word Length: 8 Bits
- Parity: None
- Stop Bits: 1
- Global Interrupt: **Enable**（重要！）

---

## 五、故障排查

### SD卡初始化失败
1. 检查TF卡是否正确插入
2. 尝试重新格式化为FAT32
3. 确认PC3片选引脚连接
4. 查看串口输出的错误码

### LCD显示异常
1. 确认SPI3已启用
2. 检查LCD电源控制引脚（PB7）
3. 验证显示屏排线连接

### 串口无响应
1. 确认波特率设置为115200
2. 检查ST-LINK驱动是否安装
3. 尝试重新连接USB线
4. 查看设备管理器中的COM口

---

## 六、代码示例

### 在任务中访问SD卡

```c
#include "sd_card.h"

void My_SD_Task(void)
{
    uint8_t buffer[512];
    
    // 初始化SD卡
    if (SD_Init() == 0) {
        printf("SD card ready!\r\n");
        
        // 读取扇区0
        if (SD_ReadDisk(buffer, 0, 1) == 0) {
            // 处理数据
            printf("Read OK!\r\n");
        }
        
        // 写入扇区100
        for (int i = 0; i < 512; i++) {
            buffer[i] = i % 256;
        }
        if (SD_WriteDisk(buffer, 100, 1) == 0) {
            printf("Write OK!\r\n");
        }
    }
}
```

### 添加自定义串口命令

在 `sd_file_cmd.c` 中添加：

```c
else if (strcmp(token, "mycommand") == 0) {
    printf("[SD_CMD] My custom command executed!\r\n");
}
```

---

## 七、后续扩展

### 添加FatFS支持
1. 下载FatFS源码
2. 添加到项目中
3. 实现diskio.c接口函数
4. 挂载文件系统

### 使用DMA加速传输
在STM32CubeMX中启用SPI1 DMA：
- SPI1_TX: DMA1 Channel 3
- SPI1_RX: DMA1 Channel 2

---

## 八、常见问题

**Q: 为什么不使用FatFS？**  
A: 当前实现是扇区级操作，已满足基本需求。FatFS可根据需要后续添加。

**Q: 支持哪些TF卡？**  
A: 支持SD V1.x、V2.0、V2.0 HC和MMC卡。建议使用≤32GB的卡。

**Q: 可以同时使用LCD和TF卡吗？**  
A: 可以！LCD使用SPI3，TF卡使用SPI1，完全独立。

**Q: 如何提高读写速度？**  
A: 1) 使用DMA传输；2) 使用更高的SPI时钟；3) 批量读写多个扇区。

---

**版本**: 1.0  
**更新日期**: 2026-01-18  
**作者**: AI Assistant

如需详细技术说明，请参考 `TF卡功能开发完成报告.md`
