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
#include "stm32f4xx_hal.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <stdarg.h>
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
void mPrintf(const char* fmt, ...);
/* USER CODE END EFP */

/* Private defines -----------------------------------------------------------*/
#define DIR2_Pin GPIO_PIN_2
#define DIR2_GPIO_Port GPIOE
#define ENA2_Pin GPIO_PIN_3
#define ENA2_GPIO_Port GPIOE
#define DIR3_Pin GPIO_PIN_4
#define DIR3_GPIO_Port GPIOE
#define ENA3_Pin GPIO_PIN_5
#define ENA3_GPIO_Port GPIOE
#define DIR4_Pin GPIO_PIN_6
#define DIR4_GPIO_Port GPIOE
#define MOTOR_DIR1_Pin GPIO_PIN_0
#define MOTOR_DIR1_GPIO_Port GPIOF
#define MOTOR_BRAKE1_Pin GPIO_PIN_1
#define MOTOR_BRAKE1_GPIO_Port GPIOF
#define MOTOR_DIR2_Pin GPIO_PIN_2
#define MOTOR_DIR2_GPIO_Port GPIOF
#define MOTOR_BRAKE2_Pin GPIO_PIN_3
#define MOTOR_BRAKE2_GPIO_Port GPIOF
#define MOTOR_DIR3_Pin GPIO_PIN_4
#define MOTOR_DIR3_GPIO_Port GPIOF
#define MOTOR_BRAKE3_Pin GPIO_PIN_5
#define MOTOR_BRAKE3_GPIO_Port GPIOF
#define MOTOR_DIR4_Pin GPIO_PIN_6
#define MOTOR_DIR4_GPIO_Port GPIOF
#define MOTOR_BRAKE4_Pin GPIO_PIN_7
#define MOTOR_BRAKE4_GPIO_Port GPIOF
#define ALM1_Pin GPIO_PIN_0
#define ALM1_GPIO_Port GPIOC
#define ALM2_Pin GPIO_PIN_1
#define ALM2_GPIO_Port GPIOC
#define ALM3_Pin GPIO_PIN_2
#define ALM3_GPIO_Port GPIOC
#define ALM4_Pin GPIO_PIN_3
#define ALM4_GPIO_Port GPIOC
#define MOTOR_PWM2_Pin GPIO_PIN_1
#define MOTOR_PWM2_GPIO_Port GPIOA
#define MOTOR_PWM1_Pin GPIO_PIN_5
#define MOTOR_PWM1_GPIO_Port GPIOA
#define ENA4_Pin GPIO_PIN_7
#define ENA4_GPIO_Port GPIOE
#define PUL1_Pin GPIO_PIN_9
#define PUL1_GPIO_Port GPIOE
#define PUL2_Pin GPIO_PIN_11
#define PUL2_GPIO_Port GPIOE
#define PUL3_Pin GPIO_PIN_12
#define PUL3_GPIO_Port GPIOE
#define PUL4_Pin GPIO_PIN_13
#define PUL4_GPIO_Port GPIOE
#define MOTOR_PWM3_Pin GPIO_PIN_10
#define MOTOR_PWM3_GPIO_Port GPIOB
#define MOTOR_PWM4_Pin GPIO_PIN_11
#define MOTOR_PWM4_GPIO_Port GPIOB
#define HB4_Pin GPIO_PIN_8
#define HB4_GPIO_Port GPIOD
#define EB1__Pin GPIO_PIN_9
#define EB1__GPIO_Port GPIOD
#define EB2__Pin GPIO_PIN_10
#define EB2__GPIO_Port GPIOD
#define EB3__Pin GPIO_PIN_11
#define EB3__GPIO_Port GPIOD
#define EB4__Pin GPIO_PIN_12
#define EB4__GPIO_Port GPIOD
#define LIMIT_SW1_Pin GPIO_PIN_5
#define LIMIT_SW1_GPIO_Port GPIOG
#define LIMIT_SW2_Pin GPIO_PIN_6
#define LIMIT_SW2_GPIO_Port GPIOG
#define LIMIT_SW3_Pin GPIO_PIN_7
#define LIMIT_SW3_GPIO_Port GPIOG
#define LIMIT_SW4_Pin GPIO_PIN_8
#define LIMIT_SW4_GPIO_Port GPIOG
#define HA1_Pin GPIO_PIN_0
#define HA1_GPIO_Port GPIOD
#define HA1_EXTI_IRQn EXTI0_IRQn
#define HA2_Pin GPIO_PIN_1
#define HA2_GPIO_Port GPIOD
#define HA2_EXTI_IRQn EXTI1_IRQn
#define HA3_Pin GPIO_PIN_3
#define HA3_GPIO_Port GPIOD
#define HA3_EXTI_IRQn EXTI3_IRQn
#define HA4_Pin GPIO_PIN_4
#define HA4_GPIO_Port GPIOD
#define HB2_Pin GPIO_PIN_6
#define HB2_GPIO_Port GPIOD
#define HB3_Pin GPIO_PIN_7
#define HB3_GPIO_Port GPIOD
#define EA1__Pin GPIO_PIN_9
#define EA1__GPIO_Port GPIOG
#define EA1__EXTI_IRQn EXTI9_5_IRQn
#define EA2__Pin GPIO_PIN_10
#define EA2__GPIO_Port GPIOG
#define EA3__Pin GPIO_PIN_11
#define EA3__GPIO_Port GPIOG
#define DIR1_Pin GPIO_PIN_0
#define DIR1_GPIO_Port GPIOE
#define ENA1_Pin GPIO_PIN_1
#define ENA1_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
