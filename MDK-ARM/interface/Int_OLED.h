#ifndef __INT_OLED_H
#define __INT_OLED_H

#include "main.h"
#include "gpio.h"
#include "FreeRTOS.h"
#include "task.h"
#include "stdlib.h"
#include "string.h"

/*
 * 软件 I2C 引脚定义（PA5=SCL, PA7=SDA）
 * STM32F103 的硬件 I2C 在 PB6/PB7，PA5/PA7 没有硬件 I2C 功能，
 * 所以用 GPIO 翻转模拟 I2C 时序
 */
#define OLED_SCL_PORT   GPIOA
#define OLED_SCL_PIN    GPIO_PIN_5
#define OLED_SDA_PORT   GPIOA
#define OLED_SDA_PIN    GPIO_PIN_7

/* SSD1306 I2C 写地址 (0x3C << 1 = 0x78) */
#define OLED_ADDR       0x78

#define OLED_WIDTH      128
#define OLED_HEIGHT     64
#define OLED_PAGES      (OLED_HEIGHT / 8)

void Int_OLED_Init(void);
void Int_OLED_Clear(void);
void Int_OLED_Refresh(void);
void Int_OLED_ShowString(uint8_t x, uint8_t y, const char *str);
void Int_OLED_ShowNum(uint8_t x, uint8_t y, int32_t num, uint8_t len);
void Int_OLED_ShowFloat(uint8_t x, uint8_t y, float num, uint8_t intLen, uint8_t decLen);

#endif
