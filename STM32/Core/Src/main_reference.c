/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : STM32 Telemetry System - Sensor Simulator
  * @description    : Simulates temperature, pressure, and altitude sensors
  *                   Sends data via UART to ESP32 using FreeRTOS
  ******************************************************************************
  * This is a REFERENCE FILE showing the complete implementation.
  * You should add this code to the USER CODE sections of your generated main.c
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "cmsis_os.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */
typedef struct {
    float temperature;  // Temperature in Celsius
    float pressure;     // Pressure in hPa
    float altitude;     // Altitude in meters
} SensorData_t;
/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */
#define SENSOR_UPDATE_INTERVAL  2000  // 2 seconds
/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */
/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
UART_HandleTypeDef huart2;

/* Definitions for SensorTask */
osThreadId_t SensorTaskHandle;
const osThreadAttr_t SensorTask_attributes = {
  .name = "SensorTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Definitions for UartTask */
osThreadId_t UartTaskHandle;
const osThreadAttr_t UartTask_attributes = {
  .name = "UartTask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};

/* Definitions for sensorQueue */
osMessageQueueId_t sensorQueueHandle;
const osMessageQueueAttr_t sensorQueue_attributes = {
  .name = "sensorQueue"
};

/* USER CODE BEGIN PV */
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_USART2_UART_Init(void);
void StartSensorTask(void *argument);
void StartUartTask(void *argument);

/* USER CODE BEGIN PFP */
/* USER CODE END PFP */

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

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{
  /* USER CODE BEGIN 1 */
  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */
  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */
  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_USART2_UART_Init();

  /* USER CODE BEGIN 2 */
  // Initialize random seed with a unique value
  srand(HAL_GetTick());
  
  // Send startup message
  char startupMsg[] = "STM32 Telemetry System Starting...\r\n";
  HAL_UART_Transmit(&huart2, (uint8_t*)startupMsg, strlen(startupMsg), HAL_MAX_DELAY);
  
  /* USER CODE END 2 */

  /* Init scheduler */
  osKernelInitialize();

  /* USER CODE BEGIN RTOS_MUTEX */
  /* USER CODE END RTOS_MUTEX */

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* USER CODE END RTOS_TIMERS */

  /* Create the queue(s) */
  /* creation of sensorQueue */
  sensorQueueHandle = osMessageQueueNew (5, sizeof(SensorData_t), &sensorQueue_attributes);

  /* USER CODE BEGIN RTOS_QUEUES */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of SensorTask */
  SensorTaskHandle = osThreadNew(StartSensorTask, NULL, &SensorTask_attributes);

  /* creation of UartTask */
  UartTaskHandle = osThreadNew(StartUartTask, NULL, &UartTask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* USER CODE END RTOS_EVENTS */

  /* Start scheduler */
  osKernelStart();

  /* We should never get here as control is now taken by the scheduler */
  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  // This function is auto-generated by CubeMX
  // Keep the generated code here
}

/**
  * @brief USART2 Initialization Function
  * @param None
  * @retval None
  */
static void MX_USART2_UART_Init(void)
{
  /* USER CODE BEGIN USART2_Init 0 */
  /* USER CODE END USART2_Init 0 */

  /* USER CODE BEGIN USART2_Init 1 */
  /* USER CODE END USART2_Init 1 */
  
  huart2.Instance = USART2;
  huart2.Init.BaudRate = 115200;
  huart2.Init.WordLength = UART_WORDLENGTH_8B;
  huart2.Init.StopBits = UART_STOPBITS_1;
  huart2.Init.Parity = UART_PARITY_NONE;
  huart2.Init.Mode = UART_MODE_TX_RX;
  huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart2.Init.OverSampling = UART_OVERSAMPLING_16;
  
  if (HAL_UART_Init(&huart2) != HAL_OK)
  {
    Error_Handler();
  }
  
  /* USER CODE BEGIN USART2_Init 2 */
  /* USER CODE END USART2_Init 2 */
}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();
}

/* USER CODE BEGIN 4 */

/**
  * @brief  Function implementing the SensorTask thread.
  * @detail Simulates sensor readings and sends to queue
  * @param  argument: Not used
  * @retval None
  */
void StartSensorTask(void *argument)
{
  /* USER CODE BEGIN StartSensorTask */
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
  /* USER CODE END StartSensorTask */
}

/**
  * @brief  Function implementing the UartTask thread.
  * @detail Receives sensor data from queue and transmits via UART
  * @param  argument: Not used
  * @retval None
  */
void StartUartTask(void *argument)
{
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
}

/* USER CODE END 4 */

/**
  * @brief  Period elapsed callback in non blocking mode
  * @note   This function is called  when TIM1 interrupt took place, inside
  * HAL_TIM_IRQHandler(). It makes a direct call to HAL_IncTick() to increment
  * a global variable "uwTick" used as application time base.
  * @param  htim : TIM handle
  * @retval None
  */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  /* USER CODE BEGIN Callback 0 */
  /* USER CODE END Callback 0 */
  if (htim->Instance == TIM1) {
    HAL_IncTick();
  }
  /* USER CODE BEGIN Callback 1 */
  /* USER CODE END Callback 1 */
}

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
    // Blink LED or send error message
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef  USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
