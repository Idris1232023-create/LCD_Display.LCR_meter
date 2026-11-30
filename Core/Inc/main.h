/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    main.h
  * @brief   Header file for the STM32G431KB LCD measurement display project.
  ******************************************************************************
  */
/* USER CODE END Header */

/* Prevent this header from being included more than once. */
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

/* STM32 HAL definitions. */
#include "stm32g4xx_hal.h"

/* Function prototype used by main.c. */
void Error_Handler(void);

/*
 * LCD and push-button pin definitions.
 *
 * These are the pin assignments from the main.h file you supplied.
 * Do not change them unless the physical wiring is changed too.
 */

/* LCD RS: Register Select */
#define LCD_RS_Pin              GPIO_PIN_8
#define LCD_RS_GPIO_Port        GPIOA

/* LCD EN: Enable */
#define LCD_EN_Pin              GPIO_PIN_6
#define LCD_EN_GPIO_Port        GPIOB

/* LCD data pin D4 */
#define LCD_D4_Pin              GPIO_PIN_12
#define LCD_D4_GPIO_Port        GPIOA

/* LCD data pin D5 */
#define LCD_D5_Pin              GPIO_PIN_0
#define LCD_D5_GPIO_Port        GPIOB

/* LCD data pin D6 */
#define LCD_D6_Pin              GPIO_PIN_7
#define LCD_D6_GPIO_Port        GPIOB

/* LCD data pin D7 */
#define LCD_D7_Pin              GPIO_PIN_15
#define LCD_D7_GPIO_Port        GPIOA

/* External push button */
#define BUTTON_Pin              GPIO_PIN_5
#define BUTTON_GPIO_Port        GPIOB

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
