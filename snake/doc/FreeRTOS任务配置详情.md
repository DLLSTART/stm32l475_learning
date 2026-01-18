# FreeRTOS 任务配置详情

**日期**: 2026-01-18  
**项目**: STM32L475VET6 Snake Game  
**配置文件**: `Core/Src/freertos.c`

---

## 📊 任务配置总览

### 当前任务列表

| 任务名称 | 栈大小(字) | 栈大小(字节) | 优先级 | 入口函数 | 状态 |
|---------|-----------|-------------|--------|---------|------|
| **defaultTask** | 128 | 512 | osPriorityNormal (24) | `StartDefaultTask` | ✅ 运行中 |
| **ledTask** | 128 | 512 | osPriorityNormal (24) | `Led_Task_Entry` | ✅ 运行中 |
| **imuTask** | 1024 | 4096 | osPriorityNormal (24) | `Imu_Task_Entry` | ✅ 运行中 |

### 额外的系统任务

| 任务名称 | 栈大小(字) | 优先级 | 说明 |
|---------|-----------|--------|------|
| **IDLE Task** | 128 (configMINIMAL_STACK_SIZE) | 0 (最低) | FreeRTOS空闲任务 |
| **Timer Service** | 256 (configTIMER_TASK_STACK_DEPTH) | 2 (configTIMER_TASK_PRIORITY) | 软件定时器任务 |

---

## 🔍 详细任务配置

### 1. defaultTask（默认任务）

```c
// 任务属性定义
const osThreadAttr_t defaultTask_attributes = {
  .name = "defaultTask",
  .stack_size = 128 * 4,              // 512 字节
  .priority = (osPriority_t) osPriorityNormal,
};

// 任务创建
defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);
```

**功能说明**:
- 由STM32CubeMX自动生成的默认任务
- 当前功能：1ms延时循环（基本空闲）
- 可用于定期监控内存（当前已注释）

**入口函数**:
```c
void StartDefaultTask(void *argument)
{
  for(;;)
  {
    osDelay(1);  // 1ms延时
  }
}
```

**内存占用**:
- 任务栈: 512 字节
- TCB (Task Control Block): ~100 字节

---

### 2. ledTask（LED控制任务）

```c
// 任务属性定义
const osThreadAttr_t led_task_attributes = {
  .name = "ledTask",
  .stack_size = 128 * 4,              // 512 字节
  .priority = (osPriority_t) osPriorityNormal,
};

// 任务创建
led_task_handle = osThreadNew(Led_Task_Entry, NULL, &led_task_attributes);
```

**功能说明**:
- 控制LED灯闪烁
- 提供系统运行状态指示
- 周期性运行，低CPU占用

**入口函数**: `Led_Task_Entry()` (定义在 `Core/Src/led_task.c`)

**内存占用**:
- 任务栈: 512 字节
- TCB: ~100 字节
- 总计: ~612 字节

---

### 3. imuTask（IMU传感器任务）

```c
// 任务属性定义
const osThreadAttr_t imu_task_attributes = {
  .name = "imuTask",
  .stack_size = 1024 * 4,             // 4096 字节 (增加以支持LCD操作)
  .priority = (osPriority_t) osPriorityNormal,
};

// 任务创建
imu_task_handle = osThreadNew(Imu_Task_Entry, NULL, &imu_task_attributes);
```

**功能说明**:
- 读取IMU传感器数据（加速度计、陀螺仪）
- 在LCD上显示姿态角度
- 更新LCD显示内容

**入口函数**: `Imu_Task_Entry()` (定义在 `Core/Src/imu_task.c`)

**栈大小说明**:
- 原始需求: ~2KB
- 增加至4KB原因：LCD显示函数需要较大栈空间
- LCD字符串缓冲区
- sprintf格式化输出
- LCD绘图函数调用栈

**内存占用**:
- 任务栈: 4096 字节
- TCB: ~100 字节
- 总计: ~4196 字节

---

## 🎯 优先级详解

### CMSIS-RTOS v2 优先级映射

