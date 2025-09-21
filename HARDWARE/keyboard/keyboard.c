#include "includes.h"

//GPIO初始化的结构体
static GPIO_InitTypeDef  GPIO_InitStructure;
//NVIC初始化的结构体
static NVIC_InitTypeDef   NVIC_InitStructure;
static USART_InitTypeDef 	USART_InitStructure;

void key_board_init(void)
{
    //使能端口A的硬件时钟，就是对端口A供电
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
    
    //使能端口C的硬件时钟，就是对端口C供电
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOC, ENABLE);
    
    //使能端口D的硬件时钟，就是对端口D供电
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOD, ENABLE);
    
    //使能端口E的硬件时钟，就是对端口E供电
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOE, ENABLE);
    
    //PD6 PD7 PC6 PC8      //PC11 PE5 PA6 PG9
	//使用GPIO_Init来配置引脚
	GPIO_InitStructure.GPIO_Mode=GPIO_Mode_OUT;        //输出模式
	GPIO_InitStructure.GPIO_OType=GPIO_OType_PP;       //推挽输出模式,默认的
	GPIO_InitStructure.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_7; //指定第6 7根引脚
	GPIO_InitStructure.GPIO_Speed=GPIO_High_Speed;     //高速，但是功耗是最高
	GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_NOPULL;  //无需上下拉（亦可使能下拉电阻）
	GPIO_Init(GPIOD,&GPIO_InitStructure);              //D口
    
    GPIO_InitStructure.GPIO_Pin=GPIO_Pin_6|GPIO_Pin_8; //指定第6 8根引脚
    GPIO_Init(GPIOC,&GPIO_InitStructure);              //C口
    
    
	/* 矩阵键盘输入模式必须使能内部上拉电阻，引脚悬空的时候为固定的高电平 */
	GPIO_InitStructure.GPIO_PuPd  = GPIO_PuPd_UP;	   //上拉
    GPIO_InitStructure.GPIO_Mode=GPIO_Mode_IN;         //输入模式
    GPIO_InitStructure.GPIO_Pin=GPIO_Pin_11 | GPIO_Pin_12 | GPIO_Pin_13 | GPIO_Pin_14;            //指定第6根引脚
    GPIO_Init(GPIOD,&GPIO_InitStructure);              //D口
    
}

char get_key_board(void)//获取按键
{
    //PD6 PD7 PC6 PC8      
    PDout(6) = 0;
    PDout(7) = 1;
    PCout(6) = 1;
    PCout(8) = 1;
    delay_ms(2);
	
    //PD11 PD12 PD13 PD14
    if( PDin(11) == 0 ) return '1';
    else if( PDin(12) == 0 ) return '2';
    else if( PDin(13) == 0 ) return '3';
    else if( PDin(14) == 0 ) return 'A';
    
    PDout(6) = 1;
    PDout(7) = 0; 
    PCout(6) = 1; 
    PCout(8) = 1;
    delay_ms(2);

    //PD11 PD12 PD13 PD14
    if( PDin(11) == 0 ) return '4'; 
    else if( PDin(12) == 0 ) return '5';
    else if( PDin(13) == 0 ) return '6'; 
    else if( PDin(14) == 0 ) return 'B';
    
    PDout(6) = 1;
    PDout(7) = 1; 
    PCout(6) = 0; 
    PCout(8) = 1;
    delay_ms(2);
    //PD11 PD12 PD13 PD14
    if( PDin(11) == 0 ) return '7'; 
    else if( PDin(12) == 0 ) return '8'; 
    else if( PDin(13) == 0 ) return '9'; 
    else if( PDin(14) == 0 ) return 'C';
    
    PDout(6) = 1;
    PDout(7) = 1; 
    PCout(6) = 1; 
    PCout(8) = 0;
    delay_ms(2);
    //PC11 PE5 PA6 PG9
    if( PDin(11) == 0 ) return '*'; 
    else if( PDin(12) == 0 ) return '0'; 
    else if( PDin(13) == 0 ) return '#'; 
    else if( PDin(14) == 0 ) return 'D';
    
    return 'N';
}




