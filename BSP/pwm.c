#include "pwm.h"
#include "tim.h"

void PWM_Proc()
{
	float pwm_vol=(float)speed/10.0f;
	__HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_2, pwm_vol);
}
