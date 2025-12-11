#include "stm32f407xx.h"
#include "core_cm4.h"
#include "init.h"

void init_CLOCK(void) {
	// Default clock
	RCC->CR |= (uint32_t)0x00000001; 			// HSION=1
	RCC->CFGR = 0x00000000; 							// Reset CFGR register
	RCC->CR &= (uint32_t)0xFEF6FFFF; 			// HSEON, CSSON, PLLON =0
	RCC->PLLCFGR = 0x24003010; 						// Reset PLLCFGR register
	RCC->CR &= (uint32_t)0xFFFBFFFF; 			// HSEBYP=0
	RCC->CIR = 0x00000000; 								// Dissable all clock interrupts
	
	// HSE for Discovery board: Quartz 8 MHz
	RCC->CR |= 0x1UL<<16;									// HSEON = 1
	while (!(RCC->CR & (0x1UL<<17U)));		//cekamo HSERDY = 1
	
	// PLL
	RCC->PLLCFGR = 0x24405408;
	
	RCC->CR |= 0x1UL<<24U;			// PLLON = 1
	while (!(RCC->CR & (0x1UL << 25U)));
	
	// HPRE
	RCC->CFGR &= ~(0x7UL<<4U); 	// ahbpresc --> 1

	RCC->CFGR |= 0x7UL<<10U; 		// max presc1 --> 16
	RCC->CFGR |= 0x7UL<<13U; 		// max presc2 --> 16
	
	// biramo PLLCLK za SYSCLK
	RCC->CFGR |= 0x2UL;
	while((RCC->CFGR & 0xCUL)>>2 != (RCC->CFGR & 0x3UL));
	
	RCC->CFGR &= ~(0x7UL<<10U) | (0x5UL<<10U);	// APB1 = 42 MHz
	RCC->CFGR &= ~(0x7UL<<13U) | (0x4UL<<13U);	// APB2 = 84 MHz
	
	SystemCoreClock = 168000000;
}


void init_FlashAccess(unsigned long WS) {
  // uint32_t WS = 1;
	FLASH->ACR = WS | (0x1UL<<8U) | (0x1UL<<9U) | (0x1UL<<10U);
	while (((FLASH->ACR) & (0x7)) != WS);
}


/*void init_SysTick(void) {
	// incijalizacija sistemskog brojila i prekida 
  SCB->SHP[11] = 0x2UL << 4;
	SCB->AIRCR = (SCB->AIRCR & 0xF8FFUL) | 0x05FA0000UL; // PRIMASK = 0
	SysTick->VAL = 0x0UL;				// CURR = 0
	SysTick->LOAD = 0x5207; 		// 20999, za ahb 168MHz, period prekida 1 ms ---- 0x100590 kod bulica jer T = 50ms, 49999 u urs projektu za ahb 50MHz i 1 ms
	SysTick->CTRL &= ~(0x3UL << 2);
	SysTick->CTRL |= 0x3UL;			// TICKINT i TICKEN = 1, CLKSOURCE = 0 --> ahb/8 = 21 MHz
	//SysTick_Config(SystemCoreClock / 1000);
}*/

// clksource = 1 --> veca frekencija, kraci period, brze zmiga


void init_EXTI(void) {
	volatile uint32_t tmp;
	
	RCC->APB2ENR |= (1 << 14);	// SYSCFG
	tmp = RCC->AHB2ENR;
	
	NVIC_SetPriority(EXTI9_5_IRQn, 6);
	NVIC_EnableIRQ(EXTI9_5_IRQn);
	
	// koristi se kanal 6 i 7 (PD6, PD7)
	// na kanale EXTI6 i EXTI7 pisemo GPIOD, tj. 3
	SYSCFG->EXTICR[1] &= ~((0xFUL << 8) | (0xFUL << 12));
	SYSCFG->EXTICR[1] |= (0x3UL << 8) | (0x3UL << 12);
	
	EXTI->FTSR |= (1UL << 6);	// padauci brid na kanalu 6
	EXTI->RTSR |= (1UL << 6);
	EXTI->IMR |= (1UL << 6);	// event mask, enabled interrupt	
	
	EXTI->FTSR |= (1UL << 7);	// padajuci brid na kanalu 7
	EXTI->RTSR |= (1UL << 7);
	EXTI->IMR |= (1UL << 7);	// event mask, enabled interrupt

}

