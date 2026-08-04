#ifndef __OLED_H
#define __OLED_H 

#include "stm32f10x.h"

//-----------------OLED I2C Pin Definitions------------------
#define OLED_SCL_PORT   GPIOB
#define OLED_SCL_PIN    GPIO_Pin_6
#define OLED_SDA_PORT   GPIOB
#define OLED_SDA_PIN    GPIO_Pin_7
#define OLED_CLK        RCC_APB2Periph_GPIOB

// Macros for I2C pin operations
#define OLED_SCL_Clr() GPIO_ResetBits(OLED_SCL_PORT, OLED_SCL_PIN)
#define OLED_SCL_Set() GPIO_SetBits(OLED_SCL_PORT, OLED_SCL_PIN)

#define OLED_SDA_Clr() GPIO_ResetBits(OLED_SDA_PORT, OLED_SDA_PIN)
#define OLED_SDA_Set() GPIO_SetBits(OLED_SDA_PORT, OLED_SDA_PIN)

#define OLED_SDA_Read() GPIO_ReadInputDataBit(OLED_SDA_PORT, OLED_SDA_PIN)

//-----------------OLED Command/Data Definitions--------------
#define OLED_CMD  0	// Write Command
#define OLED_DATA 1	// Write Data

//-----------------Function Prototypes-------------------------
void OLED_Init(void);
void OLED_Clear(void);
void OLED_Refresh_Gram(void);
void OLED_DrawPoint(uint8_t x, uint8_t y, uint8_t t);
void OLED_ShowChar(uint8_t x, uint8_t y, uint8_t chr, uint8_t size, uint8_t mode);
void OLED_ShowString(uint8_t x, uint8_t y, const char *p, uint8_t size, uint8_t mode);
void OLED_DrawLine(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);
void OLED_DrawRectangle(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2);
void OLED_Fill(uint8_t x1, uint8_t y1, uint8_t x2, uint8_t y2, uint8_t dot);

#endif 