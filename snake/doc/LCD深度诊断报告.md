# LCD深度诊断版本 - 完整排查指南

## 📋 版本信息

**构建时间**: 2026-01-18  
**内存配置**: 堆 40KB | RAM使用 45.8KB/96KB (46.6%)  
**FLASH使用**: 56.7KB/512KB (10.8%)

---

## ✅ 已实现的增强诊断功能

### 1. **SPI外设状态检测**
```c
[LCD] SPI1 State: X (0=Reset, 1=Ready, 2=Busy)
[LCD] SPI1 Instance: 0xXXXXXXXX
[LCD] SPI1 CR1: 0xXXXX (bit 6=SPE must be 1)
[LCD] SPI1 Enabled: YES/NO
```

**预期值**:
- `SPI1 State: 1` (HAL_SPI_STATE_READY)
- `SPI1 Enabled: YES`
- CR1寄存器的bit 6 (SPE) = 1

**如果失败**:
- State = 0 → SPI未初始化
- Enabled = NO → SPI外设未使能
- Instance = NULL → SPI句柄未配置

---

### 2. **GPIO引脚状态验证**
```c
[LCD] Initial states: PWR=X, RST=X, CS=X, DC=X
[LCD] LCD_PWR state: 0 -> 1 [OK/FAIL]
[LCD] LCD_RST state: LOW=0 [OK/FAIL]
[LCD] LCD_RST state: HIGH=1 [OK/FAIL]
```

**预期值**:
- PWR: 0 → 1 (上电成功)
- RST: 先 LOW=0，后 HIGH=1
- CS/DC: 初始状态应为高电平

**如果失败**:
- PWR无法切换 → GPIO配置错误
- RST无法切换 → GPIO配置错误或引脚冲突

---

### 3. **SPI通信错误检测**
```c
[LCD] [ERROR] CMD 0xXX FAILED! SPI Status: X, CS_before=X, DC_before=X
[LCD] [ERROR] SPI State: X, Error Code: 0xXXXXXXXX
```

**错误代码含义**:
- Status = 1: HAL_BUSY (SPI忙)
- Status = 2: HAL_ERROR (传输失败)
- Status = 3: HAL_TIMEOUT (超时)
- Error Code详见STM32 HAL库文档

---

### 4. **IMU日志优化**
- ❌ **取消**: 每10次采样的定期输出
- ✅ **保留**: 仅在灯语状态变化时输出
- ✅ **增强**: 添加角度变化量和阈值信息
- ✅ **稳定性**: 增加2度滞后带，防止抖动

---

## 🔍 串口输出分析步骤

### 步骤1: 检查FreeRTOS任务创建
```
期望输出:
[FreeRTOS] ledTask created successfully (handle: 0xXXXXXXXX)
[FreeRTOS] imuTask created successfully (handle: 0xXXXXXXXX)
```

**如果失败**:
- 堆内存不足 → 增加 `configTOTAL_HEAP_SIZE`
- 栈过大 → 减小任务栈大小

---

### 步骤2: 检查SPI外设状态
```
期望输出:
[LCD] SPI1 State: 1
[LCD] SPI1 Enabled: YES
```

**如果失败**:
```c
// 在 main.c 中确认 MX_SPI1_Init() 已调用
MX_GPIO_Init();
MX_USART1_UART_Init();
MX_I2C3_Init();
MX_SPI1_Init();  // ← 确认此行存在且执行
```

---

### 步骤3: 检查GPIO复位序列
```
期望输出:
[LCD] LCD_PWR state: 0 -> 1 [OK]
[LCD] LCD_RST state: LOW=0 [OK]
[LCD] LCD_RST state: HIGH=1 [OK]
```

**如果失败**:
1. 检查GPIO时钟使能
2. 检查引脚配置 (Output Push-Pull)
3. 用万用表测量PB7/PB6电压

---

### 步骤4: 检查LCD初始化命令
```
期望输出:
[LCD] CMD 0x11: Sleep Out
[LCD] CMD 0x51: Display Brightness (0xFF = MAX)
[LCD] CMD 0x53: Backlight Control (0x2C = ON + Full)
[LCD] CMD 0x29: Display ON
[LCD] Testing display with color bars...
```