void init_GPIOC(void) {
	volatile uint32_t tmp;
	
	// aktivacija takta za GPIOC
	RCC->AHB1ENR |= (0x1UL << 2);
	RCC->APB1ENR |= (0x1UL << 14) | (0x1UL << 15);	// enable SPI2, SPI3
	tmp = RCC->AHB1ENR;
	
	// ledice output
	GPIOC->MODER &= ~((0x3UL << 0) | (0x3UL << 2U) | (0x3UL << 4U) | (0x3UL << 6U));
	GPIOC->MODER |= ((0x1UL << 0) | (0x1UL << 2U) | (0X1UL << 4U) | (0x1UL << 6U));
	
	//column 5
	GPIOC->MODER |= (0x1UL << 12);
	GPIOC->OSPEEDR |= (0x3UL << 12);

}


void init_GPIOD(void) {
	volatile uint32_t tmp;

	// aktivacija takta za GPIOD
	RCC->AHB1ENR |= (0x1UL << 3);
	tmp = RCC->AHB1ENR;
	
	// PD12 do PD15 izlaz
	GPIOD->MODER |= (0x1UL << 24);
	GPIOD->MODER |= (0x1UL << 26);
	GPIOD->MODER |= (0x1UL << 28);
	GPIOD->MODER |= (0x1UL << 30);
	
	// PD12 do PD15 ultra brzi output za tipkovnicu
	GPIOD->OSPEEDR |= (0x3UL << 24);
	GPIOD->OSPEEDR |= (0x3UL << 26); 
	GPIOD->OSPEEDR |= (0x3UL << 28); 
	GPIOD->OSPEEDR |= (0x3UL << 30);
	
	// PD8 do PD11 ulaz
	GPIOD->MODER &= ~(0x3UL << 16);
	GPIOD->MODER &= ~(0x3UL << 18);
	GPIOD->MODER &= ~(0x3UL << 20);
	GPIOD->MODER &= ~(0x3UL << 22);
	
	
	// rotacijski enkoder
	GPIOD->MODER &= ~(0x3UL << (6 * 2));	// PD6 ENC_A (postavljeno na input)
	GPIOD->MODER &= ~(0x3UL << (7 * 2));	// PD7 ENC_B (input)
	// GPIOD->MODER &= ~(0x3UL << 10);		// PD5 ENC_SW
	
	// GPIOD->MODER |= (0x2UL << 12);		// AF mode
	// GPIOD->MODER |= (0x2UL << 14);
	
	GPIOD->AFR[0] |= (0x1UL << 24);
	GPIOD->AFR[0] |= (0x1UL << 28);		// na prikljuccima PD6 i PD7 AFR1 (TIM2)
	
	// GPIOD->PUPDR |= (0x1UL << 12);		// PULL-UP otpornici
	// GPIOD->PUPDR |= (0x1UL << 14);
	
	GPIOD->PUPDR &= ~((0x3UL << 12)| (0x3UL << 14)); // gasimo pullup
}

void init_TIM3(void) {
	volatile uint32_t tmp;
	
	RCC->APB1ENR |= (0x1UL << 1);	// TIM3 clock enable
	tmp = RCC->APB1ENR;

	TIM3->CR1 = 0x0UL;
	TIM3->CR1 &= ~(0x1UL << 4);		// brojanje prema gore
	
	// prescaler i arr
	TIM3->PSC &= ~(0x1UL);
	TIM3->ARR &= ~(0xFFFFUL);
	TIM3->CNT &= ~(0xFFFFUL);
	
	TIM3->PSC = (uint16_t)4199;
	TIM3->ARR = (uint16_t)999;		// generira prekid svakih 100ms
	
	TIM3->CR1 |= (0x1UL << 7);
	TIM3->CR1 |= (0x1UL << 2);
	TIM3->EGR |= 0x1UL;
	TIM3->DIER |= 0x1UL;	// UIE = 1
	
	TIM3->CR1 |= 0x1UL;		// CEN = 1
	
	NVIC_SetPriority(TIM3_IRQn, 6);
	NVIC_EnableIRQ(TIM3_IRQn);
}


void init_SPI1(void) {
	volatile uint32_t tmp;
	
	RCC->APB2ENR |= (0x1UL << 12);	// SPI1 clock enable
	tmp = RCC->APB2ENR;
	
	SPI1->CR1 = 0x0;
	
	// polarity low 0, clock phase first edge 0, first bit je msb 0, data frame format 8-bit 0
	SPI1->CR1 &= ~(0x1UL << 15);	// BIDIMODE = 0
	// 							cpol, 				cpha, 					master, 	baud prescaler, 		ssi, 						ssm, 				data frame
	SPI1->CR1 |= (0x0UL << 0) | (0x0UL << 1) | (0x1UL << 2) | (0x2UL << 3) | (0x1UL << 8) | (0x1UL << 9) | (0x0UL << 11);
	
	SPI1->CR1 |= (0x1UL << 6);		// SPI enable
	
	// NVIC_SetPriority(SPI1_IRQn, 6);
	// NVIC_EnableIRQ(SPI1_IRQn);			// 35
}
