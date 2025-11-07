# 📝 Adding Sensor Code to Your STM32 Project

## ✅ Success! Code Generated!

Your STM32CubeMX has generated the skeleton code. Now you need to **add the sensor simulation logic** to make it work!

---

## 🎯 What You'll Do

Copy specific code blocks from `main_reference.c` into your generated `main.c` file.

**Time Required:** 10 minutes  
**Difficulty:** Easy (just copy & paste in the right places!)

---

## 📂 Files You'll Edit

- **Your File:** `STM32/Core/Src/main.c` (the one CubeMX generated)
- **Reference:** `STM32/Core/Src/main_reference.c` (complete working example)

---

## 🚀 Step-by-Step Instructions

### Step 1: Add Includes

**📍 Location:** Find the `/* USER CODE BEGIN Includes */` section near the top

**📋 Copy this code:**
```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
```

**📸 It should look like:**
```c
/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* USER CODE END Includes */
```

---

### Step 2: Add Data Structure

**📍 Location:** Find `/* USER CODE BEGIN PTD */` (PTD = Private TypeDefs)

**📋 Copy this code:**
```c
typedef struct {
    float temperature;  // Temperature in Celsius
    float pressure;     // Pressure in hPa
    float altitude;     // Altitude in meters
} SensorData_t;
```

**📸 It should look like:**
```c
/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef struct {
    float temperature;  // Temperature in Celsius
    float pressure;     // Pressure in hPa
    float altitude;     // Altitude in meters
} SensorData_t;
/* USER CODE END PTD */
```

---

### Step 3: Add Timing Constant

**📍 Location:** Find `/* USER CODE BEGIN PD */` (PD = Private Defines)

**📋 Copy this code:**
```c
#define SENSOR_UPDATE_INTERVAL  2000  // 2 seconds
```

**📸 It should look like:**
```c
/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SENSOR_UPDATE_INTERVAL  2000  // 2 seconds
/* USER CODE END PD */
```

---

### Step 4: Add Random Number Generator

**📍 Location:** Find `/* USER CODE BEGIN 0 */` (near line 90-100)

**📋 Copy this code:**
```c
/**
 * @brief  Generates random float in range [min, max]
 * @param  min: Minimum value
 * @param  max: Maximum value
 * @retval Random float value
 */
float randomFloat(float min, float max) {
    float scale = rand() / (float) RAND_MAX;
    return min + scale * (max - min);
}
```

**📸 It should look like:**
```c
/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/**
 * @brief  Generates random float in range [min, max]
 * @param  min: Minimum value
 * @param  max: Maximum value
 * @retval Random float value
 */
float randomFloat(float min, float max) {
    float scale = rand() / (float) RAND_MAX;
    return min + scale * (max - min);
}

/* USER CODE END 0 */
```

---

### Step 5: Add Sensor Task Code

**📍 Location:** Find the `StartDefaultTask` function

You'll see this:
```c
void StartDefaultTask(void *argument)
{
  /* init code for USB_HOST */
  MX_USB_HOST_Init();
  /* USER CODE BEGIN 5 */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END 5 */
}
```

**📋 Replace the code INSIDE `/* USER CODE BEGIN 5 */` with:**
```c
  /* USER CODE BEGIN 5 */
  SensorData_t sensorData;
  uint32_t tickCount = 0;
  
  /* Infinite loop */
  for(;;)
  {
    tickCount++;
    
    // Simulate realistic sensor readings with some variation
    // Temperature: 20-30°C with slow changes
    sensorData.temperature = 25.0f + randomFloat(-5.0f, 5.0f);
    
    // Pressure: 990-1030 hPa (standard atmospheric pressure range)
    sensorData.pressure = 1013.25f + randomFloat(-20.0f, 20.0f);
    
    // Altitude: 0-500m (assuming ground level to low elevation)
    sensorData.altitude = 150.0f + randomFloat(-50.0f, 50.0f);
    
    // Send data to queue (non-blocking)
    if(osMessageQueuePut(sensorQueueHandle, &sensorData, 0, 0) != osOK)
    {
      // Queue full - this shouldn't happen with our configuration
      // but good to handle
      char errorMsg[] = "ERROR: Queue full!\r\n";
      HAL_UART_Transmit(&huart2, (uint8_t*)errorMsg, strlen(errorMsg), 100);
    }
    
    // Wait before next sensor reading
    osDelay(SENSOR_UPDATE_INTERVAL);
  }
  /* USER CODE END 5 */
```

⚠️ **IMPORTANT:** Keep the `MX_USB_HOST_Init();` line ABOVE the `/* USER CODE BEGIN 5 */` - don't delete it!

---

### Step 6: Add UART Task Code

**📍 Location:** Find the `StartUartTask` function

