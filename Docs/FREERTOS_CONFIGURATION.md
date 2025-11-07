# ⚙️ FreeRTOS Configuration Guide - Fix Common Errors

## 🚨 Two Critical Configuration Issues

When using FreeRTOS with STM32, you MUST configure these correctly or your system will crash!

---

## ❌ Error 1: HAL Timebase Warning

### The Warning Message
```
When RTOS is used, it is strongly recommended to use a HAL 
timebase source other than the Systick.
```

### Why This Happens
- **FreeRTOS** needs SysTick for its scheduler (task switching)
- **HAL library** also wants SysTick for delays (HAL_Delay)
- **Both fighting over SysTick = CRASH!** 💥

### The Fix (Step-by-Step)

#### In STM32CubeIDE (.ioc file):

1. **Open your .ioc file** (double-click in Project Explorer)

2. **Navigate to SYS configuration:**
   ```
   Left Panel → System Core → SYS
   ```

3. **Change Timebase Source:**
   ```
   Timebase Source: [SysTick ▼]  ← Click here
   
   Change to:
   
   Timebase Source: [TIM1 ▼]     ← Select this
   ```

4. **Alternative timers** (if TIM1 is already used):
   - **TIM6** (basic timer, ideal)
   - **TIM7** (basic timer, ideal)
   - **TIM2** (general purpose)
   - Avoid TIM3/TIM4 if you need them for PWM

5. **Save** (Ctrl + S)

6. **Regenerate Code** (Project → Generate Code)

### Visual Guide
```
┌─────────────────────────────────────────┐
│ System Core                             │
│  ├─ GPIO                                │
│  ├─ DMA                                 │
│  ├─ NVIC                                │
│  └─ SYS  ◄── Click here!                │
│      │                                  │
│      └─ Mode and Configuration          │
│          ├─ Timebase Source:            │
│          │   ┌────────────────┐         │
│          │   │ TIM1        ▼ │ ◄── Change this!
│          │   └────────────────┘         │
│          │   (NOT SysTick!)             │
│          └─ Debug: Serial Wire          │
└─────────────────────────────────────────┘
```

---

## ❌ Error 2: NVIC Configuration Warning

### The Warning Message
```
These peripherals still have some not configured or 
wrong parameter values: [NVIC]
```

### Why This Happens
- FreeRTOS has **strict rules** for interrupt priorities
- Wrong priorities can cause **hard faults** and crashes
- Interrupts using FreeRTOS API must have priority ≥ 5

### Understanding Priorities

```
┌────────────────────────────────────────────┐
│  Priority Level  │  Type          │  Can Use FreeRTOS API? │
├──────────────────┼────────────────┼────────────────────────┤
│  0 (Highest)     │  Critical      │  ❌ NO                 │
│  1               │  Critical      │  ❌ NO                 │
│  2               │  Critical      │  ❌ NO                 │
│  3               │  Critical      │  ❌ NO                 │
│  4               │  Critical      │  ❌ NO                 │
├──────────────────┼────────────────┼────────────────────────┤
│  5               │  Normal        │  ✅ YES                │
│  6               │  Normal        │  ✅ YES                │
│  7               │  Normal        │  ✅ YES                │
│  ...             │  Normal        │  ✅ YES                │
│  15 (Lowest)     │  Normal        │  ✅ YES                │
└──────────────────┴────────────────┴────────────────────────┘
```

**Rule:** If your interrupt calls ANY FreeRTOS function (queues, semaphores, delays), it MUST have priority 5-15!

### The Fix (Step-by-Step)

#### In STM32CubeIDE (.ioc file):

1. **Navigate to NVIC configuration:**
   ```
   Left Panel → System Core → NVIC
   ```
   
   **You'll see a RED CIRCLE (🔴) next to NVIC** - this is the error indicator!

2. **Click the NVIC tab** in the main window (not NVIC Settings)
   - You'll see a table with columns: Interrupt, Enabled, Preemption Priority, Sub Priority

3. **Configure each interrupt priority in the table:**

#### For USART2 (sends data via queue):
```
Find row: "USART2 global interrupt"
  ├─ Enabled: ☑ (check this box)
  ├─ Preemption Priority: Click and type "5"    ← Set this!
  └─ Sub Priority: 0 (usually already set)      ← Keep as 0
```

**How to change:** Click directly in the "Preemption Priority" cell and type the number

