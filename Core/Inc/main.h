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
#include "stm32c0xx_hal.h"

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
/* USER CODE BEGIN EM */

/* USER CODE END EM */

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define Led_5_Pin GPIO_PIN_13
#define Led_5_GPIO_Port GPIOC
#define DIG_CTRL3_Pin GPIO_PIN_14
#define DIG_CTRL3_GPIO_Port GPIOC
#define DIG_CTRL0_Pin GPIO_PIN_15
#define DIG_CTRL0_GPIO_Port GPIOC
#define Button_0_Pin GPIO_PIN_13
#define Button_0_GPIO_Port GPIOB
#define Button_3_Pin GPIO_PIN_14
#define Button_3_GPIO_Port GPIOB
#define Button_2_Pin GPIO_PIN_15
#define Button_2_GPIO_Port GPIOB
#define Button_1_Pin GPIO_PIN_8
#define Button_1_GPIO_Port GPIOA
#define Led_0_Pin GPIO_PIN_9
#define Led_0_GPIO_Port GPIOA
#define Led_1_Pin GPIO_PIN_6
#define Led_1_GPIO_Port GPIOC
#define Led_2_Pin GPIO_PIN_7
#define Led_2_GPIO_Port GPIOC
#define Led_3_Pin GPIO_PIN_10
#define Led_3_GPIO_Port GPIOA
#define DIG_CTRL1_Pin GPIO_PIN_11
#define DIG_CTRL1_GPIO_Port GPIOA
#define DIG_CTRL2_Pin GPIO_PIN_12
#define DIG_CTRL2_GPIO_Port GPIOA
#define Led_7_Pin GPIO_PIN_3
#define Led_7_GPIO_Port GPIOB
#define Led_4_Pin GPIO_PIN_4
#define Led_4_GPIO_Port GPIOB
#define Led_6_Pin GPIO_PIN_9
#define Led_6_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
