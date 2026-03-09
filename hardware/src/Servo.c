#include "stm32f10x.h"                  // Device header
#include "PWM.h"

float Angle;

void Servo_Init(void)
{
	PWM_Init();									//初始化舵机的底层PWM
}


void Servo_Toggle()				//舵机翻转（门禁开关）
{
	if(Angle==0){
		Angle=180;
		PWM_SetCompare2(Angle / 180 * 2000 + 500);	//设置占空比,角度180°
	}else{
		Angle=0;
		PWM_SetCompare2(Angle / 180 * 2000 + 500);	//设置占空比,0°
	}
												
}
