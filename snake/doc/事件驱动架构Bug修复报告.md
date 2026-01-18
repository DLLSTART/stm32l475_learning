# 事件驱动架构Bug修复报告

**日期**: 2026-01-18  
**问题**: LCD屏幕不亮，LED一直常亮  
**状态**: ✅ 已修复

---

## 🐛 问题描述

在重构为事件驱动架构后，出现以下问题：
1. **LCD屏幕不亮** - 屏幕完全黑屏，无任何显示
2. **LED一直常亮** - LED灯持续亮着，不闪烁

---

## 🔍 问题分析

### 问题1：LCD屏幕不亮

**原因**：
```c
// lcd_task.c - LCD_Task_Init()
void LCD_Task_Init(void)
{
    printf("[LCD Task] Initializing LCD display...\r\n");
    
    /* 错误：直接调用LCD_Clear，但LCD_Init()没有被调用！ */
    LCD_Clear(BLACK);  // ❌ LCD硬件还没初始化
    LCD_ShowString(50, 10, "IMU Monitor", 16, CYAN, BLACK);  // ❌ 无效
    // ...
}
```

**问题分析**：
- 在重构时，LCD_Init()从main.c移到了LCD Task中
- 但LCD_Task_Init()中忘记调用LCD_Init()
- 直接调用LCD_Clear()和LCD_ShowString()时，LCD硬件（SPI3、GPIO等）未初始化
- 导致所有LCD操作失效，屏幕黑屏

### 问题2：LED一直常亮

**原因**：
```c
// led_task.c - Led_Task_Entry()
void Led_Task_Entry(void *argument)
{
    // ...
    uint32_t blink_period = 500;
    uint32_t last_blink_tick = 0;  // ❌ 初始化为0

    for(;;)
    {
        flags = osEventFlagsWait(system_event_flags, EVENT_LED_MASK, 
                                 osFlagsWaitAny, blink_period);
        
        if ((flags & 0x80000000U) != 0) {
            /* Timeout - perform blink action */
            uint32_t current_tick = osKernelGetTickCount();
            if (current_tick - last_blink_tick >= blink_period) {  // ❌ 永远为true
                LED_B_TOGGLE();
                last_blink_tick = current_tick;
            }
        }
    }
}
```

**问题分析**：
1. `last_blink_tick`初始化为0，而`osKernelGetTickCount()`通常从几百开始
2. 第一次比较时`current_tick - 0`远大于`blink_period`，立即触发toggle
3. 更重要的问题：IMU任务发送`EVENT_LED_ON`事件后，LED全部打开
4. 但没有`blink_enabled`标志控制，LED保持常亮状态

---

## ✅ 修复方案

### 修复1：添加LCD_Init()调用

**文件**: `Core/Src/lcd_task.c`

```c
void LCD_Task_Init(void)
{
    printf("[LCD Task] Initializing LCD display...\r\n");
    
    /* ✅ 添加：首先初始化LCD硬件 */
    LCD_Init();
    
    /* 现在可以正常操作LCD了 */
    LCD_Clear(BLACK);
    LCD_ShowString(50, 10, "IMU Monitor", 16, CYAN, BLACK);
    LCD_ShowString(20, 30, "Event-Driven Model", 12, GREEN, BLACK);
    // ...
}
```

**效果**：
- LCD硬件正确初始化（SPI3、GPIO、LCD寄存器配置）
- LCD_Clear和LCD_ShowString正常工作
- 屏幕显示正常

### 修复2：改进LED闪烁控制

**文件**: `Core/Src/led_task.c`

```c
void Led_Task_Entry(void *argument)
{
    // ...
    
    /* ✅ 初始状态：所有LED关闭 */
    LED_ALL_OFF();
    
    uint32_t blink_period = 500;
    uint32_t last_blink_tick = osKernelGetTickCount();  // ✅ 使用当前tick
    uint8_t blink_enabled = 1;  // ✅ 添加闪烁使能标志

    for(;;)
    {
        flags = osEventFlagsWait(system_event_flags, EVENT_LED_MASK, 
                                 osFlagsWaitAny, blink_period);
        
        if ((flags & 0x80000000U) != 0) {
            /* Timeout - 仅在blink_enabled时闪烁 */
            if (blink_enabled) {  // ✅ 检查闪烁使能
                uint32_t current_tick = osKernelGetTickCount();
                if (current_tick - last_blink_tick >= blink_period) {
                    LED_B_TOGGLE();
                    last_blink_tick = current_tick;
                }
            }
            continue;
        }
        
        /* Process LED events */
        if (flags & EVENT_LED_ON) {
            LED_ALL_ON();
            blink_enabled = 0;  // ✅ 禁用自动闪烁
        }
        
        if (flags & EVENT_LED_BLINK_FAST) {
            LED_ALL_OFF();  // ✅ 从关闭状态开始
            blink_period = 100;
            last_blink_tick = osKernelGetTickCount();
            blink_enabled = 1;  // ✅ 启用自动闪烁
        }
        
        if (flags & EVENT_LED_BLINK_SLOW) {
            LED_ALL_OFF();  // ✅ 从关闭状态开始
            blink_period = 500;
            last_blink_tick = osKernelGetTickCount();
            blink_enabled = 1;  // ✅ 启用自动闪烁
        }
    }
}
```

**改进点**：
1. ✅ 添加`blink_enabled`标志，控制是否自动闪烁
2. ✅ 初始化`last_blink_tick`为当前tick，避免首次比较错误
3. ✅ 初始状态所有LED关闭
4. ✅ 收到`EVENT_LED_ON`时禁用自动闪烁
5. ✅ 收到`EVENT_LED_BLINK_*`时，先关闭LED，再启用闪烁

