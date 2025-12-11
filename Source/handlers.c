#include "stm32f407xx.h"
#include "core_cm4.h"
#include "stm32f4xx_hal.h"

#include <stdio.h> 		// FILE, __stdin, __stdout
#include <rt_misc.h> 	// razne funkcije za redeficiciju
#include <rt_sys.h> 	// _sys_open, _sys_write itd.
#include <string.h> 	// strncmp i sl.

#define MAX_STEP 400000

void SysTick_Handler(void);
void TIM3_IRQHandler(void);
void TIM2_IRQHandler(void);
void EXTI9_5_IRQHandler(void);
void __attribute__((noreturn)) Error_Handler(void);

extern volatile uint32_t msTicks;
volatile uint32_t msTicks;

extern volatile uint8_t red;
extern volatile uint8_t stupac;
volatile uint8_t red;
volatile uint8_t stupac;

extern volatile uint8_t prethodni_red;
volatile uint8_t prethodni_red = 0xFF;

extern volatile uint32_t stara_vrijednost;
// volatile uint32_t stara_vrijednost;

extern volatile uint32_t brojac;

// extern uint32_t states[];
extern volatile uint32_t RotaryTransition;
extern volatile int32_t RotaryPosition;


// posluzivanje prekida sistemskog brojila
// void __attribute__((interrupt)) SysTick_Handler(void) {
// 	msTicks++;
//}

void SysTick_Handler(void) {
    HAL_IncTick();              // Maintains HAL_Delay()
    HAL_SYSTICK_IRQHandler();   // Optional for HAL_Tick-based callbacks
}


void __attribute__((interrupt)) TIM3_IRQHandler(void){
	//obrisi zastavicu 
	// TIM3->SR &= ~(0x1UL);
	
	//rutina za rad s tipkovnicom
	GPIOC->ODR &= ~(0x1UL << (red - 1));	// gasimo sve ledice 
	
	red = 0x00;
	stupac = 0x00;
	
		for(uint8_t i = 1; i < 6; i++) {
			GPIOC->ODR &= ~(0x1UL << 6);		// gasimo PC6 (COLUMN5)
			if(i > 4) {
				GPIOD->ODR &= ~(0xFUL << 12);					// gasimo stupce 1-4
				GPIOC->ODR |= (0x1UL << 6);	  				// palimo stupac 5
				while(!(GPIOC->ODR & (0x1UL << 6)));	// cekamo da se taj stupac aktivira
				
				red |= (GPIOD->IDR >> 8) & 0xFF;		  // spremanje visih osam bitova registra IDR u red
				red &= ~(0xF << 4);						// brisanje visa cetiri bita, samo donji bitovi nam trebaju (8-11 koji su sad na mjestu 0-3)
				GPIOC->ODR &= ~(0x1UL << 6);
				
			} else {
				GPIOD->ODR &= ~(0xFUL << 12);							// gasimo stupce 1-4
				GPIOD->ODR |= (0x1UL << (12 + (i - 1)));	// palimo jedan stupac
				while(!(GPIOD->ODR & (0x1UL << (12 + (i - 1)))));
		
				red |= (GPIOD->IDR >> 8) & 0xFF;		  // spremanje visih osam bitova registra IDR (PD8-11), stanja redova
				red &= ~(0xF << 4);										// gornja 4 bita u 0
				//GPIOD->ODR &= ~(0xFUL << 12);
			}
			
			//mjesto jedinice u podatku pretvori u poziciju 0100 => 3 
			if(red == 0x4) {
				red = 0x3;
			}
			//mjesto jedinice u podatku pretvori u poziciju 1000 => 4
			if(red == 0x8) {
				red = 0x4;
			}
			
			//kraj
			if(red != 0x00) {
				if(prethodni_red == red) {
					stupac = (uint8_t)(i);
				}
				prethodni_red = red;
				TIM3->SR &= ~(0x1UL);
				return;
			}
			
			if(prethodni_red == 0xFF) {
				red = 0x00;
			}
		}	
		TIM3->SR &= ~(0x1UL);
}

void EXTI9_5_IRQHandler(void) {
	static int8_t states[] = {0,-1,1,0,1,0,0,-1,-1,0,0,1,0,1,-1,0};
	uint32_t a = (GPIOD->IDR >> 6) & 1;
	uint32_t b = (GPIOD->IDR >> 7) & 1;	
	uint32_t currentState = (a << 1) | b;
	
	// printf("\r\nulazak u interrupt");
	
	RotaryTransition = (RotaryTransition << 2) | currentState;
	RotaryTransition &= 0x0F; // keep only last 4 bits

	RotaryPosition += states[RotaryTransition];
	
	// printf("\nrotary %d", RotaryPosition);

	// Optional: handle full steps
	if (RotaryPosition >= 4) {
		if (brojac < MAX_STEP) brojac++;
		RotaryPosition = 0;
	} else if (RotaryPosition <= -4) {
		if (brojac > 0) brojac--;
		RotaryPosition = 0;
	}

	EXTI->PR |= (1 << 6); // Clear EXTI6 flag
	EXTI->PR |= (1 << 7);
}

void __attribute__((noreturn)) Error_Handler(void) {
    while (1) {
			GPIOC->ODR ^= 0x1UL;
			HAL_Delay(500);
			GPIOC->ODR &= ~(0x1UL);
			HAL_Delay(500);
    }
}