#### For Timebase Timer (TIM1):
```
Find row: "TIM1 update interrupt" or "TIM1 update interrupt and TIM10 global interrupt"
  ├─ Enabled: ☑ (check this box)
  ├─ Preemption Priority: Click and type "0"    ← Highest priority!
  └─ Sub Priority: 0 (usually already set)      ← Keep as 0
```

4. **Enable IRQ Handler Generation:**
   - Click the **Code generation** tab (next to NVIC tab)
   - In the table, find these interrupts:
     - **USART2 global interrupt** → Check ☑ Generate IRQ handler
     - **TIM1 update interrupt** → Check ☑ Generate IRQ handler

5. **Save (Ctrl+S)** - The red circle should now disappear! ✅

6. **Regenerate Code** (Project → Generate Code)

**Visual Verification:**
- ✅ Red circle on NVIC disappeared
- ✅ NVIC tab shows green check or no error
- ✅ Code generation successful without warnings

### Visual Guide
```
┌────────────────────────────────────────────────────────┐
│ System Core                                            │
│  ├─ GPIO                                               │
│  ├─ DMA                                                │
│  ├─ NVIC  🔴 ← RED CIRCLE means error!                │
│  └─ SYS                                                │
│                                                        │
│ Click on NVIC to open configuration                   │
│                                                        │
│ Main Window:                                          │
│ ┌────────────────────────────────────────────────┐   │
│ │ NVIC Configuration                             │   │
│ │                                                │   │
│ │ Tab: [NVIC] [Code generation] [NVIC Settings] │   │
│ │       ^^^^                                      │   │
│ │       Click this tab!                          │   │
│ │                                                │   │
│ │ Interrupt Table:                               │   │
│ │ ┌──────────────────────┬─────┬─────┬─────┐   │   │
│ │ │ Interrupt            │ ☑   │ Pre │ Sub │   │   │
│ │ ├──────────────────────┼─────┼─────┼─────┤   │   │
│ │ │ USART2 global int    │ ☑  │  5  │  0  │   │   │
│ │ │                      │     │  ^Click here │   │
│ │ │ TIM1 update int      │ ☑  │  0  │  0  │   │   │
│ │ │                      │     │  ^Click here │   │
│ │ └──────────────────────┴─────┴─────┴─────┘   │   │
│ │                                                │   │
│ │ Click in the cells to edit priorities!        │   │
│ └────────────────────────────────────────────────┘   │
│                                                        │
│ After setting priorities correctly:                   │
│  ├─ NVIC  ✅ ← RED CIRCLE DISAPPEARS!                │
└────────────────────────────────────────────────────────┘
```

**Key Points:**
- 🔴 **Red circle** = Configuration error
- ✅ **No circle or green** = Correctly configured
- Click directly in table cells to edit
- Press Enter after typing to confirm changes

---

## 📋 Complete Configuration Checklist

### ✅ Step-by-Step Checklist

- [ ] **1. Open .ioc file in STM32CubeIDE**
- [ ] **2. Enable FreeRTOS**
  - [ ] Middleware → FREERTOS
  - [ ] Interface: CMSIS_V2
- [ ] **3. Fix Timebase Warning**
  - [ ] System Core → SYS
  - [ ] Timebase Source: TIM1 (not SysTick!)
- [ ] **4. Fix NVIC Warning**
  - [ ] System Core → NVIC
  - [ ] USART2: Priority 5
  - [ ] Timebase Timer: Priority 0
  - [ ] Enable IRQ handlers in Code generation tab
- [ ] **5. Save (Ctrl+S)**
- [ ] **6. Generate Code (Project → Generate Code)**
- [ ] **7. Check for warnings**
  - [ ] No red errors
  - [ ] "Code generated successfully"

---

## 🎯 Quick Configuration Table

### Recommended Settings for This Project

| Component | Setting | Value | Why |
|-----------|---------|-------|-----|
| **SYS** | Timebase Source | **TIM1** | FreeRTOS needs SysTick |
| **NVIC** | TIM1 Priority | **0** | Highest (critical timing) |
| **NVIC** | USART2 Priority | **5** | Uses FreeRTOS queue |
| **FreeRTOS** | Interface | **CMSIS_V2** | Modern API |
| **FreeRTOS** | Heap Size | **15360** | Enough for tasks & queues |
| **SensorTask** | Stack Size | **512 words** | Adequate for sensor task |
| **UartTask** | Stack Size | **512 words** | Adequate for UART task |

