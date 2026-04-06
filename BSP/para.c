#include "para.h"
#include "stm32g4xx_hal.h"
#include <stdint.h>

// KEY
KEY_T KEY[4];
uint32_t k_tick;

// LED
uint32_t led_tick;

// LCD
uint8_t lcd_state=0;
uint8_t mode=1;
float temp=0.0f;
uint16_t speed=200;
uint16_t th=30;
uint32_t lcd_tick;
