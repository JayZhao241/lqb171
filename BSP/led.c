#include "led.h"
#include "stm32g431xx.h"
#include "stm32g4xx_hal_gpio.h"
#include <stdint.h>

uint8_t led_control;

void LED_Sync(void)
{
    // 写入 PC8-PC15，注意这里要取反，因为低电平点亮
    // 先把要点的灯位置 0，不点的置 1
    uint16_t out_val = ~(led_control << 8); 
    
    // 锁存器控制序列
		HAL_GPIO_WritePin(GPIOC, 0xFF00, GPIO_PIN_SET);
//    HAL_GPIO_WritePin(GPIOC, out_val, GPIO_PIN_SET);      // 写高电平的部分
    HAL_GPIO_WritePin(GPIOC, ~out_val, GPIO_PIN_RESET);  // 写低电平的部分
    
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_SET);   // 锁存器打通
    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_2, GPIO_PIN_RESET); // 锁存器锁存
}

void LED_Disp(uint8_t led_num, uint8_t led_state)
{
    if (led_state==1) {
        led_control|=(0x01<<(led_num-1));
    }
    else if (led_state==0) {
        led_control&=~(0x01<<(led_num-1));
    }
		
		LED_Sync();
}

void LED_Toggle()
{
	uint8_t led_num=8;
	if(HAL_GetTick()-led_tick<100)return;
	led_tick=HAL_GetTick();
	
	led_control ^= (0x01 << (led_num - 1));
	LED_Sync();
}

void LED_Proc()
{
	if(lcd_state==0)
	{
		LED_Disp(1,1);
		LED_Disp(2,0);
	}
	else if(lcd_state==1)
	{
		LED_Disp(1,0);
		LED_Disp(2,1);
	}
	
	if (mode==0)
	{
		LED_Disp(3,1);
	}
	else
	{
		LED_Disp(3,0);
	}
	
	if(speed>800)
	{
		LED_Toggle();
	}
	else
	{
		LED_Disp(8,0);
	}
}