---

## 🔍 Verification

### How to Know It's Configured Correctly

1. **After generating code**, check console:
   ```
   ✅ "Code generated successfully"
   ✅ No warnings about timebase
   ✅ No warnings about NVIC
   ```

2. **In generated main.c**, you should see:
   ```c
   // HAL_InitTick using TIM1 (not SysTick)
   HAL_StatusTypeDef HAL_InitTick(uint32_t TickPriority)
   {
     // Should reference TIM1, not SysTick
   }
   ```

3. **Build the project** (hammer icon):
   ```
   ✅ 0 errors
   ✅ 0 warnings (or only minor ones)
   ```

4. **Upload and run**:
   ```
   ✅ No immediate crash
   ✅ Serial output appears
   ✅ JSON data flows continuously
   ```

---

## 🐛 Common Mistakes

### ❌ Mistake 1: Forgot to Change Timebase
**Symptom:** System crashes immediately or after a few seconds
**Fix:** Change SYS → Timebase Source to TIM1

### ❌ Mistake 2: USART Priority Too High (0-4)
**Symptom:** Hard fault when UART interrupt fires
**Fix:** Change USART2 priority to 5 or higher

### ❌ Mistake 3: Didn't Regenerate Code
**Symptom:** Changes not applied, still crashes
**Fix:** Always click "Generate Code" after changes

### ❌ Mistake 4: Used Wrong Timer
**Symptom:** Timer conflict, other features don't work
**Fix:** Use TIM1, TIM6, or TIM7 (basic timers)

### ❌ Mistake 5: Forgot IRQ Handler
**Symptom:** Interrupt doesn't trigger
**Fix:** Enable "Generate IRQ handler" in Code generation tab

---

## 📚 Additional Resources

### Understanding Interrupt Priorities

**Lower Number = Higher Priority:**
```
Priority 0  ►  Executes first  (most urgent)
Priority 1  ►  Executes second
Priority 2  ►  Executes third
...
Priority 15 ►  Executes last   (least urgent)
```

**Preemption vs Sub Priority:**
- **Preemption**: Can interrupt lower priority ISRs
- **Sub Priority**: Used when same preemption priority
- For this project, just use sub priority = 0

### FreeRTOS configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY

This is set automatically by STM32CubeMX. It defines:
- Any interrupt with priority 5-15 can use FreeRTOS API
- Any interrupt with priority 0-4 is "above" FreeRTOS

**In code, this looks like:**
```c
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY 5
```

---

## 🎓 Why This Matters

### Without Correct Configuration:

1. **Hard Faults** - Random crashes
2. **Stack Corruption** - Memory errors
3. **Timing Issues** - Delays don't work
4. **Task Starvation** - Tasks don't run
5. **Unpredictable Behavior** - Intermittent problems

### With Correct Configuration:

1. ✅ **Stable Operation** - No crashes
2. ✅ **Predictable Timing** - Tasks run on schedule
3. ✅ **Reliable Communication** - UART works perfectly
4. ✅ **Easy Debugging** - Behavior is consistent
5. ✅ **Professional Code** - Industry standards

---

## 🚀 After Configuration

Once you've fixed both issues:

1. **Save your .ioc file** as a template
2. **Test thoroughly** - Let it run for 5+ minutes
3. **Check for stability** - No crashes or resets
4. **Verify data flow** - JSON appears consistently
5. **Move forward** - Connect to ESP32!

---

## ✅ Configuration Complete!

When you see:
- ✅ No warnings in CubeMX
- ✅ Code generates successfully
- ✅ System runs stably
- ✅ UART data flows continuously

**You're ready to proceed with the rest of the project!**

---

## 💡 Pro Tips

1. **Always change timebase** when using FreeRTOS (not optional!)
2. **Document your NVIC priorities** in code comments
3. **Test after each change** - Don't change everything at once
4. **Use basic timers** (TIM6/TIM7) for timebase when possible
5. **Keep priorities simple** - Use 0 for critical, 5 for FreeRTOS

---

**Need more help?** See `TROUBLESHOOTING.md` for specific error messages!

**Questions?** Check `FAQ.md` for FreeRTOS questions!

**Ready to continue?** Go back to `STM32/README_STM32.md`!
