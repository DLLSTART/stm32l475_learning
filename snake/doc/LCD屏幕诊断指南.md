# LCD 屏幕不亮诊断指南

## 📺 **问题现象**
LCD 屏幕没有亮起来，无显示

---

## 🔍 **诊断步骤**

### **步骤 1: 检查串口输出日志**

连接串口（UART1, 115200 baud），查看初始化日志：

#### **✅ 预期正常日志**：
```
========================================
[LCD] LCD Initialization Starting...
========================================
[LCD] GPIO Pin Configuration:
[LCD]   CS  (PD7): Chip Select
[LCD]   DC  (PB4): Data/Command
[LCD]   RST (PB6): Reset
[LCD]   PWR (PB7): Power Enable
[LCD]   SCK (PB3): SPI1 Clock
[LCD]   SDA (PB5): SPI1 MOSI

[LCD] Starting hardware reset sequence...
[LCD] Step 1: Turning on LCD power (PB7=HIGH)...
[LCD] LCD power ON, waiting 10ms
[LCD] Step 2: Asserting RESET (PB6=LOW)...
[LCD] RESET asserted, waiting 10ms
[LCD] Step 3: Releasing RESET (PB6=HIGH)...
[LCD] RESET released, waiting 120ms for LCD initialization
[LCD] Hardware reset sequence completed

[LCD] Sending initialization commands...
[LCD] CMD 0x11: Sleep Out
[LCD] Waiting 120ms after Sleep Out
[LCD] CMD 0x36: Memory Data Access Control (0x00)
[LCD] CMD 0x3A: Pixel Format = 16-bit/pixel (0x55)
[LCD] CMD 0x21: Display Inversion ON
[LCD] CMD 0x29: Display ON
[LCD] Waiting 10ms after Display ON
[LCD] Clearing screen to BLACK...
[LCD] ========================================
[LCD] LCD Initialization COMPLETED!
[LCD] ========================================
```

#### **❌ 可能的错误日志**：
```
[LCD] [ERROR] SPI Transmit failed for CMD 0x11 (Status: 1)
```
如果看到此错误，说明 SPI 通信失败。

---

### **步骤 2: 检查硬件连接**

#### **2.1 LCD 屏幕引脚连接**

| LCD 引脚 | STM32 引脚 | 功能 | 检查项 |
|----------|-----------|------|--------|
| **VCC** | **3.3V** | 电源 | ⚠️ **必须连接！** |
| **GND** | **GND** | 地线 | ⚠️ **必须连接！** |
| **SCK** | **PB3** | SPI 时钟 | 检查是否松动 |
| **SDA (MOSI)** | **PB5** | SPI 数据 | 检查是否松动 |
| **CS** | **PD7** | 片选 | 检查是否松动 |
| **DC (RS)** | **PB4** | 数据/命令 | 检查是否松动 |
| **RST** | **PB6** | 复位 | 检查是否松动 |
| **BL (背光)** | **PB7** | 背光控制 | 检查是否松动 |

#### **2.2 关键检查点**：

1. **电源连接** ⚠️ 最重要！
   - LCD 的 VCC 必须连接到 **3.3V**（不是 5V！）
   - LCD 的 GND 必须连接到 **GND**
   - 如果 LCD 有独立的背光电源引脚，也要连接

2. **背光控制 (PB7)**
   - 确认 PB7 连接到 LCD 的背光使能引脚
   - 某些 LCD 模块的背光引脚命名为：`BL`, `LED`, `LEDA`, `BLK`

3. **SPI 通信引脚**
   - PB3 (SCK) - 时钟线
   - PB5 (MOSI/SDA) - 数据线

---

### **步骤 3: 使用万用表测量电压**

#### **测量点**：

| 测量点 | 预期电压 | 说明 |
|--------|---------|------|
| **PB7 (背光)** | **3.3V** | LCD 初始化后应该为高电平 |
| **PB6 (复位)** | **3.3V** | 初始化完成后应该为高电平 |
| **PD7 (CS)** | **3.3V** | 空闲时为高电平 |
| **PB4 (DC)** | **跳变** | 发送数据时会在高低电平跳变 |
| **PB3 (SCK)** | **跳变** | SPI 时钟，数据传输时会快速跳变 |

