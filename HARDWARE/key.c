#include "key.h"
#include "stm32f10x.h"

/**
  * @brief  Initializes the GPIO pin for the key.
  * @param  None
  * @retval None
  */
void Key_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    // Enable the clock for the GPIO Port
    RCC_APB2PeriphClockCmd(KEY_CLK, ENABLE);

    // Configure the GPIO pin as a pull-up input
    GPIO_InitStructure.GPIO_Pin = KEY_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPU; // Input with Pull-Up
    GPIO_Init(KEY_PORT, &GPIO_InitStructure);
}

/**
  * @brief  Scans the key state with basic debouncing.
  * @param  None
  * @retval KEY_PRESSED if the key is pressed, KEY_NOT_PRESSED otherwise.
  */
uint8_t Key_Scan(void)
{
    // Check if the key is pressed (low level due to pull-up)
    if (GPIO_ReadInputDataBit(KEY_PORT, KEY_PIN) == Bit_RESET)
    {
        //按键消抖由 FreeRTOS 任务实现
        //该函数提供原始实时状态
        return KEY_PRESSED;
    }
    return KEY_NOT_PRESSED;
} 