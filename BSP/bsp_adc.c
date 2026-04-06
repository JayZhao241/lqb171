#include "bsp_adc.h"

void ADC_Proc()
{
	float voltage=Get_R37();
	if(voltage>=3.0f)
	{
		temp=80.0f;
	}
	else if(voltage<=0.3f)
	{
		temp=0.0f;
	}
	else
	{
		temp=((voltage-0.3f)*80.0f)/(3.0f-0.3f);
	}
}
