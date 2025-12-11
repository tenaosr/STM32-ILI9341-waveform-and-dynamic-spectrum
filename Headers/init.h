#ifndef INIT_H
#define INIT_H

#include <stm32f407xx.h>
#include "stm32f4xx_hal_conf.h"

void init_CLOCK(void);
void init_FlashAccess(unsigned long);
void init_SysTick(void);
void init_TIM3(void);
void init_GPIOA(void);	// inicijalizirano u gpio.c
void init_GPIOC(void);
void init_GPIOD(void);
void init_EXTI(void);
void init_SPI1(void);	// inicijalizirano je vec u spi.c
void init_ILI9341(void);

// extern SPI_HandleTypeDef hspi1;

// extern void Delay(uint32_t NoOfTicks);

#endif
