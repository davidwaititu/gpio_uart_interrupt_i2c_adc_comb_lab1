/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "stm32l4xx_hal.h"
#include "stm32l4xx_hal_gpio.h"
#include <stdio.h>
#include "stts22h_driver.h"
#include <stdbool.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

#define BLINK_DELAY     200u
#define DEBOUNCE_MS      50u

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
ADC_HandleTypeDef hadc1;

I2C_HandleTypeDef hi2c1;

UART_HandleTypeDef huart2;






/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART2_UART_Init(void);
void delay(int delay_time);
void blink_led1();
void read_temperature();
STTS22H_Status stts22h_configure(STTS22H_Mode mode);
STTS22H_Status stts22h_trigger_oneshot(void);
STTS22H_Status stts22h_read_temp(int16_t *temp_centidegree);
void print_POTI_voltage_values();
// void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin);
/* USER CODE BEGIN PFP */
volatile uint32_t led1_toggles= 0;
volatile uint32_t led2_toggles = 0;


int16_t temp_centidegree = 0;
bool print_temperature_flag = false;
bool print_poti_values_flag = false;


// Variables to track time without blocking
// Track time for the interrupt flashes
  uint32_t last_flash_tick_1 = 0;
  uint32_t last_flash_tick_2 = 0;

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/


/* USER CODE BEGIN 0 */

void HAL_GPIO_EXTI_Callback(uint16_t GPIO_Pin)
{
  /* Prevent unused argument(s) compilation warning */
  // UNUSED(GPIO_Pin);

  // printf("Interrupt received from pin %d\r\n", GPIO_Pin);

  static uint32_t last_up   = 0;
  static uint32_t last_down = 0;
  uint32_t now = HAL_GetTick();

  switch(GPIO_Pin){
    case RIGHT_BTN_Pin:
      if (now - last_up >= DEBOUNCE_MS) {
        for(int i=0; i<4; i++){
          HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, GPIO_PIN_SET);
          delay(100);
          HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, GPIO_PIN_RESET);
          delay(100);
        }

        last_up = now; // Update the last press time
      }
      break;
    case LEFT_BTN_Pin:
      if (now - last_down >= DEBOUNCE_MS) {
        led1_toggles = 8;
        last_down = now; //
      }
    
      break;
      case UP_BTN_Pin:
      print_temperature_flag = true;
       break;
case DOWN_BTN_Pin:
      print_poti_values_flag = true;
       break;

      default:
      break;

  }

  /* NOTE: This function should not be modified, when the callback is needed,
           the HAL_GPIO_EXTI_Callback could be implemented in the user file
   */
}

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER GENERATED CODE 5 */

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
  MX_ADC1_Init();
  MX_I2C1_Init();
  MX_USART2_UART_Init();


/* USER CODE BEGIN 2 */
  printf("UART Initialization Complete!\r\n");
  printf("Starting the main loop...\r\n");


  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    
    uint32_t now = HAL_GetTick();
 
    // Brink LED1 4 times if the left button was pressed
    if(led1_toggles > 0) {
      if(now - last_flash_tick_1 >= BLINK_DELAY) {
        HAL_GPIO_TogglePin(LED_1_GPIO_Port, LED_1_Pin);
        led1_toggles--;
        last_flash_tick_1 = now; // Update the last flash time
        
      }
    }
// continuously blink led1 if no button is pressed
    else{
      blink_led1();
    }

    if (print_temperature_flag) {
      read_temperature();
      print_temperature_flag = false; // Reset the flag after printing
    }

    if (print_poti_values_flag) {
      print_POTI_voltage_values();
      print_poti_values_flag = false; // Reset the flag after printing
    }
}
/* USER CODE END WHILE */
  /* USER CODE END 2 */


}


/**
  * @brief System Clock Configuration
  * @retval None
  */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
  */
  if (HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the RCC Oscillators according to the specified parameters
  * in the RCC_OscInitTypeDef structure.
  */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_MSI;
  RCC_OscInitStruct.MSIState = RCC_MSI_ON;
  RCC_OscInitStruct.MSICalibrationValue = 0;
  RCC_OscInitStruct.MSIClockRange = RCC_MSIRANGE_6;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_NONE;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
  */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_MSI;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_0) != HAL_OK)
  {
    Error_Handler();
  }
}

