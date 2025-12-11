#ifndef ILI9341_H
#define ILI9341_H

#include "stm32f407xx.h"
#include "core_cm4.h"
#include <stdio.h>
#include <stdlib.h>
#include "stm32f4xx_hal.h"
#include "fonts.h"
#include <stdbool.h>
#include <math.h>
#include <string.h>
#include "stm32f4xx_hal_conf.h"


#define ILI9341_SPI_PORT hspi1
extern SPI_HandleTypeDef ILI9341_SPI_PORT;

#define ILI9341_RES_Pin       GPIO_PIN_3
#define ILI9341_RES_GPIO_Port GPIOA
#define ILI9341_CS_Pin        GPIO_PIN_4
#define ILI9341_CS_GPIO_Port  GPIOA
#define ILI9341_DC_Pin        GPIO_PIN_2
#define ILI9341_DC_GPIO_Port  GPIOA

#define ILI9341_WIDTH  320
#define ILI9341_HEIGHT 240
#define ILI9341_ROTATION (ILI9341_MADCTL_MX | ILI9341_MADCTL_MY | ILI9341_MADCTL_MV | ILI9341_MADCTL_BGR)

#define ILI9341_MADCTL_MY  0x80
#define ILI9341_MADCTL_MX  0x40
#define ILI9341_MADCTL_MV  0x20
#define ILI9341_MADCTL_ML  0x10
#define ILI9341_MADCTL_RGB 0x00
#define ILI9341_MADCTL_BGR 0x08
#define ILI9341_MADCTL_MH  0x04

// Color definitions
#define	ILI9341_BLACK   0x0000
#define	ILI9341_BLUE    0x001F
#define	ILI9341_RED     0xF800
#define	ILI9341_GREEN   0x07E0
#define ILI9341_CYAN    0x07FF
#define ILI9341_MAGENTA 0xF81F
#define ILI9341_YELLOW  0xFFE0
#define ILI9341_WHITE   0xFFFF
#define ILI9341_COLOR565(r, g, b) (((r & 0xF8) << 8) | ((g & 0xFC) << 3) | ((b & 0xF8) >> 3))

#define SIGNAL_POINTS 320  // broj tocaka signala
#define AMPLITUDE 100       // visina signala u pikselima
#define OFFSET_Y 120        // pomak da se signal crta oko sredine LCD-a
#define PI 3.14159265

void ILI9341_Unselect(void);
void ILI9341_Init(void);
void ILI9341_DrawPixel(uint16_t x, uint16_t y, uint16_t color);
uint16_t ILI9341_ReadPixel(uint16_t x, uint16_t y);
void ILI9341_WriteString(uint16_t x, uint16_t y, const char* str, FontDef font, uint16_t color, uint16_t bgcolor);
void ILI9341_FillRectangle(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t color);
void ILI9341_FillScreen(uint16_t color);
void ILI9341_DrawImage(uint16_t x, uint16_t y, uint16_t w, uint16_t h, uint16_t* data);
void ILI9341_InvertColors(bool invert);

void ILI9341_WriteVerticalString(const char* str, FontDef font, uint16_t color, uint16_t bgcolor);

#endif // __ILI9341_H__
