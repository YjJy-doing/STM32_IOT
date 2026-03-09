
//单片机头文件
#include "stm32f10x.h"

//网络协议层
#include "onenet.h"

//网络设备
#include "esp8266.h"

//硬件驱动
#include "delay.h"
#include "usart.h"
#include "led.h"
#include "key.h"
#include "dht11.h"
#include "oled.h"
#include "Buzzer.h"
#include "InfraredSensor.h"
#include "LightSensor.h"
#include "Servo.h"

//C库
#include <string.h>

#define ESP8266_ONENET_INFO		"AT+CIPSTART=\"TCP\",\"mqtts.heclouds.com\",1883\r\n"

void Hardware_Init(void);
void Display_Init(void);
void Refresh_Data(void);

uint8_t temp,humi;
uint8_t LightSensor_Value;	  //光判断位
uint8_t InfraredSensor_Value;	//红外判断位
int8_t sum;									//总人数

int main(void)
{
	unsigned short timeCount = 0;	//发送间隔变量
	
	unsigned char *dataPtr = NULL;
	
	Hardware_Init();				//初始化硬件
	
	ESP8266_Init();					//初始化ESP8266


	OLED_Clear(); OLED_ShowString(0,0,"Connect MQTTs Server...",16);
	while(ESP8266_SendCmd(ESP8266_ONENET_INFO, "CONNECT"))
		DelayXms(500);
	OLED_ShowString(0,4,"Connect MQTT Server Success",16); DelayXms(500);

	OLED_Clear(); OLED_ShowString(0,0,"Device login ...",16);
	while(OneNet_DevLink())			//接入OneNET
	{
		ESP8266_SendCmd(ESP8266_ONENET_INFO, "CONNECT");
		DelayXms(500);
	}
		
	OneNET_Subscribe();
	
	Display_Init();

	while(1)
	{

		if(++timeCount >= 100)									//发送间隔5s
		{
			DHT11_Read_Data(&temp,&humi);
			
			OneNet_SendData();									//发送数据
			timeCount = 0;
			ESP8266_Clear();

			
		}
		
		dataPtr = ESP8266_GetIPD(0);
		if(dataPtr != NULL)
			OneNet_RevPro(dataPtr);
		
		Refresh_Data();
		DelayMs(10);
	
	}
}

void Hardware_Init(void)
{
	
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_2);	//中断控制器分组设置

	Delay_Init();									//systick初始化
	
	Usart1_Init(115200);							//串口1，打印信息用
	
	Usart2_Init(115200);							//串口2，驱动ESP8266用
	
	Led_Init();							
	Buzzer_Init();					//蜂鸣器初始化	
  Key_Init();
	LightSensor_Init();		//光敏传感器初始化
	InfraredSensor_Init();		//对射红外传感器初始化
	Servo_Init();						//舵机初始化

	OLED_Init();			//初始化OLED  
	
	while(DHT11_Init())			//温湿度初始化
	{
		OLED_ShowString(0,0,"DHT11 Error",16);
		DelayMs(1000);
	}

	OLED_Clear(); OLED_ShowString(0,0,"Hardware init OK",16); DelayMs(1000);
}

void Display_Init(void)
{
	
	OLED_Clear();
	OLED_ShowCHinese(50,0,10);//中
	
	OLED_ShowCHinese(0,3,1);//温
	OLED_ShowCHinese(18,3,2);//度
	OLED_ShowCHinese(36,3,0);//：
	OLED_ShowCHinese(72,3,3);//℃
	
	OLED_ShowCHinese(0,6,4);//湿
	OLED_ShowCHinese(18,6,2);//度
	OLED_ShowCHinese(36,6,0);//：
	OLED_ShowString(72,6,"%",16);//%
	
	OLED_ShowCHinese(110,6,5);//人
	
}

