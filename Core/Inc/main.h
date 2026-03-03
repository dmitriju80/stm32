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
#define Upr2_1_Pin GPIO_PIN_2
#define Upr2_1_GPIO_Port GPIOE
#define Upr2_2_Pin GPIO_PIN_3
#define Upr2_2_GPIO_Port GPIOE
#define Upr3_1_Pin GPIO_PIN_4
#define Upr3_1_GPIO_Port GPIOE
#define Upr3_2_Pin GPIO_PIN_5
#define Upr3_2_GPIO_Port GPIOE
#define Upr4_1_Pin GPIO_PIN_6
#define Upr4_1_GPIO_Port GPIOE
#define Test_Pin GPIO_PIN_0
#define Test_GPIO_Port GPIOC
#define LINE2_OUT_U4_Pin GPIO_PIN_0
#define LINE2_OUT_U4_GPIO_Port GPIOA
#define LINE2_INP_U4_TIM5_CH2_Pin GPIO_PIN_1
#define LINE2_INP_U4_TIM5_CH2_GPIO_Port GPIOA
#define AdcReserveControl_Pin GPIO_PIN_2
#define AdcReserveControl_GPIO_Port GPIOA
#define AdcMainControl_Pin GPIO_PIN_3
#define AdcMainControl_GPIO_Port GPIOA
#define KVIT_FIRE_Pin GPIO_PIN_6
#define KVIT_FIRE_GPIO_Port GPIOA
#define KVIT_FAULT_Pin GPIO_PIN_7
#define KVIT_FAULT_GPIO_Port GPIOA
#define LedBatteryGreen_Pin GPIO_PIN_1
#define LedBatteryGreen_GPIO_Port GPIOB
#define Upr4_2_Pin GPIO_PIN_7
#define Upr4_2_GPIO_Port GPIOE
#define Relay_FAULT_Pin GPIO_PIN_9
#define Relay_FAULT_GPIO_Port GPIOE
#define Relay_ALARM_Pin GPIO_PIN_11
#define Relay_ALARM_GPIO_Port GPIOE
#define BATTERY_ON_OFF_Pin GPIO_PIN_12
#define BATTERY_ON_OFF_GPIO_Port GPIOE
#define LINE1_INP_U1_TIM1_CH3_Pin GPIO_PIN_13
#define LINE1_INP_U1_TIM1_CH3_GPIO_Port GPIOE
#define Relay_FIRE_Pin GPIO_PIN_14
#define Relay_FIRE_GPIO_Port GPIOE
#define KZ2_Pin GPIO_PIN_13
#define KZ2_GPIO_Port GPIOB
#define KZ2_EXTI_IRQn EXTI15_10_IRQn
#define KZ3_Pin GPIO_PIN_14
#define KZ3_GPIO_Port GPIOB
#define KZ3_EXTI_IRQn EXTI15_10_IRQn
#define KZ4_Pin GPIO_PIN_15
#define KZ4_GPIO_Port GPIOB
#define KZ4_EXTI_IRQn EXTI15_10_IRQn
#define KZ1_Pin GPIO_PIN_9
#define KZ1_GPIO_Port GPIOD
#define KZ1_EXTI_IRQn EXTI9_5_IRQn
#define BUTTON_FORWARD_Pin GPIO_PIN_11
#define BUTTON_FORWARD_GPIO_Port GPIOD
#define BUTTON_FORWARD_EXTI_IRQn EXTI15_10_IRQn
#define BUTTON_CR_Pin GPIO_PIN_12
#define BUTTON_CR_GPIO_Port GPIOD
#define BUTTON_CR_EXTI_IRQn EXTI15_10_IRQn
#define LedBatteryRed_Pin GPIO_PIN_13
#define LedBatteryRed_GPIO_Port GPIOD
#define LedPowerGreen_Pin GPIO_PIN_14
#define LedPowerGreen_GPIO_Port GPIOD
#define LedPowerRed_Pin GPIO_PIN_15
#define LedPowerRed_GPIO_Port GPIOD
#define LINE3_OUT_U6_Pin GPIO_PIN_6
#define LINE3_OUT_U6_GPIO_Port GPIOC
#define LINE3_INP_U6_TIM8_CH2_Pin GPIO_PIN_7
#define LINE3_INP_U6_TIM8_CH2_GPIO_Port GPIOC
#define BUTTON_BACK_Pin GPIO_PIN_8
#define BUTTON_BACK_GPIO_Port GPIOA
#define BUTTON_BACK_EXTI_IRQn EXTI9_5_IRQn
#define REDE_MAIN_Pin GPIO_PIN_15
#define REDE_MAIN_GPIO_Port GPIOA
#define LINE4_OUT_U3_Pin GPIO_PIN_10
#define LINE4_OUT_U3_GPIO_Port GPIOC
#define U5_RX_MAIN_Pin GPIO_PIN_2
#define U5_RX_MAIN_GPIO_Port GPIOD
#define REDE_RES_Pin GPIO_PIN_3
#define REDE_RES_GPIO_Port GPIOD
#define U2_RX_RESERVE_Pin GPIO_PIN_6
#define U2_RX_RESERVE_GPIO_Port GPIOD
#define LINE4_INP_TIM3_CH1_Pin GPIO_PIN_4
#define LINE4_INP_TIM3_CH1_GPIO_Port GPIOB
#define LINE1_OUT_U1_Pin GPIO_PIN_6
#define LINE1_OUT_U1_GPIO_Port GPIOB
#define RING_Pin GPIO_PIN_8
#define RING_GPIO_Port GPIOB
#define reset24V_Pin GPIO_PIN_9
#define reset24V_GPIO_Port GPIOB
#define Upr1_1_Pin GPIO_PIN_0
#define Upr1_1_GPIO_Port GPIOE
#define Upr1_2_Pin GPIO_PIN_1
#define Upr1_2_GPIO_Port GPIOE

/* USER CODE BEGIN Private defines */

/* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
