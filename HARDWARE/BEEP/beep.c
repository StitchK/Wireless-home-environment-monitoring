#include "includes.h"

void beep_init(void)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	
	//使能端口A的硬件时钟,就是对端口A供电
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2;//9号引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_OUT;//输出模式
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;//PUsh Pull(推挽输出模式) 
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz; //速度越高，响应时间越短，但是功耗越高
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;//不需要使能上下拉电阻
	GPIO_Init(GPIOA, &GPIO_InitStructure);
	PAout(2)=0;

}

void beep_on(void)
{
	PAout(2)=1;
}

void beep_off(void)
{
	PAout(2)=0;
}