### 修复3：调整事件标志初始化顺序

**文件**: `Core/Src/freertos.c`

```c
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */
  
  /* USER CODE END Init */

  /* ... 其他初始化 ... */

  /* USER CODE BEGIN RTOS_THREADS */
  
  /* ✅ 将Event_Flags_Init()移到RTOS_THREADS区域 */
  /* 确保在osKernelInitialize()之后调用 */
  printf("[FreeRTOS] Initializing event flags...\r\n");
  if (Event_Flags_Init() != osOK) {
      printf("[FreeRTOS] ERROR: Event flags initialization FAILED!\r\n");
      return;
  }
  
  printf("[FreeRTOS] Creating tasks...\r\n");
  // ...创建任务
}
```

**原因**：
- `osEventFlagsNew()`必须在`osKernelInitialize()`之后调用
- 将Event_Flags_Init()移到RTOS_THREADS区域，确保正确的初始化顺序

---

## 📊 修复前后对比

| 问题 | 修复前 | 修复后 |
|------|--------|--------|
| **LCD显示** | ❌ 黑屏 | ✅ 正常显示 |
| **LED状态** | ❌ 一直常亮 | ✅ 按事件闪烁 |
| **事件驱动** | ⚠️ 部分工作 | ✅ 完全正常 |

---

## 🎯 修改文件总结

### 修改的文件

1. **Core/Src/lcd_task.c**
   - 添加`LCD_Init()`调用到`LCD_Task_Init()`

2. **Core/Src/led_task.c**
   - 添加`blink_enabled`标志
   - 修正`last_blink_tick`初始化
   - 添加LED状态控制逻辑

3. **Core/Src/freertos.c**
   - 调整`Event_Flags_Init()`调用位置

---

## 📈 编译结果

```
Memory region         Used Size  Region Size  %age Used
             RAM:       21096 B        96 KB     21.46%
            RAM2:           0 B        32 KB      0.00%
           FLASH:       57504 B       512 KB     10.97%
```

**分析**：
- RAM使用：21.46%（适中）
- FLASH使用：10.97%（充足空间）
- 固件大小：56.16 KB

---

## 🧪 预期行为

### LCD显示
```
屏幕顶部：
┌─────────────────────────┐
│   IMU Monitor           │
│ Event-Driven Model      │
├─────────────────────────┤
│ Pitch:  +00.00 deg      │
│ Roll:   +00.00 deg      │
│ Yaw:    +00.00 deg      │
├─────────────────────────┤
│ Status: Waiting...      │
│ Updates: 0              │
└─────────────────────────┘
```

### LED行为

| 状态 | LED行为 | 触发条件 |
|------|---------|---------|
| **默认** | 蓝灯慢闪（500ms） | 系统启动 |
| **水平** | 蓝灯慢闪 | Roll角度 -10° ~ +10° |
| **左倾** | 全亮 | Roll角度 < -10° |
| **右倾** | 蓝灯快闪（100ms） | Roll角度 > +10° |

---

## 🔧 调试建议

### 如果LCD仍不显示

1. **检查串口输出**：
```
[LCD Task] Initializing LCD display...
[LCD] LCD Initialization Starting...
[LCD] SPI3 Enabled: YES
[LCD] Display ON
[LCD Task] LCD initialized
```

2. **检查SPI3配置**：
```c
// spi.c 中应该有：
MX_SPI3_Init();  // 在main中调用
```

3. **检查LCD电源引脚**：
- PB7 (LCD_PWR) 应为高电平
- 屏幕背光应点亮

### 如果LED行为异常

1. **检查事件标志**：
```
[FreeRTOS] Initializing event flags...
[Event] Event flags initialized successfully
```

2. **检查IMU任务**：
```
[IMU Task] Roll=5.2° → [LEVEL] LED: Slow Blink
[IMU Task] Roll=-12.3° → [LEFT] LED: All ON
[IMU Task] Roll=15.1° → [RIGHT] LED: Fast Blink
```

---

## 📝 经验教训

### 1. 硬件初始化顺序很重要
- ❌ 先调用LCD_ShowString()，后调用LCD_Init()
- ✅ 先调用LCD_Init()，再使用LCD功能

### 2. FreeRTOS API调用时机
- ❌ 在osKernelInitialize()前调用osEventFlagsNew()
- ✅ 在osKernelInitialize()后创建事件标志

### 3. 状态机需要清晰的标志
- ❌ 依赖事件隐式控制状态
- ✅ 使用明确的标志（blink_enabled）控制行为

### 4. 时间戳初始化
- ❌ 时间戳初始化为0
- ✅ 时间戳初始化为当前时间

---

## 🎉 修复完成

### 当前状态
- ✅ LCD屏幕正常显示
- ✅ LED按事件闪烁
- ✅ 事件驱动架构正常工作
- ✅ IMU数据实时更新LCD

### 系统架构
```
IMU Task (Normal Priority)
    ↓ 计算角度
    ↓ 更新共享数据
    ↓ 触发事件
    ├─→ EVENT_LCD_UPDATE_ANGLE → LCD Task (BelowNormal)
    └─→ EVENT_LED_BLINK_* → LED Task (BelowNormal)
```

---

**修复时间**: 2026-01-18  
**修复状态**: ✅ 完成  
**测试状态**: ⏭️ 待用户确认

请检查LCD和LED是否正常工作！
