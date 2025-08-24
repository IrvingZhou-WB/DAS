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
#include "stm32g4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "acquire_sys.h"
#include "io_ctrl.h"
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
#define ROW2_Pin GPIO_PIN_6
#define ROW2_GPIO_Port GPIOC
#define ROW1_Pin GPIO_PIN_8
#define ROW1_GPIO_Port GPIOC
#define ROW0_Pin GPIO_PIN_8
#define ROW0_GPIO_Port GPIOA
#define COL2_Pin GPIO_PIN_12
#define COL2_GPIO_Port GPIOA
#define COL1_Pin GPIO_PIN_10
#define COL1_GPIO_Port GPIOC
#define COL0_Pin GPIO_PIN_12
#define COL0_GPIO_Port GPIOC
#define RSEL0_Pin GPIO_PIN_1
#define RSEL0_GPIO_Port GPIOD
#define RSEL1_Pin GPIO_PIN_3
#define RSEL1_GPIO_Port GPIOD
#define RSEL2_Pin GPIO_PIN_5
#define RSEL2_GPIO_Port GPIOD
#define RSEL3_Pin GPIO_PIN_6
#define RSEL3_GPIO_Port GPIOD

/* USER CODE BEGIN Private defines */
#define SCLK_Pin GPIO_PIN_14
#define SCLK_GPIO_Port GPIOB
#define DIN_Pin GPIO_PIN_15
#define DIN_GPIO_Port GPIOB
#define DOUT_Pin GPIO_PIN_15
#define DOUT_GPIO_Port GPIOA
#define RST_Pin GPIO_PIN_3
#define RST_GPIO_Port GPIOB
#define CS_Pin GPIO_PIN_4
#define CS_GPIO_Port GPIOB
#define DRDY_Pin GPIO_PIN_2
#define DRDY_GPIO_Port GPIOB
/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
