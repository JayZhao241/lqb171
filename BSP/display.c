#include "display.h"
#include "lcd.h"
#include "main.h"
#include <stdint.h>
#include <stdio.h>

unsigned char LCD_Str[30];

void LCD_Proc()
{
	if(HAL_GetTick()-lcd_tick<100)return;
	lcd_tick=HAL_GetTick();
	
	switch(lcd_state)
	{
		// WORK
		case 0:
			sprintf((char*)LCD_Str, "        DATA        ");
			LCD_DisplayStringLine(Line1, (uint8_t*)LCD_Str);
			
			if(mode==0)
			{
				sprintf((char*)LCD_Str, "      MODE:AUTO     ");
				LCD_DisplayStringLine(Line3, (uint8_t*)LCD_Str);
			}
			else
			{
				sprintf((char*)LCD_Str, "      MODE:MANU     ");
				LCD_DisplayStringLine(Line3, (uint8_t*)LCD_Str);
			}
			
			sprintf((char*)LCD_Str, "      TEMP:%.1f       ", temp);
			LCD_DisplayStringLine(Line4, (uint8_t*)LCD_Str);
			
			sprintf((char*)LCD_Str, "      SPEED:%d       ", speed);
			LCD_DisplayStringLine(Line5, (uint8_t*)LCD_Str);
			
			break;
		// SET
		case 1:
			sprintf((char*)LCD_Str, "        SET         ");
			LCD_DisplayStringLine(Line1, (uint8_t*)LCD_Str);
		
			sprintf((char*)LCD_Str, "      TH:%d       ", th);
			LCD_DisplayStringLine(Line3, (uint8_t*)LCD_Str);
	}
}