**如果有ERROR**:
```
[LCD] [ERROR] CMD 0xXX FAILED! SPI Status: X
```
→ SPI通信失败，检查:
- MOSI (PB5) 连接
- SCK (PB3) 连接
- 时钟配置

---

### 步骤5: 检查IMU任务输出
```
期望输出 (仅在倾斜状态变化时):
[IMU #XXX] *** TILT CHANGED: LEVEL -> LEFT TILT ***
[IMU] Roll: -XX.XX deg (Threshold: -15 deg) | Green LED ON
```

**如果没有输出**:
- IMU正常运行，开发板保持水平
- 倾斜开发板应看到状态变化日志

---

## 🛠️ 硬件排查清单

### 1. **电源检查**
- [ ] PB7 (LCD_PWR) 输出3.3V
- [ ] LCD模块VCC引脚有3.3V
- [ ] LCD背光电源独立供电 (如有)

### 2. **复位信号检查**
- [ ] PB6 (LCD_RST) 可以输出0V和3.3V
- [ ] LCD模块RST引脚接收到信号

### 3. **SPI通信检查**
- [ ] PB3 (SCK) → LCD模块SCK/SCL
- [ ] PB5 (MOSI) → LCD模块SDA/MOSI
- [ ] PD7 (CS) → LCD模块CS
- [ ] PB4 (DC) → LCD模块DC/A0

### 4. **LCD模块类型确认**
常见控制器:
- ST7789V (240x320, 通用型)
- ILI9341 (240x320, 常用)
- ST7735 (128x160, 小屏)

**确认方法**:
1. 查看LCD模块丝印
2. 测量分辨率 (通过颜色测试条)
3. 尝试不同的初始化序列

---

## 📊 问题诊断决策树

```
LCD屏幕暗淡？
│
├─ 串口无输出？
│  ├─ YES → 检查UART连接 (115200波特率)
│  └─ NO → 继续下一步
│
├─ SPI1 Enabled: NO？
│  ├─ YES → 检查 MX_SPI1_Init() 调用
│  └─ NO → 继续下一步
│
├─ GPIO状态切换失败？
│  ├─ YES → 检查GPIO配置和时钟
│  └─ NO → 继续下一步
│
├─ SPI传输ERROR？
│  ├─ YES → 检查SPI物理连接
│  └─ NO → 继续下一步
│
├─ 初始化命令全部成功？
│  ├─ YES → 硬件背光问题
│  │         1. 检查背光电源
│  │         2. 调整电位器
│  │         3. LCD型号不匹配
│  └─ NO → 软件配置问题
```

---

## 🔬 高级调试技巧

### 1. **使用逻辑分析仪**
```
监测信号:
- CH0: PB3 (SCK)
- CH1: PB5 (MOSI)
- CH2: PD7 (CS)
- CH3: PB4 (DC)

预期波形:
- CS拉低期间有SCK时钟
- MOSI数据跟随时钟变化
- DC=0时发送命令，DC=1时发送数据
```

### 2. **万用表测量**
```
测量点                预期电压
PB7 (LCD_PWR)         3.3V
PB6 (LCD_RST)         0V → 3.3V
PB3 (SCK)             脉冲波形
PB5 (MOSI)            脉冲波形
LCD VCC               3.3V
LCD GND               0V
```

### 3. **示波器观察**
```
信号              频率          占空比
SCK              ~MHz          50%
MOSI             根据数据变化
CS               低电平期间传输
```

---

## 📝 请提供的信息

为了进一步诊断，请提供:

1. **完整的串口输出** (从开机到稳定运行)
2. **LCD模块型号** (丝印标识)
3. **屏幕现象描述**:
   - 完全黑屏？
   - 微弱可见？
   - 有背光但无图像？
   - 看到彩色条纹？
4. **LED灯状态** (哪个LED亮？)
5. **倾斜开发板时LED是否切换？**

---

## 🎯 下一步行动

根据串口输出，我们可以:

1. **如果SPI通信失败** → 修改SPI时钟分频
2. **如果GPIO失败** → 重新生成GPIO配置
3. **如果命令成功但屏幕暗** → 尝试其他LCD控制器初始化序列
4. **如果背光独立供电** → 提供外部5V背光电源

---

**当前版本特点**: 最详细的硬件和软件诊断信息，可精确定位LCD显示问题根源。

请发送串口输出，让我们一起解决这个问题！ 🚀