You'll see this:
```c
void StartUartTask(void *argument)
{
  /* USER CODE BEGIN StartUartTask */
  /* Infinite loop */
  for(;;)
  {
    osDelay(1);
  }
  /* USER CODE END StartUartTask */
}
```

**📋 Replace the code INSIDE `/* USER CODE BEGIN StartUartTask */` with:**
```c
  /* USER CODE BEGIN StartUartTask */
  SensorData_t receivedData;
  char jsonBuffer[128];
  osStatus_t status;
  
  /* Infinite loop */
  for(;;)
  {
    // Wait for data from queue (blocking, wait forever)
    status = osMessageQueueGet(sensorQueueHandle, &receivedData, NULL, osWaitForever);
    
    if(status == osOK)
    {
      // Format sensor data as JSON string
      // Format: {"temp":25.5,"pres":1013.2,"alt":150.0}
      int len = snprintf(jsonBuffer, sizeof(jsonBuffer), 
                        "{\"temp\":%.1f,\"pres\":%.1f,\"alt\":%.1f}\n",
                        receivedData.temperature,
                        receivedData.pressure,
                        receivedData.altitude);
      
      // Send JSON via UART to ESP32
      if(len > 0 && len < sizeof(jsonBuffer))
      {
        HAL_UART_Transmit(&huart2, (uint8_t*)jsonBuffer, len, HAL_MAX_DELAY);
      }
      else
      {
        // Buffer overflow protection
        char errorMsg[] = "ERROR: JSON buffer overflow!\r\n";
        HAL_UART_Transmit(&huart2, (uint8_t*)errorMsg, strlen(errorMsg), 100);
      }
    }
  }
  /* USER CODE END StartUartTask */
```

---

## ✅ Verification Checklist

After adding all the code, verify:

- [ ] ✅ Added 3 includes (`stdio.h`, `stdlib.h`, `string.h`)
- [ ] ✅ Added `SensorData_t` structure
- [ ] ✅ Added `SENSOR_UPDATE_INTERVAL` define
- [ ] ✅ Added `randomFloat()` function
- [ ] ✅ Added sensor simulation code in `StartDefaultTask`
- [ ] ✅ Added JSON formatting and UART code in `StartUartTask`

---

## 🎉 What This Code Does

### 1. **SensorTask (StartDefaultTask)**
- Runs every 2 seconds
- Generates random sensor values:
  - **Temperature:** 20-30°C
  - **Pressure:** 990-1030 hPa
  - **Altitude:** 100-200 meters
- Puts data into a queue

### 2. **UartTask (StartUartTask)**
- Waits for sensor data from queue
- Formats data as JSON: `{"temp":25.5,"pres":1013.2,"alt":150.0}`
- Sends JSON via UART to ESP32

### 3. **Data Flow**
```
SensorTask → Queue → UartTask → UART → ESP32
```

---

## 🔨 Next Steps After Adding Code

### 1. **Save the File** (Ctrl + S)

### 2. **Build the Project**
   - Click **Project → Build All** (or press Ctrl+B)
   - Wait for "Build Finished. 0 errors."

### 3. **Upload to STM32**
   - Click **Run → Debug** (or press F11)
   - Wait for upload to complete

### 4. **Test UART Output**
   - Open Serial Monitor (115200 baud)
   - You should see JSON data every 2 seconds!

---

## ⚠️ Common Mistakes

### ❌ **Don't Delete CubeMX Code!**
Only add code INSIDE the `/* USER CODE BEGIN */` and `/* USER CODE END */` blocks.

**Example of WRONG placement:**
```c
/* USER CODE END 0 */   ← Don't put code here!

int main(void)
{
```

**Example of CORRECT placement:**
```c
/* USER CODE BEGIN 0 */

float randomFloat(float min, float max) {
    // Your code here
}

/* USER CODE END 0 */
```

### ❌ **Don't Skip the Includes!**
Without `stdio.h`, `snprintf()` won't work!

---

## 🆘 Need Help?

**If you see build errors:**
1. Check you copied code in the RIGHT sections
2. Make sure you have ALL 6 code blocks added
3. Verify the includes at the top

**If UART doesn't output:**
1. Check UART is initialized (it should be from CubeMX)
2. Verify baud rate is 115200
3. Check TX pin connection

---

## 📚 What's Next?

After successfully building and uploading:

1. ✅ **Test STM32** - Open serial monitor, see JSON data
2. 🔌 **Program ESP32** - Follow `ESP32/README_ESP32.md`
3. 🌐 **Connect to Web Dashboard** - Access ESP32's IP address
4. 📊 **See Real-Time Graphs!** - Watch your telemetry data visualized!

---

**You're almost done! Just copy these 6 code blocks and you're ready to build! 🚀**
