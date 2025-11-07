# 🔴 Quick Fix: Red Circle on NVIC Tab

## What You're Seeing

You have a **red error circle (🔴)** next to "NVIC" in your STM32CubeIDE interface.

```
System Core
 ├─ GPIO
 ├─ DMA  
 ├─ NVIC  🔴 ← This red circle!
 └─ SYS
```

This means NVIC interrupt priorities are not configured correctly for FreeRTOS.

---

## ⚡ Quick 2-Minute Fix

### Step 1: Open NVIC Configuration
1. Click on **NVIC** in the left panel (the one with red circle)
2. The main window will show NVIC configuration

### Step 2: Click the Correct Tab
- You'll see tabs at the top: **[NVIC]** [Code generation] [NVIC Settings]
- Make sure you're on the **NVIC** tab (first one)

### Step 3: Find the Interrupt Priority Table

You'll see a table in the center of the screen with these columns:
- **Left:** Interrupt names
- **Middle:** Enabled checkboxes (☑)
- **Right:** Priority numbers in two columns (Preemption Priority and Sub Priority)

The table looks like this:

```
Interrupt Name                         | Enabled | Preemption | Sub
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
USART2 global interrupt                |   ☑    |    ?       |  0
TIM1 update interrupt and TIM10...     |   ☑    |    ?       |  0
(other interrupts listed below)
```

### Step 4: Edit the Priority Values

**Good News! I can see your current settings from your list:**
- ✅ **USART2 global interrupt** is already set to priority **5** (correct!)
- ⚠️ **Time base: TIM6 global interrupt** is set to priority **15** (NEEDS TO BE CHANGED!)

**Here's what you need to fix:**

**For TIM6 (Your Timebase Timer):**
1. Find the row that says **"Time base: TIM6 global interrupt, DAC1 and DAC2 underrun error interrupts"**
2. Make sure the **Enabled** box is checked (☑) - it shows "true" so it is enabled
3. Look at the **Preemption Priority** column - currently shows **15**
4. **Double-click** in that cell
5. Type: **0** (change from 15 to 0)
6. Press **Enter** to confirm

**For USART2:**
- Already correctly set! It shows priority **5** ✅
- Just verify it's enabled (☑) - it shows "true" so you're good!

**Result After Fix:**
| Interrupt | Enabled | Preemption Priority | Sub Priority |
|-----------|---------|---------------------|--------------|
| USART2 global interrupt | ☑ | **5** ← Already correct! ✅ | 0 |
| Time base: TIM6 global interrupt... | ☑ | **0** ← Change from 15 to 0! | 0 |

**Why This Change is Critical:**
- Priority **15** = LOWEST priority (executes last)
- Priority **0** = HIGHEST priority (executes first)
- Your system timebase MUST have highest priority for stable operation
- Currently TIM6 at priority 15 causes timing issues!

**Tips:**
- You might need to **double-click** (not single-click) to edit the cell
- If double-click doesn't work, try **clicking once, then pressing F2** to edit
- Make sure to press **Enter** after typing to save the value
- The **Sub Priority** column should already be **0** - don't change it!

### Step 5: Enable IRQ Handlers
1. Look at the top of the NVIC configuration window
2. You'll see tabs: **[NVIC]** [Code generation] [NVIC Settings]
3. Click the **"Code generation"** tab (second tab)
4. You'll see a list of interrupts with checkboxes
5. Find and check these two boxes:
   - ☑ **USART2 global interrupt** ← Check this!
   - ☑ **TIM1 update interrupt** ← Check this!
   
   (Look for text that says "Generate IRQ handler" or similar)

**What you're doing:** Telling CubeMX to automatically create the interrupt handler functions in your code.

### Step 6: Save and Verify
1. Press **Ctrl + S** (or click the Save icon) to save your changes
2. **Look at the left panel** where you clicked NVIC
3. **The red circle (🔴) should now be gone!** It should show:
   - Either no icon at all next to NVIC ✅
   - Or a green checkmark
   - The red circle disappearing = SUCCESS!

4. Now click **Project** → **Generate Code** (or press Alt+K)
5. Wait for code generation to complete
6. Check the console for: **"Code generated successfully"**

---

## ✅ Verification

After following these steps, you should see:

1. **Red circle is GONE** (🔴 → ✅)
2. NVIC shows no error indicator
3. Code generates without warnings
4. Console shows: "Code generated successfully"

---

## 🤔 Why These Specific Numbers?

### Priority 5 for USART2
- USART2 interrupt sends data using FreeRTOS queue
- FreeRTOS API can ONLY be called from interrupts with priority **5 or higher**
- Priority 5 = "normal" interrupt that can use FreeRTOS

