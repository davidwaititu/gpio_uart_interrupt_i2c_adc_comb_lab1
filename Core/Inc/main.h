/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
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

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* Includes ------------------------------------------------------------------*/
#include "stm32l4xx_hal.h"
#include <stdbool.h>
#include <stdint.h>

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */

/* USER CODE END Includes */

/* Exported types ------------------------------------------------------------*/
/* USER CODE BEGIN ET */

/* USER CODE END ET */

/* Exported constants --------------------------------------------------------*/
/* USER CODE BEGIN EC */

/* USER CODE END EC */

/* Exported macro ------------------------------------------------------------*/
/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define UP_BTN_Pin GPIO_PIN_13
#define UP_BTN_GPIO_Port GPIOC
#define UP_BTN_EXTI_IRQn EXTI15_10_IRQn
#define RIGHT_BTN_Pin GPIO_PIN_1
#define RIGHT_BTN_GPIO_Port GPIOC
#define RIGHT_BTN_EXTI_IRQn EXTI1_IRQn
#define LEFT_BTN_Pin GPIO_PIN_0
#define LEFT_BTN_GPIO_Port GPIOB
#define LEFT_BTN_EXTI_IRQn EXTI0_IRQn
#define LED_2_Pin GPIO_PIN_7
#define LED_2_GPIO_Port GPIOC
#define DOWN_BTN_Pin GPIO_PIN_9
#define DOWN_BTN_GPIO_Port GPIOC
#define DOWN_BTN_EXTI_IRQn EXTI9_5_IRQn
#define LED_1_Pin GPIO_PIN_6
#define LED_1_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
