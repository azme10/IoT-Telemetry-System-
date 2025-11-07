# 🔴 STM32 Programming Guide for Beginners

## 📋 What You'll Do
1. Install STM32CubeIDE
2. Create a new project
3. Configure UART and FreeRTOS
4. Write the code
5. Upload to your STM32 board

---

## 📥 Step 1: Install STM32CubeIDE

### Download
1. Go to: https://www.st.com/en/development-tools/stm32cubeide.html
2. Click **"Get Software"**
3. You'll need to create a free account (just email)
4. Download for your OS (Windows/Linux/Mac)

### Install
- **Windows**: Run the `.exe` file, follow installer
- **Linux**: Extract and run the installer script
- **Mac**: Open `.dmg` and drag to Applications

### First Launch
1. Open STM32CubeIDE
2. Choose a workspace folder (e.g., `Documents/STM32_Projects`)
3. Click **Launch**

---

## 🆕 Step 2: Create New Project

### Option A: If you know your exact board model

1. Click **File** → **New** → **STM32 Project**
2. Wait for the target selection window to load
3. In **Board Selector** tab:
   - Type your board name (e.g., "NUCLEO-F446RE")
   - Click on your board in the list
4. Click **Next**
5. Enter Project Name: `STM32_Telemetry`
6. Click **Finish**
7. Click **Yes** when asked to initialize peripherals

### Option B: If you're not sure about your board

1. Click **File** → **New** → **STM32 Project**
2. Go to **MCU/MPU Selector** tab
3. In the search box, type your chip (e.g., "STM32F446RE")
4. Select your MCU from the list
5. Click **Next**
6. Enter Project Name: `STM32_Telemetry`
7. Click **Finish**
8. Click **Yes** when asked to initialize peripherals

---

## ⚙️ Step 3: Configure UART (CubeMX)

A `.ioc` file should open automatically. This is the graphical configuration tool.

**⚠️ IMPORTANT:** When configuring FreeRTOS later, you'll need to fix two critical settings:
1. Change HAL Timebase from SysTick to TIM1
2. Set correct NVIC interrupt priorities

**See detailed guide:** `Docs/FREERTOS_CONFIGURATION.md`

---

### 3.1: Enable UART

1. On the left panel, find **Connectivity**
2. Click on **USART2** (or UART2)
3. In the **Mode** dropdown, select: **Asynchronous**

### 3.2: Configure UART Settings

1. Click on the **Parameter Settings** tab (below the pinout view)
2. Set these values:
   - **Baud Rate**: `115200` Bits/s
   - **Word Length**: `8 Bits`
   - **Parity**: `None`
   - **Stop Bits**: `1`
   - **Data Direction**: `Transmit Only` (we only send data)

### 3.3: Enable UART Interrupt (Optional but good practice)

1. Click on **NVIC Settings** tab
2. Check the box for **USART2 global interrupt**

---

## 🔄 Step 4: Enable FreeRTOS

### 4.1: Activate FreeRTOS

1. On the left panel, find **Middleware**
2. Click on **FREERTOS**
3. Set **Interface** to: **CMSIS_V2**

### 4.1.1: Configure HAL Timebase (IMPORTANT!)

**⚠️ When using FreeRTOS, you MUST change the HAL timebase from SysTick to a timer!**

1. On the left panel, click **System Core** → **SYS**
2. In the **Timebase Source** dropdown, change from **SysTick** to **TIM1** (or TIM6/TIM7 if available)
3. This prevents conflicts between FreeRTOS and HAL timing

**Why this is important:**
- FreeRTOS uses SysTick for its own scheduling
- HAL also wants to use SysTick
- Using separate timer avoids timing issues and hard faults

### 4.2: Configure Default Task

1. Click on **Tasks and Queues** tab
2. You'll see a task called `defaultTask`:
   - Double-click on it
   - Change **Task Name** to: `SensorTask`
   - Set **Stack Size**: `512` (Words)
   - Set **Priority**: `osPriorityNormal`
   - Click **OK**

### 4.3: Add UART Task

1. Click **Add** button (below the tasks list)
2. Fill in:
   - **Task Name**: `UartTask`
   - **Priority**: `osPriorityNormal`
   - **Stack Size**: `512`
   - **Entry Function**: `StartUartTask`
   - **Code Generation Option**: `Default`
3. Click **OK**

### 4.4: Add Queue for Data Passing

1. Click on **Queues** tab (next to Tasks)
2. Click **Add** button
3. Fill in:
   - **Queue Name**: `sensorQueue`
   - **Queue Size**: `5` (items)
   - **Item Size**: `64` (bytes)
4. Click **OK**

### 4.5: Configure NVIC Priorities (Fix NVIC Red Warning)