#### **测量方法**：
1. 连接开发板电源
2. 烧录程序
3. 用万用表直流档测量 PB7 相对于 GND 的电压
4. 如果 PB7 = 0V，说明程序可能未运行或 GPIO 配置错误
5. 如果 PB7 = 3.3V，说明背光已使能，检查 LCD 屏幕本身

---

### **步骤 4: 检查 LCD 屏幕型号**

#### **常见 LCD 控制器**：

| 控制器 | 分辨率 | 初始化命令 | 兼容性 |
|--------|--------|------------|--------|
| **ST7789** | 240×320 | 0x11 (Sleep Out) | ✅ 当前驱动 |
| **ILI9341** | 240×320 | 0x11 (Sleep Out) | ✅ 兼容 |
| **ST7735** | 128×160 | 0x11 (Sleep Out) | ⚠️ 需修改分辨率 |
| **ILI9488** | 320×480 | 不同命令序列 | ❌ 需重写驱动 |

#### **识别方法**：
1. 查看 LCD 背面标签
2. 查看购买时的产品说明
3. 如果是正点原子（ALIENTEK）配套的 LCD，通常是 ST7789

---

### **步骤 5: 测试代码（简化版）**

如果仍然不亮，可以尝试这个最简测试：

```c
// 在 main.c 中，FreeRTOS 启动前添加
void LCD_Simple_Test(void)
{
    // 1. 打开背光
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);  // PB7 = HIGH
    HAL_Delay(100);
    
    // 2. 复位
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_RESET);  // RST = LOW
    HAL_Delay(10);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, GPIO_PIN_SET);    // RST = HIGH
    HAL_Delay(120);
    
    // 3. 发送 Sleep Out 命令
    uint8_t cmd = 0x11;
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, GPIO_PIN_RESET);  // CS = LOW
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);  // DC = LOW (命令)
    HAL_SPI_Transmit(&hspi1, &cmd, 1, 100);
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, GPIO_PIN_SET);    // CS = HIGH
    HAL_Delay(120);
    
    // 4. 发送 Display On 命令
    cmd = 0x29;
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, &cmd, 1, 100);
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_7, GPIO_PIN_SET);
    
    printf("LCD Simple Test Done - Screen should be WHITE/GRAY if working\r\n");
}

// 在 main() 中调用：
int main(void)
{
    HAL_Init();
    SystemClock_Config();
    MX_GPIO_Init();
    MX_USART1_UART_Init();
    MX_SPI1_Init();
    
    printf("Running LCD Simple Test...\r\n");
    LCD_Simple_Test();  // 添加这行
    
    // ... 其他初始化
}
```

---

## 🔧 **常见问题和解决方案**

### **问题 1: 屏幕完全黑屏**

**可能原因**：
- ❌ 背光未连接或未使能
- ❌ LCD 电源（VCC/GND）未连接
- ❌ PB7 (背光控制) 没有输出高电平

**解决方案**：
1. 检查 VCC 和 GND 是否连接
2. 万用表测量 PB7 电压（应该是 3.3V）
3. 检查 LCD 背光引脚是否连接到 PB7
4. 某些 LCD 需要外接电阻（1KΩ）在背光引脚

---

### **问题 2: 屏幕发白或发灰，但无内容显示**

**可能原因**：
- ✅ 背光工作正常
- ❌ SPI 通信失败
- ❌ LCD 控制器初始化失败

**解决方案**：
1. 检查串口日志是否有 SPI 错误
2. 检查 SPI 引脚连接：PB3 (SCK), PB5 (MOSI)
3. 检查 CS, DC, RST 引脚连接
4. 尝试降低 SPI 速度（修改 `spi.c` 中的 `BaudRatePrescaler`）

---

### **问题 3: 屏幕闪烁或显示异常**

