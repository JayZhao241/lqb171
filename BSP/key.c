#include "key.h"
#include "stm32g431xx.h"
#include "stm32g4xx_hal.h"
#include "stm32g4xx_hal_gpio.h"
#include <stdint.h>

void KEY_Time()
{
	
	KEY[0].state=HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_0);
	KEY[1].state=HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_1);
	KEY[2].state=HAL_GPIO_ReadPin(GPIOB,GPIO_PIN_2);
	KEY[3].state=HAL_GPIO_ReadPin(GPIOA,GPIO_PIN_0);
	
	for(uint8_t i=0;i<4;i++)
	{
		switch(KEY[i].judge)
		{
			case 0:
				if(KEY[i].state==0)
				{
					KEY[i].judge=1;
				}
				break;
			case 1:
				if(KEY[i].state==0)
				{
					KEY[i].judge=2;
				}
				break;
			case 2:
				if(KEY[i].state==1)
				{
					KEY[i].press=1;
					KEY[i].judge=0;
				}
				break;
			default:
				break;
		}
	}
}

void KEY_Proc()
{
	if(KEY[0].press)
	{
		mode=!mode;
		KEY[0].press=0;
	}
	
	if(KEY[3].press)
	{
		lcd_state=!lcd_state;
		KEY[3].press=0;
	}
	
	if(lcd_state==1)
	{
		if(mode==1)
		{
			if(KEY[1].press)
			{
				speed+=100;
				if(speed>=1000)
				{
					speed=1000;
				}
				KEY[1].press=0;
			}
			if(KEY[2].press)
			{
				speed-=100;
				if(speed<=100)
				{
					speed=100;
				}
				KEY[2].press=0;
			}
		}
	}
	else if(lcd_state==1)
	{
		if(KEY[1].press)
		{
			th+=5;
			if(th>=60)
			{
				th=60;
			}
			KEY[1].press=0;
		}
		if(KEY[2].press)
		{
			th-=5;
			if(th>=30)
			{
				th=30;
			}
			KEY[2].press=0;
		}
	}
}
