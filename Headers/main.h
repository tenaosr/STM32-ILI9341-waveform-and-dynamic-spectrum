#ifndef MAIN_H
#define MAIN_H

#include <stm32f407xx.h>

#define CS_I2C_SPI_Pin 					GPIO_PIN_3
#define CS_I2C_SPI_GPIO_Port 		GPIOE
#define PC14_OSC32_IN_Pin 			GPIO_PIN_14
#define PC14_OSC32_IN_GPIO_Port GPIOC
#define PC15_OSC32_OUT_Pin 			GPIO_PIN_15
#define PC15_OSC32_OUT_GPIO_Port 					GPIOC
#define PH0_OSC_IN_Pin 					GPIO_PIN_0
#define PH0_OSC_IN_GPIO_Port 		GPIOH
#define PH1_OSC_OUT_Pin 				GPIO_PIN_1
#define PH1_OSC_OUT_GPIO_Port 	GPIOH
#define OTG_FS_PowerSwitchOn_Pin 					GPIO_PIN_0
#define OTG_FS_PowerSwitchOn_GPIO_Port 		GPIOC
#define PDM_OUT_Pin 						GPIO_PIN_3
#define PDM_OUT_GPIO_Port 			GPIOC
#define B1_Pin 									GPIO_PIN_0
#define B1_GPIO_Port 						GPIOA
#define I2S3_WS_Pin 						GPIO_PIN_4
#define I2S3_WS_GPIO_Port 			GPIOA
#define SPI1_SCK_Pin 						GPIO_PIN_5
#define SPI1_SCK_GPIO_Port 			GPIOA
#define SPI1_MISO_Pin 					GPIO_PIN_6
#define SPI1_MISO_GPIO_Port 		GPIOA
#define SPI1_MOSI_Pin 					GPIO_PIN_7
#define SPI1_MOSI_GPIO_Port 		GPIOA
#define BOOT1_Pin 							GPIO_PIN_2
#define BOOT1_GPIO_Port 				GPIOB
#define CLK_IN_Pin 							GPIO_PIN_10
#define CLK_IN_GPIO_Port 				GPIOB
#define LD4_Pin 								GPIO_PIN_12
#define LD4_GPIO_Port 					GPIOD
#define LD3_Pin 								GPIO_PIN_13
#define LD3_GPIO_Port 					GPIOD
#define LD5_Pin 								GPIO_PIN_14
#define LD5_GPIO_Port 					GPIOD
#define LD6_Pin 								GPIO_PIN_15
#define LD6_GPIO_Port 					GPIOD
#define VBUS_FS_Pin GPIO_PIN_9
#define VBUS_FS_GPIO_Port GPIOA
#define OTG_FS_ID_Pin GPIO_PIN_10
#define OTG_FS_ID_GPIO_Port GPIOA
#define OTG_FS_DM_Pin GPIO_PIN_11
#define OTG_FS_DM_GPIO_Port GPIOA
#define OTG_FS_DP_Pin GPIO_PIN_12
#define OTG_FS_DP_GPIO_Port GPIOA
#define SWDIO_Pin GPIO_PIN_13
#define SWDIO_GPIO_Port GPIOA
#define SWCLK_Pin GPIO_PIN_14
#define SWCLK_GPIO_Port GPIOA
#define SWO_Pin GPIO_PIN_3
#define SWO_GPIO_Port GPIOB
#define Audio_SCL_Pin GPIO_PIN_6
#define Audio_SCL_GPIO_Port GPIOB
#define Audio_SDA_Pin GPIO_PIN_9
#define Audio_SDA_GPIO_Port GPIOB
#define MEMS_INT2_Pin GPIO_PIN_1
#define MEMS_INT2_GPIO_Port GPIOE

void Error_Handler(void);

void Delay(uint32_t);
void sendchar_USART1(int);

extern const char tipka[5][4];
extern volatile uint32_t msTicks;

extern volatile uint8_t prethodni_red;
extern volatile uint8_t red;
extern volatile uint8_t stupac;	

extern volatile uint32_t brojac;
extern volatile int32_t RotaryPosition;
extern volatile uint32_t RotaryTransition;
extern volatile uint32_t stara_vrijednost;

extern void MX_GPIO_Init(void);
extern void MX_SPI1_Init(void);

extern void init_GPIOC(void);
extern void init_GPIOD(void);

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