**⚠️ Important: You'll see a red circle (🔴) on NVIC tab - this is the error you need to fix!**

**👉 Quick visual guide:** See `Docs/NVIC_QUICK_FIX.md` for step-by-step with pictures!

1. Go to **System Core** → **NVIC** on the left panel
2. You'll see a **red circle (🔴)** next to "NVIC" - this indicates configuration needed
3. In the center panel, click on the **NVIC** tab

**You'll see a table showing interrupt priorities. Here's exactly what you're looking at:**

The table has these columns:
- **Interrupt Name** (left column)
- **Enabled** (checkbox column)
- **Preemption Priority** (number column - THIS IS WHAT YOU NEED TO CHANGE)
- **Sub Priority** (number column)

4. **Find these interrupts in the table and set priorities:**

   **Important:** Look for the row that says **"USART2 global interrupt"**
   - Make sure the **Enabled** box is checked: ✓
   - Look at the **Preemption Priority** column
   - **Double-click** in that cell (or click once if already editable)
   - Type: **5**
   - Press **Enter**

   **Next:** Look for the row that says **"TIM1 update interrupt"** (or similar timebase interrupt)
   - Make sure the **Enabled** box is checked: ✓
   - Look at the **Preemption Priority** column
   - **Double-click** in that cell
   - Type: **0**
   - Press **Enter**

   **Note:** The Sub Priority column should already show **0** - leave it as is!

5. **Enable IRQ Handler Generation:**
   - Still in the NVIC configuration window, look for tabs at the top
   - Click on the **"Code generation"** tab
   - You'll see a list with checkboxes
   - Find and check these boxes:
     * ☑ **USART2 global interrupt**
     * ☑ **TIM1 update interrupt** (or your timebase timer)

6. **Verify the red circle is gone:**
   - After setting these values, look at the left panel
   - The red circle (🔴) next to NVIC should disappear
   - If it's still there, double-check your priority values

**After setting these, the red circle should disappear! ✅**