/**
  * @brief ADC1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_ADC1_Init(void)
{

  /* USER CODE BEGIN ADC1_Init 0 */

  /* USER CODE END ADC1_Init 0 */

  ADC_MultiModeTypeDef multimode = {0};
  ADC_ChannelConfTypeDef sConfig = {0};

  /* USER CODE BEGIN ADC1_Init 1 */

  /* USER CODE END ADC1_Init 1 */

  /** Common config
  */
  hadc1.Instance = ADC1;
  hadc1.Init.ClockPrescaler = ADC_CLOCK_ASYNC_DIV1;
  hadc1.Init.Resolution = ADC_RESOLUTION_12B;
  hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
  hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
  hadc1.Init.EOCSelection = ADC_EOC_SINGLE_CONV;
  hadc1.Init.LowPowerAutoWait = DISABLE;
  hadc1.Init.ContinuousConvMode = DISABLE;
  hadc1.Init.NbrOfConversion = 1;
  hadc1.Init.DiscontinuousConvMode = DISABLE;
  hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
  hadc1.Init.ExternalTrigConvEdge = ADC_EXTERNALTRIGCONVEDGE_NONE;
  hadc1.Init.DMAContinuousRequests = DISABLE;
  hadc1.Init.Overrun = ADC_OVR_DATA_PRESERVED;
  hadc1.Init.OversamplingMode = DISABLE;
  if (HAL_ADC_Init(&hadc1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure the ADC multi-mode
  */
  multimode.Mode = ADC_MODE_INDEPENDENT;
  if (HAL_ADCEx_MultiModeConfigChannel(&hadc1, &multimode) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Regular Channel
  */
  sConfig.Channel = ADC_CHANNEL_9;
  sConfig.Rank = ADC_REGULAR_RANK_1;
  sConfig.SamplingTime = ADC_SAMPLETIME_12CYCLES_5;
  sConfig.SingleDiff = ADC_SINGLE_ENDED;
  sConfig.OffsetNumber = ADC_OFFSET_NONE;
  sConfig.Offset = 0;
  if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN ADC1_Init 2 */

  /* USER CODE END ADC1_Init 2 */

}

/**
  * @brief I2C1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_I2C1_Init(void)
{

  /* USER CODE BEGIN I2C1_Init 0 */

  /* USER CODE END I2C1_Init 0 */

  /* USER CODE BEGIN I2C1_Init 1 */

  /* USER CODE END I2C1_Init 1 */
  hi2c1.Instance = I2C1;
  hi2c1.Init.Timing = 0x00100D14;
  hi2c1.Init.OwnAddress1 = 0;
  hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
  hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
  hi2c1.Init.OwnAddress2 = 0;
  hi2c1.Init.OwnAddress2Masks = I2C_OA2_NOMASK;
  hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
  hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
  if (HAL_I2C_Init(&hi2c1) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Analogue filter
  */
  if (HAL_I2CEx_ConfigAnalogFilter(&hi2c1, I2C_ANALOGFILTER_ENABLE) != HAL_OK)
  {
    Error_Handler();
  }

  /** Configure Digital filter
  */
  if (HAL_I2CEx_ConfigDigitalFilter(&hi2c1, 0) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN I2C1_Init 2 */

  /* USER CODE END I2C1_Init 2 */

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
  huart2.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart2.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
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
  GPIO_InitTypeDef GPIO_InitStruct = {0};
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOC_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_2_GPIO_Port, LED_2_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pin Output Level */
  HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, GPIO_PIN_RESET);

  /*Configure GPIO pins : UP_BTN_Pin RIGHT_BTN_Pin DOWN_BTN_Pin */
  GPIO_InitStruct.Pin = UP_BTN_Pin|RIGHT_BTN_Pin|DOWN_BTN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(GPIOC, &GPIO_InitStruct);

  /*Configure GPIO pin : LEFT_BTN_Pin */
  GPIO_InitStruct.Pin = LEFT_BTN_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_IT_FALLING;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  HAL_GPIO_Init(LEFT_BTN_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LED_2_Pin */
  GPIO_InitStruct.Pin = LED_2_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_2_GPIO_Port, &GPIO_InitStruct);

  /*Configure GPIO pin : LED_1_Pin */
  GPIO_InitStruct.Pin = LED_1_Pin;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(LED_1_GPIO_Port, &GPIO_InitStruct);

  /* EXTI interrupt init*/
  HAL_NVIC_SetPriority(EXTI0_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI0_IRQn);

  HAL_NVIC_SetPriority(EXTI1_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI1_IRQn);

  HAL_NVIC_SetPriority(EXTI9_5_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI9_5_IRQn);

    HAL_NVIC_SetPriority(EXTI15_10_IRQn, 0, 0);
  HAL_NVIC_EnableIRQ(EXTI15_10_IRQn);

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
  
}

/* USER CODE BEGIN 4 */

// void delay function busy function
void delay(int delay_time)
{
 for(int i= 0; i<delay_time; i++)
 {
   for(volatile int j=0; j<1000; j++);
 }
 }

/* USER CODE END 4 */


/* USER CODE BEGIN 5 */
void blink_led1(void) {
  // Static variables remember their values across function calls
  static uint32_t last_led1_tick = 0;
  static bool led1_is_on = false;
  
  uint32_t now = HAL_GetTick();

  if (led1_is_on) {
    // If it's on, wait 1500ms before turning it off
    if (now - last_led1_tick >= 1500) {
      HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, GPIO_PIN_RESET);
      led1_is_on = false;
      last_led1_tick = now; // Reset the timer
    }
  } else {
    // If it's off, wait 1000ms before turning it on
    if (now - last_led1_tick >= 1000) {
      HAL_GPIO_WritePin(LED_1_GPIO_Port, LED_1_Pin, GPIO_PIN_SET);
      led1_is_on = true;
      last_led1_tick = now; // Reset the timer
    }
  }
}
/* USER CODE END 5 */




/* USER CODE BEGIN 6 */
int _write(int file, char *ptr, int len)
{
  // void(file); // To avoid unused parameter warning
 HAL_UART_Transmit(&huart2, (uint8_t*)ptr, len, HAL_MAX_DELAY);
 return len;
  
}

/* USER CODE END 6 */


/* USER CODE BEGIN 7 */
void read_temperature() {
/* USER GENERATED CODE 9 */
  // step 1 configure to to one shot mode
  // step 2 trigger measurement
  // step 3 read temperature value
  // step 4 print temperature value
  // do all steps here  dont rely on extern files other driver.h

  stts22h_configure(STTS22H_MODE_ONE_SHOT);
  // printf("Sensor configured to one shot mode\r\n");
  stts22h_trigger_oneshot();
  // printf("One shot measurement triggered\r\n");
  stts22h_read_temp(&temp_centidegree);

  // split temp_centidegree into integer and decimal parts
  int temp_int = temp_centidegree / 100;
  int temp_dec = temp_centidegree % 100; // get the last two digits
  
  printf("Temperature: %d.%02d °C\r\n", temp_int, temp_dec);



}

/* USER CODE END 7 */


/* USER CODE BEGIN 8 */
STTS22H_Status stts22h_configure(STTS22H_Mode mode) {

 
  //  Read current "CTRL" register:
  uint8_t reg_ctrl = 0;

  if(HAL_I2C_Mem_Read(
    &hi2c1, 
    STTS22H_I2C_ADDR_7B << 1, 
    STTS22H_REG_CTRL, 
    I2C_MEMADD_SIZE_8BIT, 
    &reg_ctrl, 
    1, 
    20) != HAL_OK) {
    return STTS22H_ERROR;
  }

  // === Step 1: Power-down the sensor ===

  // The datasheet reads:
  //   Before changing the operating mode or ODR frequency, the user has to power down the device by writing 0 to
  //   both the FREERUN and LOW_ODR_START bits.

  //  Set FREERUN to 0:
  reg_ctrl &= ~(0x1 << 2 ); // `

  //  Set LOW_ODR_START to 0:
  reg_ctrl &= ~(0x1 << 7);

  //  Write the new CTRL register value to sensor to apply it:
  if (HAL_I2C_Mem_Write(
    &hi2c1, 
    STTS22H_I2C_ADDR_7B << 1,
     STTS22H_REG_CTRL, 
     I2C_MEMADD_SIZE_8BIT, 
     &reg_ctrl, 
     1, 20) != HAL_OK) {
    return STTS22H_ERROR;
  }



  // === Step 2: Configure the Sensor ===

  // We will use Low-ODR mode for this lab, 

  // LOW_ODR_START: If the low-odr (1Hz) mode was requested, the LOW_ODR_START bit
  // must be set to 1. Otherwise it should be set to 0.
  if (mode == STTS22H_MODE_LOW_ODR_1HZ) {
    //  Set LOW_ODR_START bit to 1:
    reg_ctrl |= (0x1 << 7);
  } else {
    //  Set LOW_ODR_START bit to 0:
    reg_ctrl &= ~(0x1 << 7);
  }

  
  // Always set BDU to 1 and IF_ADD_INC to 1:
  // These are settings that control how the communication interface works.
  // Have a look at the datasheet if you are interested.
  reg_ctrl |= (0x1 << 6);
  reg_ctrl |= (0x1 << 3);

  //  Write to sensor to apply:
  if (HAL_I2C_Mem_Write(
    &hi2c1, 
    STTS22H_I2C_ADDR_7B << 1, 
    STTS22H_REG_CTRL, 
    I2C_MEMADD_SIZE_8BIT, 
    &reg_ctrl, 
    1, 
    20) != HAL_OK) {
    return STTS22H_ERROR;
  }

  return STTS22H_OK;
}
/* USER CODE END 8 */

/* USER CODE BEGIN 9 */
STTS22H_Status stts22h_trigger_oneshot(void) {
/* USER GENERATED CODE 11 */
  //  Read current "CTRL" register:
  uint8_t reg_ctrl = 0;
  if(HAL_I2C_Mem_Read(&hi2c1, STTS22H_I2C_ADDR_7B << 1, STTS22H_REG_CTRL, I2C_MEMADD_SIZE_8BIT, &reg_ctrl, 1, HAL_MAX_DELAY) != HAL_OK) {
    return STTS22H_ERROR;
  }


  // Set "ONESHOT" bit to 1:
  reg_ctrl |= (0x1 << 0);

  //  Write new CTRL register value to sensor to apply it:
    if(HAL_I2C_Mem_Write(
      &hi2c1, 
      STTS22H_I2C_ADDR_7B << 1, 
      STTS22H_REG_CTRL, 
      I2C_MEMADD_SIZE_8BIT, 
      &reg_ctrl, 
      1, 
      HAL_MAX_DELAY) != HAL_OK) {
      return STTS22H_ERROR;
    }

  return STTS22H_OK;
}
/* USER CODE END 9 */

/* USER CODE BEGIN 10 */
STTS22H_Status stts22h_read_temp(int16_t *temp_centidegree) { // we cannot return temp hence use a pointer to store the retrieved temperature value in the variable provided by the caller.

// Read "TEMP_H_OUT and TEMP_L_OUT" register:
  uint8_t temp_out[2] = {0};

  //  Construct temp_centidegree from TEMP_H_OUT and TEMP_L_OUT registers:
  *temp_centidegree = 0;
  
  if(HAL_I2C_Mem_Read(
    &hi2c1, 
    STTS22H_I2C_ADDR_7B << 1, 
    STTS22H_REG_TEMP_L_OUT, 
    I2C_MEMADD_SIZE_8BIT, 
    temp_out, 
    2, 
    HAL_MAX_DELAY) != HAL_OK) {
    return STTS22H_ERROR;
  }

  *temp_centidegree = (int16_t)((temp_out[1] << 8) | temp_out[0]);

  return STTS22H_OK;
}
/* USER CODE END 10 */

/* USER CODE BEGIN 11 */
void print_POTI_voltage_values(){
  // Start ADC conversion
  HAL_ADC_Start(&hadc1);

  // Wait for conversion to complete
  if (HAL_ADC_PollForConversion(&hadc1, HAL_MAX_DELAY) == HAL_OK) {
    // Get the converted value
    uint32_t adc_value = HAL_ADC_GetValue(&hadc1);
    // Convert ADC value to voltage (a 3.3V reference and 12-bit resolution)
    float voltage = (float)adc_value * 3.3 / 4095.0;

    // split voltage into integer and decimal parts
    int voltage_int = (int)voltage;
    int voltage_dec = (int)((voltage - voltage_int) * 100); // get two decimal places

    // combine integer and decimal parts into a single integer for printing
    printf("POTI Voltage: %d.%02d V\r\n", voltage_int, voltage_dec);
  } else {
    printf("ADC conversion failed\r\n");
  }

}

/* USER CODE END 11 */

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
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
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
