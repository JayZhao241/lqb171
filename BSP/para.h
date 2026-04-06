#include "stm32g4xx_hal.h"

// KEY
typedef struct{
	uint8_t judge;
	uint8_t state;
	uint8_t press;
}KEY_T;

extern KEY_T KEY[4];
extern uint32_t k_tick;

// LED
extern uint32_t led_tick;

// LCD
extern uint8_t lcd_state;
extern uint8_t mode;
extern float temp;
extern uint16_t speed;
extern uint16_t th;
extern uint32_t lcd_tick;