```c
// FreeRTOSConfig.h
#define configMAX_PRIORITIES  56

// CMSIS-RTOS v2 优先级定义 (cmsis_os2.h)
typedef enum {
  osPriorityNone          =  0,         // 无优先级
  osPriorityIdle          =  1,         // 空闲任务
  osPriorityLow           =  8,         // 低优先级
  osPriorityLow1          =  8+1,       // 低优先级+1
  osPriorityLow2          =  8+2,       // 低优先级+2
  osPriorityLow3          =  8+3,       // 低优先级+3
  osPriorityLow4          =  8+4,       // 低优先级+4
  osPriorityLow5          =  8+5,       // 低优先级+5
  osPriorityLow6          =  8+6,       // 低优先级+6
  osPriorityLow7          =  8+7,       // 低优先级+7
  osPriorityBelowNormal   = 16,         // 低于正常
  osPriorityBelowNormal1  = 16+1,       // 低于正常+1
  // ...
  osPriorityNormal        = 24,         // ⭐ 正常优先级（当前所有任务）
  osPriorityNormal1       = 24+1,       // 正常优先级+1
  // ...
  osPriorityAboveNormal   = 32,         // 高于正常
  osPriorityAboveNormal1  = 32+1,       // 高于正常+1
  // ...
  osPriorityHigh          = 40,         // 高优先级
  osPriorityHigh1         = 40+1,       // 高优先级+1
  // ...
  osPriorityRealtime      = 48,         // 实时优先级
  osPriorityRealtime1     = 48+1,       // 实时优先级+1
  // ...
  osPriorityISR           = 56,         // 中断服务优先级
} osPriority_t;
```

### 当前项目优先级分配

| 任务 | CMSIS优先级 | FreeRTOS优先级 | 说明 |
|------|------------|---------------|------|
| IDLE Task | osPriorityIdle (1) | 0 | 空闲任务 |
| Timer Service | - | 2 | 软件定时器 |
| defaultTask | osPriorityNormal (24) | 24 | 默认任务 |
| ledTask | osPriorityNormal (24) | 24 | LED任务 |
| imuTask | osPriorityNormal (24) | 24 | IMU任务 |

**注意**: 
- 所有用户任务优先级相同（24）
- FreeRTOS采用时间片轮转调度
- 同优先级任务平均分配CPU时间

---

## 💾 内存占用分析

### FreeRTOS 堆内存配置

```c
// FreeRTOSConfig.h
#define configTOTAL_HEAP_SIZE  ((size_t)15000)  // 15KB
```

### 内存分配详情

#### 1. 任务栈内存（从堆分配）

| 任务 | 栈大小 | 占用百分比 |
|------|--------|-----------|
| defaultTask | 512 B | 3.41% |
| ledTask | 512 B | 3.41% |
| imuTask | 4096 B | 27.31% |
| IDLE Task | 512 B | 3.41% |
| Timer Service | 1024 B | 6.83% |
| **栈总计** | **6656 B** | **44.37%** |

#### 2. 任务控制块（TCB）

每个任务的TCB约占100字节：
- 5个任务 × 100 = 500 字节 (3.33%)

#### 3. 其他内核对象

- 队列、信号量、互斥锁等（如有）
- 预估: ~500 字节 (3.33%)

#### 4. 总内存占用估算

| 项目 | 内存占用 | 百分比 |
|------|---------|--------|
| 任务栈 | 6656 B | 44.37% |
| TCB | 500 B | 3.33% |
| 内核对象 | 500 B | 3.33% |
| **已使用** | **~7656 B** | **~51.04%** |
| **剩余可用** | **~7344 B** | **~48.96%** |

### 实际剩余堆内存

可通过以下函数获取：
```c
size_t free_heap = xPortGetFreeHeapSize();
```

---

## 🔧 任务管理函数

### 内存监控函数

项目中已实现的内存监控功能（`Core/Src/freertos.c`）：

#### 1. 获取任务剩余栈
```c
uint32_t Mem_Get_Task_Stack_Free(TaskHandle_t task_handle);
```

#### 2. 获取剩余堆
```c
size_t Mem_Get_Free_Heap_Size(void);
```

#### 3. 打印所有任务栈信息
```c
void Mem_Print_Tasks_Stack_Info(void);
```

**输出示例**:
```
========== Task Stack Usage ==========
defaultTask: Free 112 words (Config: 128)
ledTask:     Free 105 words (Config: 128)
imuTask:     Free 650 words (Config: 1024)

FreeRTOS Heap: Free 7344 bytes (Config: 15000)
======================================
```

### 错误处理Hook

#### 1. 堆栈溢出检测
```c
void vApplicationStackOverflowHook(TaskHandle_t xTask, char *pcTaskName);
```
- **现象**: 红色LED快速闪烁（100ms）
- **原因**: 任务栈不足
- **解决**: 增加对应任务的`stack_size`

#### 2. 堆分配失败检测
```c
void vApplicationMallocFailedHook(void);
```
- **现象**: 绿色LED快速闪烁（100ms）
- **原因**: FreeRTOS堆内存不足
- **解决**: 增加`configTOTAL_HEAP_SIZE`

---

## 📈 任务调度分析

### 调度策略

- **调度器类型**: 抢占式调度（Preemptive）
- **时间片**: 1ms (configTICK_RATE_HZ = 1000)
- **同优先级调度**: 时间片轮转（Round Robin）

### 任务切换时机

1. **时间片到期**: 同优先级任务轮换
2. **任务阻塞**: 调用`osDelay()`、等待信号量等
3. **高优先级任务就绪**: 立即抢占
4. **任务主动让出**: 调用`taskYIELD()`

