
#include "stm32f10x.h"


/*
		Pc13：红灯（清理中）
		Pc14：蓝色（使用中）
		Pc15：绿色（空闲中）
*/



void Led_Init(void)
{

	GPIO_InitTypeDef gpio_initstruct;
	
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOC, ENABLE);		
	
	gpio_initstruct.GPIO_Mode = GPIO_Mode_Out_PP;				
	gpio_initstruct.GPIO_Pin = GPIO_Pin_13 | GPIO_Pin_14 | GPIO_Pin_15;		
	gpio_initstruct.GPIO_Speed = GPIO_Speed_50MHz;				
	
	GPIO_Init(GPIOC, &gpio_initstruct);			
	
	GPIO_WriteBit(GPIOC, GPIO_Pin_15, Bit_SET);	
}

void RedLed_ON(void)
{
	
	GPIO_WriteBit(GPIOC, GPIO_Pin_13, Bit_SET);		
	
	GPIO_WriteBit(GPIOC, GPIO_Pin_14, Bit_RESET);		
	
	GPIO_WriteBit(GPIOC, GPIO_Pin_15, Bit_RESET);		

}

void BlueLed_ON(void)
{
	
	GPIO_WriteBit(GPIOC, GPIO_Pin_14, Bit_SET);		
	
	GPIO_WriteBit(GPIOC, GPIO_Pin_13, Bit_RESET);		
	
	GPIO_WriteBit(GPIOC, GPIO_Pin_15, Bit_RESET);	

}

void GreenLed_ON(void)
{
	
	GPIO_WriteBit(GPIOC, GPIO_Pin_15, Bit_SET);		
	
	GPIO_WriteBit(GPIOC, GPIO_Pin_14, Bit_RESET);		
	
	GPIO_WriteBit(GPIOC, GPIO_Pin_13, Bit_RESET);	

}