**可能原因**：
- ⚠️ SPI 速度过快
- ⚠️ 供电不稳定
- ⚠️ 杜邦线过长或接触不良

**解决方案**：
1. 降低 SPI 速度（从 `PRESCALER_2` 改为 `PRESCALER_4` 或 `PRESCALER_8`）
2. 使用较短的杜邦线（< 10cm）
3. 检查电源是否稳定（用示波器或万用表）
4. 在 VCC 和 GND 之间加 100nF 去耦电容

---

### **问题 4: SPI 通信错误**

**错误日志**：
```
[LCD] [ERROR] SPI Transmit failed for CMD 0x11 (Status: 1)
```

**可能原因**：
- ❌ SPI 未正确初始化
- ❌ GPIO 引脚冲突
- ❌ SPI 时钟未使能

**解决方案**：
1. 检查 `stm32l4xx_hal_conf.h` 中 `HAL_SPI_MODULE_ENABLED` 已取消注释
2. 检查 `main.c` 中是否调用了 `MX_SPI1_Init()`
3. 检查 SPI 配置是否正确（主模式，8位数据，MSB 先行）

---

## 📊 **诊断决策树**

```
LCD 不亮
    ↓
1. 串口有 LCD 日志吗？
    ├─ 没有 → 检查程序是否正常运行
    │         检查 FreeRTOS 是否启动
    │         检查 IMU 任务是否创建成功
    │
    └─ 有 → 继续
              ↓
2. 日志中有 SPI 错误吗？
    ├─ 有 → 检查 SPI 引脚连接（PB3, PB5）
    │        检查 SPI 时钟是否使能
    │        降低 SPI 速度重试
    │
    └─ 没有 → 继续
                ↓
3. 用万用表测量 PB7 电压
    ├─ 0V → GPIO 配置错误或程序未运行
    │        重新检查 STM32CubeMX 配置
    │        确认 PB7 设置为 GPIO_Output
    │
    ├─ 3.3V → 背光控制正常，继续
    │           ↓
    │           检查 LCD 电源（VCC, GND）
    │           检查 LCD 背光引脚连接
    │           检查 LCD 型号是否匹配
    │
    └─ 跳变 → 接触不良或供电问题
              重新焊接或更换杜邦线
```

---

## 🎯 **快速检查清单**

在查看串口日志之前，先检查这些基本项：

- [ ] LCD VCC 连接到 3.3V
- [ ] LCD GND 连接到 GND
- [ ] PB7 连接到 LCD 背光引脚
- [ ] PB3 连接到 LCD SCK/CLK
- [ ] PB5 连接到 LCD SDA/MOSI
- [ ] PD7 连接到 LCD CS
- [ ] PB4 连接到 LCD DC/RS
- [ ] PB6 连接到 LCD RST
- [ ] 所有连接牢固，无松动
- [ ] 开发板已上电
- [ ] 程序已烧录
- [ ] 串口能正常输出其他日志（如 IMU 数据）

---

## 📞 **调试建议**

1. **先确认串口输出**：
   - 如果能看到 IMU 数据，说明程序在运行
   - 如果看不到任何日志，检查串口连接和波特率（115200）

2. **逐步测试**：
   - 第一步：只测试背光（PB7 输出高电平）
   - 第二步：测试 SPI 通信（发送简单命令）
   - 第三步：测试完整初始化

3. **使用示波器（如有）**：
   - 观察 PB3 (SCK) 是否有时钟信号
   - 观察 PB5 (MOSI) 是否有数据信号
   - 观察 PB7 是否为稳定的 3.3V

4. **对比工作案例**：
   - 如果有正点原子的例程，对比初始化序列
   - 检查延时是否足够（某些 LCD 需要更长的等待时间）

---

## ✅ **下一步**

**请查看串口输出**，将日志发给我，我会帮您分析具体问题！

预期看到的日志格式：
```
[LCD] LCD Initialization Starting...
[LCD] GPIO Pin Configuration:
...
[LCD] LCD Initialization COMPLETED!
```

如果日志与预期不符，或者有错误信息，请告诉我！