void Refresh_Data(void)
{
	char buf[3];
	
	sprintf(buf, "%2d", sum);
	OLED_ShowString(90,6,buf,16); //sum
	
	sprintf(buf, "%2d", temp);
	OLED_ShowString(54,3,buf,16); //温度值
	
	sprintf(buf, "%2d", humi);
	OLED_ShowString(54,6,buf,16); //湿度值
	
	
	if(sum>0){
			OLED_ShowCHinese(0,0,6);//使
			OLED_ShowCHinese(25,0,7);//用
			BlueLed_ON();
	}else if(sum==0) {
			OLED_ShowCHinese(0,0,8);//空
			OLED_ShowCHinese(25,0,9);//闲
			GreenLed_ON();
	}else if(sum<0){
			OLED_ShowCHinese(0,0,15);//清
			OLED_ShowCHinese(25,0,16);//理
			RedLed_ON();
	}
}



/**
  * 函    数：EXTI15_10外部中断函数
  */
void EXTI15_10_IRQHandler(void)				//人员进出
{
	if (EXTI_GetITStatus(EXTI_Line13) == SET)		//判断是否是外部中断13号线触发的中断，光感
	{
		/*如果出现数据乱跳的现象，可再次判断引脚电平，以避免抖动*/
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 1)
		{
			DelayMs(20);											//延时消抖
			while (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_13) == 1);	
			DelayMs(20);
			if(!InfraredSensor_Value){    //出,红0
					LightSensor_Value=1;				//光判断置1
			}else 									  //进,红1
						{
							sum++;									//人数加一
							
							InfraredSensor_Value = 0;	//红外判断置0
							LightSensor_Value = 0;		//光判断置0
						}
		}
		EXTI_ClearITPendingBit(EXTI_Line13);		//清除外部中断13号线的中断标志位
		
	}else 	if (EXTI_GetITStatus(EXTI_Line14) == SET)		//判断是否是外部中断14号线触发的中断，对射红外
	{
		if (GPIO_ReadInputDataBit(GPIOB, GPIO_Pin_14) == 0)
		{
			
			if(!LightSensor_Value){    //进,光0
					InfraredSensor_Value=1;			//红外判断置1
			}else 									  //出,光1
						{			
							if(sum>0){
								--sum;										//人数减一
								if(sum==0){
									sum=-1;
								}
							}
							LightSensor_Value = 0;		//光判断置0
							InfraredSensor_Value = 0;	//红外判断置0
						}
						
		}
		EXTI_ClearITPendingBit(EXTI_Line14);	
	}
}

/**
  * 函    数：EXTI9_5外部中断函数
  */
void EXTI9_5_IRQHandler(void)			//按键呼叫服务
{
	if(GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_6)==0)
	{				
		uint8_t n=4;
		
		DelayMs(20);											//延时消抖
		while (GPIO_ReadInputDataBit(GPIOA, GPIO_Pin_6) == 0);	//等待松手
		DelayMs(20);											//延时消抖
	
			Buzzer_ON();
		
		OLED_Clear();
		
		OLED_ShowCHinese(0,3,11);//呼
		OLED_ShowCHinese(18,3,12);//叫
		OLED_ShowCHinese(36,3,10);//中
		while(n--){
			OLED_ShowCHinese(54,3,14);//
			OLED_ShowCHinese(72,3,14);//  
			OLED_ShowCHinese(90,3,14);//    
			DelayMs(200);
			OLED_ShowCHinese(54,3,13);//●
			OLED_ShowCHinese(72,3,14);//  
			OLED_ShowCHinese(90,3,14);//    
			DelayMs(200);
			OLED_ShowCHinese(54,3,13);//●
			OLED_ShowCHinese(72,3,13);//  ●
			OLED_ShowCHinese(90,3,14);//
			DelayMs(200);
			OLED_ShowCHinese(54,3,13);//●
			OLED_ShowCHinese(72,3,13);//  ●
			OLED_ShowCHinese(90,3,13);//    ●
			DelayMs(200);
		}
		Display_Init();//初始主界面
		
			Buzzer_OFF();
		

			
	}
	EXTI_ClearITPendingBit(EXTI_Line6);
}