**Why these specific numbers:**
- **Priority 5 for USART2**: FreeRTOS requires priorities **5-15** for interrupts that use FreeRTOS API (like queues)
- **Priority 0 for TIM1**: Highest priority for critical system timing (cannot use FreeRTOS API, but doesn't need to)
- Wrong priorities cause system crashes (hard faults)!

---

## 🔨 Step 5: Generate Code

1. Press **Ctrl + S** (or Cmd + S on Mac) to save
2. Click **Project** → **Generate Code** (or press **Alt + K**)
3. **Check for warnings**: 
   - Should say "Code generated successfully"
   - No red errors about NVIC or timebase
4. Wait for code generation (about 10-30 seconds)
5. Click **Close** when done

---

## 💻 Step 6: Add Your Code

Now we'll add the actual sensor and communication logic.

### 6.1: Open main.c

1. In **Project Explorer** (left side), expand: `STM32_Telemetry → Core → Src`
2. Double-click **main.c**

### 6.2: Find USER CODE sections

Scroll through `main.c` and find sections marked:
```c
/* USER CODE BEGIN ... */
/* USER CODE END ... */
```

**IMPORTANT**: Only add code between these comments! Code outside will be deleted when you regenerate.

### 6.3: Add Includes (top of file)

Find `/* USER CODE BEGIN Includes */` and add:

```c
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* USER CODE END Includes */
```

### 6.4: Add Sensor Data Structure

Find `/* USER CODE BEGIN PD */` (Private defines) and add:

```c
/* USER CODE BEGIN PD */
typedef struct {
    float temperature;
    float pressure;
    float altitude;
} SensorData_t;
/* USER CODE END PD */
```

### 6.5: Declare the Queue Handle

Find `/* USER CODE BEGIN PV */` (Private variables) and add:

```c
/* USER CODE BEGIN PV */
extern osMessageQueueId_t sensorQueueHandle;
/* USER CODE END PV */
```

### 6.6: Implement SensorTask Function

Find the function `void StartSensorTask(void *argument)` 

Replace the code inside (between the USER CODE BEGIN/END):

```c
void StartSensorTask(void *argument)
{
  /* USER CODE BEGIN StartSensorTask */
  SensorData_t sensorData;
  
  // Initialize random seed
  srand(osKernelGetTickCount());
  
  /* Infinite loop */
  for(;;)
  {
    // Simulate sensor readings
    sensorData.temperature = 20.0f + (rand() % 100) / 10.0f;  // 20-30°C
    sensorData.pressure = 1000.0f + (rand() % 200) / 10.0f;   // 1000-1020 hPa
    sensorData.altitude = 100.0f + (rand() % 500) / 10.0f;    // 100-150 m
    
    // Send to queue
    osMessageQueuePut(sensorQueueHandle, &sensorData, 0, 0);
    
    // Wait 2 seconds before next reading
    osDelay(2000);
  }
  /* USER CODE END StartSensorTask */
}
```

### 6.7: Implement UartTask Function

Find the function `void StartUartTask(void *argument)` 

Replace the code inside:

```c
void StartUartTask(void *argument)
{
  /* USER CODE BEGIN StartUartTask */
  SensorData_t receivedData;
  char jsonBuffer[128];
  
  /* Infinite loop */
  for(;;)
  {
    // Wait for data from queue
    if(osMessageQueueGet(sensorQueueHandle, &receivedData, NULL, osWaitForever) == osOK)
    {
      // Format as JSON
      snprintf(jsonBuffer, sizeof(jsonBuffer), 
               "{\"temp\":%.1f,\"pres\":%.1f,\"alt\":%.1f}\n",
               receivedData.temperature,
               receivedData.pressure,
               receivedData.altitude);
      
      // Send via UART
      HAL_UART_Transmit(&huart2, (uint8_t*)jsonBuffer, strlen(jsonBuffer), HAL_MAX_DELAY);
    }
  }
  /* USER CODE END StartUartTask */
}
```

---

## 🔧 Step 7: Build the Project

1. Click the **hammer icon** (🔨) in toolbar, or press **Ctrl + B**
2. Wait for compilation (10-60 seconds depending on your PC)
3. Check the **Console** panel at the bottom:
   - ✅ Should say: `Build Finished. 0 errors, 0 warnings`
   - ❌ If errors appear, see troubleshooting below

---

## 📤 Step 8: Upload to STM32

### 8.1: Connect Your Board

1. Connect STM32 to computer via USB cable
2. Wait for drivers to install (Windows might take a minute)

### 8.2: Flash the Code

1. Click the **green arrow** (▶️) icon, or press **F11**
2. If prompted, select **STM32 Cortex-M C/C++ Application**
3. Click **OK**
4. Watch the console for upload progress
5. Should see: `Download verified successfully`

### 8.3: Verify it's Running

1. Click **Window** → **Show View** → **SWV** → **SWV ITM Data Console** (optional)
2. Or simply check: The LED on your STM32 board should blink/change
3. The code is now running!

---

## ✅ Quick Verification Test

Before connecting to ESP32, let's verify UART is working:

### Using STM32's Built-in USB-Serial (ST-Link)

1. Keep STM32 connected to computer
2. Open **Arduino IDE** or any Serial Monitor
3. Find the COM port:
   - **Windows**: Device Manager → Ports → "STLink Virtual COM Port"
   - **Linux**: Usually `/dev/ttyACM0`
4. Set baud rate to **115200**
5. You should see JSON data appearing every 2 seconds:
   ```json
   {"temp":25.3,"pres":1013.2,"alt":150.0}
   {"temp":26.1,"pres":1015.7,"alt":145.2}
   ```

---

## 🐛 Troubleshooting

### Error: "No ST-Link detected"
**Solution**: 
- Check USB cable is connected
- Try different USB port
- Install ST-Link drivers: https://www.st.com/en/development-tools/stsw-link009.html

### Error: "Target not found"
**Solution**:
- Press the RESET button on STM32
- Try again
- Check if another program is using ST-Link

### Build Error: "undefined reference to HAL_UART_Transmit"
**Solution**:
- Go back to .ioc file
- Make sure USART2 is enabled
- Regenerate code

### No JSON data in Serial Monitor
**Solution**:
- Check correct COM port selected
- Verify baud rate is 115200
- Press RESET button on STM32
- Check UART pins in .ioc file (should be PA2/PA3 for USART2)

---

## 📋 Full Code Reference

If you need to see the complete code files, check:
- `STM32/Core/Src/main.c` - Full implementation
- `STM32/Core/Inc/main.h` - Header file

---

## 🎉 Success!

Your STM32 is now:
- ✅ Generating simulated sensor data every 2 seconds
- ✅ Formatting data as JSON
- ✅ Sending via UART at 115200 baud
- ✅ Using FreeRTOS multitasking

**Next Step**: Program your ESP32!
**Go to**: `ESP32/README_ESP32.md`

---

## 📚 Understanding What You Built

### FreeRTOS Tasks
- **SensorTask**: Simulates sensors, runs every 2 seconds
- **UartTask**: Waits for data and sends it via UART

### Queue
- Safely passes data between tasks
- Size: 5 items (can hold 5 sensor readings)

### UART
- Serial communication protocol
- 115200 baud = 115200 bits per second
- TX pin sends data to ESP32

**You're doing great! Keep going! 🚀**
