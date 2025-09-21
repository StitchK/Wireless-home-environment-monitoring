#include "includes.h" 

void LED_Init(void)
{    	 
	GPIO_InitTypeDef  GPIO_InitStructure;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);	//使能GPIOA时钟

	//GPIOA6,A7初始化设置
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_6 | GPIO_Pin_7;	//6号和7号引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;			//普通输出模式
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;			//推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_100MHz;		//100MHz
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;			//上拉
	GPIO_Init(GPIOA, &GPIO_InitStructure);					//初始化GPIO
	GPIO_SetBits(GPIOA,GPIO_Pin_6 | GPIO_Pin_7);			//GPIOA6,A7设置高，灯灭
}

void led_on(void)
{
	PAout(6)=0;
	PAout(7)=0;
}

void led_off(void)
{
	PAout(6)=1;
	PAout(7)=1;
}


