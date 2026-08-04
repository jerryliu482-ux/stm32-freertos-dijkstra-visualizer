#ifndef __KEY_H
#define __KEY_H

#include "stm32f10x.h"

// Define the GPIO port and pin for the key
#define KEY_PORT        GPIOC
#define KEY_PIN         GPIO_Pin_13
#define KEY_CLK         RCC_APB2Periph_GPIOC

// Define key press state
#define KEY_PRESSED     1
#define KEY_NOT_PRESSED 0

void Key_Init(void);
uint8_t Key_Scan(void);

#endif /* __KEY_H */ 