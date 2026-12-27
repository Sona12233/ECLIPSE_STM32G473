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
#include "stm32g4xx_hal.h"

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

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

/* Exported functions prototypes ---------------------------------------------*/
void Error_Handler(void);

/* USER CODE BEGIN EFP */

/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define RELAY_SPI4_SCK_Pin GPIO_PIN_2
#define RELAY_SPI4_SCK_GPIO_Port GPIOE
#define RELAY_RST_Pin GPIO_PIN_3
#define RELAY_RST_GPIO_Port GPIOE
#define RELAY_NCS_Pin GPIO_PIN_4
#define RELAY_NCS_GPIO_Port GPIOE
#define RELAY_SPI4_MOSI_Pin GPIO_PIN_6
#define RELAY_SPI4_MOSI_GPIO_Port GPIOE
#define BT1_Pin GPIO_PIN_0
#define BT1_GPIO_Port GPIOC
#define BT2_Pin GPIO_PIN_1
#define BT2_GPIO_Port GPIOC
#define BT3_Pin GPIO_PIN_2
#define BT3_GPIO_Port GPIOC
#define BT4_Pin GPIO_PIN_3
#define BT4_GPIO_Port GPIOC
#define BT5_Pin GPIO_PIN_2
#define BT5_GPIO_Port GPIOF
#define BT6_Pin GPIO_PIN_0
#define BT6_GPIO_Port GPIOA
#define BT7_Pin GPIO_PIN_1
#define BT7_GPIO_Port GPIOA
#define BT8_Pin GPIO_PIN_2
#define BT8_GPIO_Port GPIOA
#define BT9_Pin GPIO_PIN_3
#define BT9_GPIO_Port GPIOA
#define BT10_Pin GPIO_PIN_4
#define BT10_GPIO_Port GPIOA
#define BT11_Pin GPIO_PIN_5
#define BT11_GPIO_Port GPIOA
#define BT12_Pin GPIO_PIN_6
#define BT12_GPIO_Port GPIOA
#define B_MINUS_Pin GPIO_PIN_7
#define B_MINUS_GPIO_Port GPIOA
#define OK_Pin GPIO_PIN_4
#define OK_GPIO_Port GPIOC
#define B_PLUS_Pin GPIO_PIN_5
#define B_PLUS_GPIO_Port GPIOC
#define BILL_Pin GPIO_PIN_9
#define BILL_GPIO_Port GPIOE
#define BILL_EXTI_IRQn EXTI9_5_IRQn
#define COIN_Pin GPIO_PIN_10
#define COIN_GPIO_Port GPIOE
#define COIN_EXTI_IRQn EXTI15_10_IRQn
#define CASHLESS_Pin GPIO_PIN_11
#define CASHLESS_GPIO_Port GPIOE
#define CASHLESS_EXTI_IRQn EXTI15_10_IRQn
#define SENSE_Pin GPIO_PIN_15
#define SENSE_GPIO_Port GPIOE
#define SENSE_EXTI_IRQn EXTI15_10_IRQn
#define R1_Pin GPIO_PIN_0
#define R1_GPIO_Port GPIOD
#define G1_Pin GPIO_PIN_1
#define G1_GPIO_Port GPIOD
#define B1_Pin GPIO_PIN_2
#define B1_GPIO_Port GPIOD
#define R2_Pin GPIO_PIN_3
#define R2_GPIO_Port GPIOD
#define G2_Pin GPIO_PIN_4
#define G2_GPIO_Port GPIOD
#define B2_Pin GPIO_PIN_7
#define B2_GPIO_Port GPIOD
#define E_Pin GPIO_PIN_3
#define E_GPIO_Port GPIOB
#define B_Pin GPIO_PIN_4
#define B_GPIO_Port GPIOB
#define A_Pin GPIO_PIN_5
#define A_GPIO_Port GPIOB
#define D_Pin GPIO_PIN_6
#define D_GPIO_Port GPIOB
#define C_Pin GPIO_PIN_7
#define C_GPIO_Port GPIOB
#define LAT_Pin GPIO_PIN_9
#define LAT_GPIO_Port GPIOB
#define OE_Pin GPIO_PIN_1
#define OE_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