### Priority 0 for TIM1
- TIM1 is your HAL timebase (system timing)
- Priority 0 = **highest priority** (most important)
- This interrupt should NEVER be delayed
- Cannot use FreeRTOS API (but doesn't need to)

---

## 📊 Priority System Explained

```
┌─────────────┬──────────────┬────────────────────┐
│ Priority    │ Type         │ Can use FreeRTOS?  │
├─────────────┼──────────────┼────────────────────┤
│ 0 (HIGHEST) │ Critical     │ ❌ NO              │
│ 1           │ Critical     │ ❌ NO              │
│ 2           │ Critical     │ ❌ NO              │
│ 3           │ Critical     │ ❌ NO              │
│ 4           │ Critical     │ ❌ NO              │
├─────────────┼──────────────┼────────────────────┤
│ 5           │ Normal       │ ✅ YES ← USART2    │
│ 6           │ Normal       │ ✅ YES             │
│ 7           │ Normal       │ ✅ YES             │
│ ...         │ Normal       │ ✅ YES             │
│ 15 (LOWEST) │ Low priority │ ✅ YES             │
└─────────────┴──────────────┴────────────────────┘
```

**Rule:** Lower number = Higher priority = Executes first

---

## 🐛 Still See Red Circle?

### Checklist:
- [ ] Did you **double-click** in the Preemption Priority cell (not single-click)?
- [ ] Did you type the number (**5** for USART2, **0** for TIM1)?
- [ ] Did you press **Enter** after typing?
- [ ] Did you check the **Enabled** checkbox for both interrupts?
- [ ] Did you enable "Generate IRQ handler" in **Code generation** tab?
- [ ] Did you **save** (Ctrl+S)?
- [ ] Is USART2 actually enabled in **Connectivity** → **USART2**?
- [ ] Is TIM1 selected as Timebase in **System Core** → **SYS**?

### Common Issues:

**Problem: Can't edit the priority cell**
- Try **double-clicking** instead of single-clicking
- Try clicking once, then pressing **F2** key
- Try clicking in the cell, then typing (without double-click)

**Problem: Value doesn't save**
- Make sure you pressed **Enter** after typing
- Try pressing **Tab** instead of Enter
- Try clicking in another cell after typing
- Save (Ctrl+S) immediately after entering values

**Problem: Don't see USART2 in the table**
- Go to **Connectivity** → **USART2**
- Make sure Mode is set to **Asynchronous**
- Make sure **USART2 global interrupt** is checked in NVIC Settings tab
- Go back to NVIC tab and look again

**Problem: Don't see TIM1 in the table**
- Go to **System Core** → **SYS**
- Check that Timebase Source is set to **TIM1** (not SysTick)
- If you selected a different timer (TIM6, TIM7), look for that one instead
- Go back to NVIC tab

**Problem: Red circle still there after setting values**
- Close the .ioc file (File → Close)
- Reopen it (double-click in Project Explorer)
- Go back to **System Core** → **NVIC**
- Check if your values are still there
- If values disappeared, try again and save immediately (Ctrl+S)

### Try This:
1. **Save your current work** (Ctrl+S)
2. **Close the .ioc file** (File → Close)
3. **Reopen the .ioc file** (double-click in Project Explorer)
4. Go to **System Core** → **NVIC** → **NVIC** tab
5. Check if priority values are set correctly:
   - USART2 = 5
   - TIM1 = 0
6. If not set, enter them again
7. **Press Enter** after each value
8. **Save immediately** (Ctrl+S)
9. Check if red circle disappears

---

## 🎯 Visual Example

### Before (RED ERROR):
```
NVIC  🔴
│
└─ NVIC tab
    │
    └─ USART2: Priority = ??? (not set)
    └─ TIM1: Priority = ??? (not set)
```

### After (FIXED):
```
NVIC  ✅
│
└─ NVIC tab
    │
    └─ USART2: Priority = 5 ✓
    └─ TIM1: Priority = 0 ✓
```

---

## 💡 Pro Tip

**Save your .ioc file often!**
- After every configuration change
- Before generating code
- CubeMX can be glitchy sometimes

**If priorities don't "stick":**
- Try typing the value and pressing Tab (instead of Enter)
- Try clicking elsewhere in the table after typing
- Try closing and reopening the .ioc file

---

## 📚 Related Issues

If you also see warnings about:
- **Timebase Source**: See `FREERTOS_CONFIGURATION.md` → Change SYS Timebase to TIM1
- **Stack size**: Increase task stack sizes to 512 words
- **Heap size**: Increase FreeRTOS heap to 15360 bytes

---

## ✅ Success!

When you see:
- ✅ No red circle on NVIC
- ✅ Code generates without warnings
- ✅ "Code generated successfully" message

**You're ready to continue with the project!**

Go back to: `STM32/README_STM32.md` → Step 5 (Generate Code)

---

**Need more help?** See the complete guide: `FREERTOS_CONFIGURATION.md`
