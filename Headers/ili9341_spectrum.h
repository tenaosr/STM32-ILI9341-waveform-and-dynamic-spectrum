#ifndef ILI9341_SPECTRUM_H
#define ILI9341_SPECTRUM_H

#include "stm32f4xx_hal.h"
#include "stm32f407xx.h"
#include "stm32f4xx_hal_conf.h"
#include "fonts.h"
#include <stdbool.h>
#include "core_cm4.h"
#include <stdio.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "ili9341.h"


void ILI9341_DrawLine(uint16_t x1, uint16_t y1, uint16_t x2, uint16_t y2, uint16_t color, uint16_t line_thick);
void ILI9341_DrawRectangle(uint16_t x1, uint16_t y1, uint16_t width, uint16_t height, uint16_t line_color, uint16_t line_thick, uint16_t fill_color);
void ILI9341_DrawCircle(int16_t x1, int16_t y1, int16_t radius, uint16_t line_color, uint16_t fill_color);
void ILI9341_DrawGrid(uint16_t x, uint16_t y, uint16_t line_color, uint16_t fill_color, uint16_t vertical_lines, uint16_t horizontal_lines);
void ILI9341_NameGraph(const char* title, uint16_t color, uint16_t bgcolor);
void ILI9341_NameXAxis(const char* x_label, uint16_t color, uint16_t bgcolor);
void ILI9341_NameYAxis(const char* y_label, uint16_t color, uint16_t bgcolor);
void ILI9341_TextAllignCenter(const char* label, uint16_t y, uint16_t color, uint16_t bgcolor, FontDef font);
void ILI9341_SetInterval(uint16_t end_value);

extern uint16_t grid_xstart, grid_ystart, axis_thick, hor_lines, ver_lines;

void function(void);
void encoderCallback(int8_t direction, uint8_t mode);
void shiftWaveWindow(int8_t direction);
void drawInitialWaveWindow(void);
extern volatile uint32_t wave_offset;
void generateSineWave(void);
extern double waveform[1000];	// 1000 je duljina signala trenutno
extern uint16_t active[];
uint16_t getGridColor(uint16_t x, uint16_t y);
void generateTriangleWave(void);
void shiftDSpecWindow(void);
int jet_colormap_rgb565(float val, float minVal, float maxVal);

#endif // __ILI9341_SPECTRUM_H__
