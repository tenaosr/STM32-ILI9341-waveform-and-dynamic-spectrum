#include "stm32f407xx.h"
#include "core_cm4.h"
#include <stdio.h>
#include "main.h"
#include "init.h"
#include "ili9341.h"
#include "ili9341_spectrum.h"

volatile uint32_t brojac;
volatile uint32_t stara_vrijednost;

// static int32_t states[] = {0, -1, 1, 0, 1, 0, 0, -1, -1, 0, 0, 1, 0, 1, -1, 0};
volatile uint32_t RotaryTransition = 0;
volatile int32_t RotaryPosition = 0;


const char tipka[5][4] = 	// unsigned char tipka[5][4] = 
	{{'k', 'M', 'G', ' '},
	{'9', '6', '3', '-'},
	{'8', '5', '2', '0'},
	{'7', '4', '1', '.'},
	{'A', 'F', 'u', 'x'}};

void Delay(uint32_t NoOfTicks) {
	uint32_t curTicks;
	curTicks = msTicks;
	while ((msTicks - curTicks) < NoOfTicks);
}

void sendchar_USART1(int c) {
	while (!(USART1->SR & 0x0080));	// while (!(USART1->SR & 0x0080));
	USART1->DR = (c & 0xFF);
}

int main(void) {
		
	init_GPIOC();
	init_GPIOD();
	MX_GPIO_Init();
	MX_SPI1_Init();
	init_EXTI();

	RotaryTransition = ((GPIOD->IDR >> 6) & 1) << 3 |
                   ((GPIOD->IDR >> 7) & 1) << 2 |
                   ((GPIOD->IDR >> 6) & 1) << 1 |
                   ((GPIOD->IDR >> 7) & 1);

	// PALJENJE LEDICA KAO POCETAK RADA
	for (uint8_t i = 4; i > 0; i--) {
	 GPIOC->ODR |= (0x1UL << (i - 1));
	 HAL_Delay(500);
	}
	// GASENJE LEDICA
	GPIOC->ODR &= ~((0x3UL << 0) | (0x3UL << 1U) | (0x3UL << 2U) | (0x3UL << 3U));
	
	// EKRAN
	uint16_t red_square[20*20];
	for (uint32_t i = 0; i < sizeof(red_square); i++) {
		red_square[i] = 0xFD20;
	}
	
	ILI9341_Unselect();
	ILI9341_Init();
	ILI9341_FillScreen(ILI9341_WHITE);
	
	// ILI9341_DrawRectangle(160, 80, 120, 70, ILI9341_BLUE, 4, ILI9341_CYAN);
	// ILI9341_DrawCircle(90, 115, 50, ILI9341_BLACK, ILI9341_MAGENTA);
	// HAL_Delay(1000);
	
	// pocetni zaslon
	ILI9341_TextAllignCenter("Vremenski spektar", 30, ILI9341_CYAN, ILI9341_BLUE, Font_11x18);
	ILI9341_TextAllignCenter("Tipka 1", 50, ILI9341_CYAN, ILI9341_BLUE, Font_11x18);
	ILI9341_TextAllignCenter("Dinamicki spektrogram", 100, ILI9341_WHITE, ILI9341_MAGENTA, Font_11x18);
	ILI9341_TextAllignCenter("Tipka 2", 120, ILI9341_WHITE, ILI9341_MAGENTA, Font_11x18);
	
	generateSineWave();
	
	char buffer[20];
	uint8_t mode = 0;
	uint8_t start = 1;

	while(1) {	
		
		if (stupac != 0x00) {
			char znak[2] = {tipka[stupac - 1][red - 1], '\0'};
			// ILI9341_WriteString(100, 230, znak, Font_11x18, ILI9341_WHITE, ILI9341_CYAN);
			
			if (strncmp(znak, "1", 2) == 0) {
				mode = 1;
				if (start) {
					ILI9341_TextAllignCenter("Tipka 1", 50, ILI9341_CYAN, ILI9341_COLOR565(173, 216, 230), Font_11x18);
				}
				HAL_Delay(100);
				ILI9341_FillScreen(ILI9341_WHITE);
				
				ILI9341_DrawGrid(30, 30, ILI9341_COLOR565(190, 190, 190), ILI9341_WHITE, 5, 6);
				ILI9341_NameGraph("Temperature kroz godinu", ILI9341_WHITE, ILI9341_MAGENTA);
				ILI9341_NameXAxis("mjesec", ILI9341_BLACK, ILI9341_WHITE);
				// ILI9341_NameYAxis("temperatura",ILI9341_BLACK, ILI9341_WHITE);
				ILI9341_WriteString(10, 20, "t", Font_7x10, ILI9341_BLACK, ILI9341_WHITE);
				ILI9341_SetInterval(30);				
				drawInitialWaveWindow();
				
			} else if (strncmp(znak, "2", 2) == 0){
				mode = 2;
				if (start) {
					ILI9341_TextAllignCenter("Tipka 2", 120, ILI9341_WHITE, ILI9341_COLOR565(255, 182, 193), Font_11x18);
				}
				HAL_Delay(100);
				ILI9341_FillScreen(ILI9341_WHITE);
				ILI9341_TextAllignCenter("Dinamicki spektrogram", 40, ILI9341_WHITE, ILI9341_MAGENTA, Font_11x18);
			}
			start = 0;
			GPIOC->ODR |= (0x1UL << (red - 1));
			while(stupac != 0x00);
		}
		
		if (stara_vrijednost != brojac) {
			
			const char *text = buffer;
			int32_t diff = brojac - stara_vrijednost;
			snprintf(buffer, sizeof(buffer), "%d", diff);

			encoderCallback((diff > 0) ? 1 : -1, mode);
			stara_vrijednost = brojac;
		}
		
		if (mode == 2) {
			shiftDSpecWindow();
		}
	}
}