### 当前任务行为

#### defaultTask
```c
osDelay(1);  // 每1ms延时，让出CPU
```
- CPU占用: 极低（几乎为0）
- 每秒切换1000次

#### ledTask
```c
osDelay(500);  // 通常500ms延时
```
- CPU占用: 极低
- 每秒切换2次

#### imuTask
```c
osDelay(100);  // 通常100ms延时
```
- CPU占用: 低-中等（取决于LCD操作）
- 每秒更新10次

---

## ⚙️ 优化建议

### 1. 优先级调整

**建议优先级分配**:

```c
// 推荐配置
const osThreadAttr_t defaultTask_attributes = {
  .priority = (osPriority_t) osPriorityLow,  // 降低到低优先级
};

const osThreadAttr_t led_task_attributes = {
  .priority = (osPriority_t) osPriorityBelowNormal,  // 低于正常
};

const osThreadAttr_t imu_task_attributes = {
  .priority = (osPriority_t) osPriorityNormal,  // 保持正常
};
```

**理由**:
- defaultTask几乎无实际工作，降低优先级
- LED任务为指示功能，不需要高优先级
- IMU任务涉及传感器读取和显示，保持正常优先级

### 2. 栈大小优化

**当前配置可能过于保守**:

| 任务 | 当前配置 | 建议配置 | 说明 |
|------|---------|---------|------|
| defaultTask | 512 B | 256 B | 任务几乎空闲 |
| ledTask | 512 B | 256 B | 简单的GPIO操作 |
| imuTask | 4096 B | 3072 B | 可尝试减少，需测试 |

**注意**: 修改前请用`Mem_Print_Tasks_Stack_Info()`监控实际使用量！

### 3. 内存监控启用

**在defaultTask中启用内存监控**:

```c
void StartDefaultTask(void *argument)
{
  uint32_t counter = 0;
  
  for(;;)
  {
    // 每10秒打印一次内存使用
    if (counter >= 10000)
    {
      Mem_Print_Tasks_Stack_Info();
      counter = 0;
    }
    counter++;
    osDelay(1);
  }
}
```

### 4. 删除不必要的任务

**defaultTask当前无实际用途**:

选项1：删除任务
```c
// 注释掉创建代码
// defaultTaskHandle = osThreadNew(StartDefaultTask, NULL, &defaultTask_attributes);
```

选项2：赋予实际功能（如内存监控、看门狗喂狗等）

---

## 🧪 调试命令

### 查看任务栈使用

在串口命令中添加（如已启用串口功能）:
```c
Mem_Print_Tasks_Stack_Info();
```

### 查看剩余堆
```c
size_t free_heap = xPortGetFreeHeapSize();
printf("Free heap: %lu bytes\r\n", (unsigned long)free_heap);
```

### 获取任务句柄
```c
// 在freertos.c中已定义全局句柄
extern osThreadId_t defaultTaskHandle;
extern osThreadId_t led_task_handle;
extern osThreadId_t imu_task_handle;
```

---

## 📊 快速总结表

### 任务对比

| 指标 | defaultTask | ledTask | imuTask |
|------|------------|---------|---------|
| **栈大小** | 512 B | 512 B | 4096 B |
| **优先级** | 24 | 24 | 24 |
| **更新周期** | 1 ms | ~500 ms | ~100 ms |
| **CPU占用** | 极低 | 极低 | 低-中 |
| **功能** | 空闲循环 | LED闪烁 | IMU+LCD |
| **重要性** | ⭐ | ⭐⭐ | ⭐⭐⭐⭐ |
| **可优化** | ✅ 可删除/降优先级 | ✅ 可降优先级 | ⚠️ 谨慎优化 |

### 内存总览

```
┌─────────────────────────────────────┐
│   FreeRTOS Heap: 15000 bytes        │
├─────────────────────────────────────┤
│ ████████████░░░░░░░░░░░░░░ 51%      │
├─────────────────────────────────────┤
│ 已使用: ~7656 B                      │
│   - 任务栈: 6656 B (44%)             │
│   - TCB: 500 B (3%)                  │
│   - 其他: 500 B (3%)                 │
│ 剩余: ~7344 B (49%)                  │
└─────────────────────────────────────┘
```

---

## 📖 相关文档

- `doc/LCD屏幕不亮问题修复报告.md` - 内存问题修复详情
- `doc/内存保护机制使用指南.md` - 内存管理指南
- `Core/Inc/FreeRTOSConfig.h` - FreeRTOS配置文件
- `Core/Src/freertos.c` - 任务创建和管理

---

**更新日期**: 2026-01-18  
**文档状态**: ✅ 完整

如需调整任务配置，请修改 `Core/Src/freertos.c` 中的任务属性定义。
