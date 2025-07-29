/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.h
  * @brief          : Header for main.c file.
  *                   This file contains the common defines of the application.
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2025 STMicroelectronics.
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
#include "stm32f1xx_hal.h"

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
#define TEMP_SENSE_Pin GPIO_PIN_0
#define TEMP_SENSE_GPIO_Port GPIOA
#define CURR_SENSE_Pin GPIO_PIN_1
#define CURR_SENSE_GPIO_Port GPIOA
#define VOLTAGE_SENSE_Pin GPIO_PIN_2
#define VOLTAGE_SENSE_GPIO_Port GPIOA
#define KEY2_Pin GPIO_PIN_3
#define KEY2_GPIO_Port GPIOA
#define KEY2_EXTI_IRQn EXTI3_IRQn
#define CFG1_Pin GPIO_PIN_6
#define CFG1_GPIO_Port GPIOA
#define CFG2_Pin GPIO_PIN_7
#define CFG2_GPIO_Port GPIOA
#define CFG3_Pin GPIO_PIN_8
#define CFG3_GPIO_Port GPIOA
#define PG_Pin GPIO_PIN_9
#define PG_GPIO_Port GPIOA
#define VIB_SW_Pin GPIO_PIN_4
#define VIB_SW_GPIO_Port GPIOB
#define VIB_SW_EXTI_IRQn EXTI4_IRQn
#define KEY1_Pin GPIO_PIN_5
#define KEY1_GPIO_Port GPIOB
#define KEY1_EXTI_IRQn EXTI9_5_IRQn
#define SCL_OLED_Pin GPIO_PIN_6
#define SCL_OLED_GPIO_Port GPIOB
#define SDA_OLED_Pin GPIO_PIN_7
#define SDA_OLED_GPIO_Port GPIOB
#define PWM_HEAT_Pin GPIO_PIN_8
#define PWM_HEAT_GPIO_Port GPIOB

/* USER CODE BEGIN Private defines */
#define CFG_GPIO_Port GPIOA
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
