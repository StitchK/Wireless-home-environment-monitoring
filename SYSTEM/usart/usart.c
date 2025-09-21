#include "includes.h"

volatile uint8_t g_usart2_rx_buf[64];
volatile uint32_t g_usart2_rx_cnt = 0;
volatile uint32_t g_usart2_rx_end = 0;
volatile int g_brace_level = 0;

// 加入以下代码,支持printf函数,而不需要选择use MicroLIB

#pragma import(__use_no_semihosting)

// 标准库需要的支持函数
struct __FILE
{
	int handle;
};

FILE __stdout;

// 定义_sys_exit()以避免使用半主机模式
void _sys_exit(int x)
{
	x = x;
}
// 重定义fputc函数
int fputc(int ch, FILE *f)
{
	while ((USART1->SR & 0X40) == 0)
		; // 循环发送,直到发送完毕
	USART1->DR = (u8)ch;
	return ch;
}

void _ttywrch(int ch)
{
	ch = ch;
}

// 初始化IO 串口1
// bound:波特率
void uart_init(u32 baud)
{
	// GPIO端口设置
	GPIO_InitTypeDef GPIO_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;

	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);  // 使能GPIOA时钟
	RCC_APB2PeriphClockCmd(RCC_APB2Periph_USART1, ENABLE); // 使能USART1时钟

	// 串口1对应引脚复用映射
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource9, GPIO_AF_USART1);  // GPIOA9复用为USART1
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource10, GPIO_AF_USART1); // GPIOA10复用为USART1

	// USART1端口配置
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_9 | GPIO_Pin_10; // GPIOA9与GPIOA10
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;			// 复用功能
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;		// 速度50MHz
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;			// 推挽复用输出
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_UP;			// 上拉
	GPIO_Init(GPIOA, &GPIO_InitStructure);					// 初始化PA9，PA10

	// USART1 初始化设置
	USART_InitStructure.USART_BaudRate = baud;										// 波特率设置
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;						// 字长为8位数据格式
	USART_InitStructure.USART_StopBits = USART_StopBits_1;							// 一个停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;								// 无奇偶校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // 无硬件数据流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;					// 收发模式
	USART_Init(USART1, &USART_InitStructure);										// 初始化串口1

	USART_Cmd(USART1, ENABLE); // 使能串口1

	// USART_ClearFlag(USART1, USART_FLAG_TC);

	USART_ITConfig(USART1, USART_IT_RXNE, ENABLE); // 开启相关中断

	// Usart1 NVIC 配置
	NVIC_InitStructure.NVIC_IRQChannel = USART1_IRQn;		  // 串口1中断通道
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 6; // 抢占优先级6
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 3;		  // 子优先级3
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;			  // IRQ通道使能
	NVIC_Init(&NVIC_InitStructure);							  // 根据指定的参数初始化VIC寄存器、
}

void usart2_init(uint32_t baud)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	USART_InitTypeDef USART_InitStructure;
	// 使能端口A硬件时钟
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);

	// 使能串口A硬件时钟
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART2, ENABLE);

	// 配置PA2、PA3为复用功能引脚
	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_2 | GPIO_Pin_3;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;
	GPIO_InitStructure.GPIO_Speed = GPIO_High_Speed;
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;
	GPIO_Init(GPIOA, &GPIO_InitStructure);

	// 将PA2、PA3连接到USART2的硬件
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource2, GPIO_AF_USART2);
	GPIO_PinAFConfig(GPIOA, GPIO_PinSource3, GPIO_AF_USART2);

	// 配置USART1的相关参数：波特率、数据位、校验位
	USART_InitStructure.USART_BaudRate = baud;										// 波特率
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;						// 8位数据位
	USART_InitStructure.USART_StopBits = USART_StopBits_1;							// 1位停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;								// 无奇偶校验
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // 无硬件流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;					// 允许串口发送和接收数据
	USART_Init(USART2, &USART_InitStructure);

	// 使能串口接收到数据触发中断
	USART_ITConfig(USART2, USART_IT_RXNE, ENABLE);

	NVIC_InitStructure.NVIC_IRQChannel = USART2_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	// 使能串口2工作
	USART_Cmd(USART2, ENABLE);
}

void usart3_init(uint32_t baud)
{
	GPIO_InitTypeDef GPIO_InitStructure;
	NVIC_InitTypeDef NVIC_InitStructure;
	USART_InitTypeDef USART_InitStructure;

	// 使能端口B的硬件时钟，就是对端口A供电
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

	// 使能串口硬件时钟，就是对串口3供电
	RCC_APB1PeriphClockCmd(RCC_APB1Periph_USART3, ENABLE);

	GPIO_InitStructure.GPIO_Pin = GPIO_Pin_10 | GPIO_Pin_11; // 10 11号引脚
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF;			 // 复用功能模式，重新使用该引脚实现其他功能
	GPIO_InitStructure.GPIO_OType = GPIO_OType_PP;			 // Push Pull（推挽输出模式） GPIO_OType_OD（Open Drain，开漏模式）
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_2MHz;		 // 速度越高，响应时间越短，但是功耗越高。
	GPIO_InitStructure.GPIO_PuPd = GPIO_PuPd_NOPULL;		 // 不需要使能上下拉电阻
	GPIO_Init(GPIOB, &GPIO_InitStructure);

	// 指定该引脚实现哪个功能
	GPIO_PinAFConfig(GPIOB, GPIO_PinSource10, GPIO_AF_USART3);
	GPIO_PinAFConfig(GPIOB, GPIO_PinSource11, GPIO_AF_USART3);

	USART_InitStructure.USART_BaudRate = baud;
	USART_InitStructure.USART_WordLength = USART_WordLength_8b;						// 8位数据位
	USART_InitStructure.USART_StopBits = USART_StopBits_1;							// 1位停止位
	USART_InitStructure.USART_Parity = USART_Parity_No;								// 无校验位
	USART_InitStructure.USART_HardwareFlowControl = USART_HardwareFlowControl_None; // 无硬件流控制
	USART_InitStructure.USART_Mode = USART_Mode_Rx | USART_Mode_Tx;					// 支持收发
	USART_Init(USART3, &USART_InitStructure);

	// 接收到1个字节就触发中断
	USART_ITConfig(USART3, USART_IT_RXNE, ENABLE);

	/* Enable the USARTx Interrupt */
	NVIC_InitStructure.NVIC_IRQChannel = USART3_IRQn;
	NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY;
	NVIC_InitStructure.NVIC_IRQChannelSubPriority = 0;
	NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
	NVIC_Init(&NVIC_InitStructure);

	/* Enable USART，使能串口3工作 */
	USART_Cmd(USART3, ENABLE);
}

void usart3_send_str(char *str)
{
	char *p = str;

	while (*p != '\0')
	{
		USART_SendData(USART3, *p);

		p++;

		// 等待数据发送成功
		while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET)
			;
		USART_ClearFlag(USART3, USART_FLAG_TXE);
	}
}

void usart3_send_bytes(uint8_t *buf, uint32_t len)
{
	uint8_t *p = buf;

	while (len--)
	{
		USART_SendData(USART3, *p);

		p++;

		// 等待数据发送成功
		while (USART_GetFlagStatus(USART3, USART_FLAG_TXE) == RESET)
			;
		USART_ClearFlag(USART3, USART_FLAG_TXE);
	}
}

uint8_t g_usart1_buf[32] = {0};

// 串口1中断服务程序
void USART1_IRQHandler(void)
{
	uint8_t d;
	static uint32_t i = 0;

	if (USART_GetITStatus(USART1, USART_IT_RXNE) != RESET)
	{
		// 接收串口数据
		d = USART_ReceiveData(USART1);

		g_usart1_buf[i++] = d;

		if (d == '#' || i >= sizeof(g_usart1_buf))
		{

			xQueueSendFromISR(g_queue_usart, g_usart1_buf, NULL);

			i = 0;

			memset(g_usart1_buf, 0, sizeof g_usart1_buf);
		}

		// 清空串口接收中断标志位
		USART_ClearITPendingBit(USART1, USART_IT_RXNE);
	}
}

/**
 * @brief	串口2中断服务函数
 * @param 	None
 * @return None
 */
void USART2_IRQHandler(void)
{
	uint8_t d;
	uint32_t ulReturn;

	/* 进入临界段，临界段可以嵌套 */
	ulReturn = taskENTER_CRITICAL_FROM_ISR();

	// 检测是否接收到数据
	if (USART_GetITStatus(USART2, USART_IT_RXNE) == SET)
	{
		d = USART_ReceiveData(USART2);

#if 0		
		USART_SendData(USART1,d);
		while(USART_GetFlagStatus(USART1,USART_FLAG_TXE)==RESET);
#endif

		if (g_usart2_rx_cnt < sizeof(g_usart2_rx_buf))
			g_usart2_rx_buf[g_usart2_rx_cnt++] = d;

		// 清空标志位，可以响应新的中断请求
		USART_ClearITPendingBit(USART2, USART_IT_RXNE);
	}

	/* 退出临界段 */
	taskEXIT_CRITICAL_FROM_ISR(ulReturn);
}

void USART3_IRQHandler(void)
{
	uint8_t d = 0;
	BaseType_t xHigherPriorityTaskWoken = pdFALSE;

	// 检测是否接收到数据
	if (USART_GetITStatus(USART3, USART_IT_RXNE) != RESET)
	{
		d = USART_ReceiveData(USART3);

		if (g_esp8266_rx_cnt < sizeof(g_esp8266_rx_buf))
		{
			g_esp8266_rx_buf[g_esp8266_rx_cnt++] = d;
		}
		else
		{
			if (xQueueSendFromISR(g_queue_mqtt, g_esp8266_rx_buf, NULL) == pdPASS)
			{
				g_esp8266_rx_cnt = 0; // 重置计数器
			}
		}
		// 更新括号层级
		if (d == '{')
		{
			g_brace_level++;
		}
		else if (d == '}')
		{
			g_brace_level--;
			if (g_brace_level < 0)
				g_brace_level = 0; // 容错处理
		}

		if (d == '}' && g_brace_level == 0)
		{
			if (xQueueSendFromISR(g_queue_mqtt, g_esp8266_rx_buf, NULL) == pdPASS)
			{
				g_esp8266_rx_cnt = 0; // 提交成功后重置
				g_brace_level = 0;
			}
			else
			{
				// 队列满时的处理（可记录错误）
				printf("Queue Full! Data Lost.\n");
			}
		}

#if EN_DEBUG_ESP8266
		// 将接收到的数据返发给PC（调试用）
		USART_SendData(USART1, d);
		while (USART_GetFlagStatus(USART1, USART_FLAG_TXE) == RESET)
			;
#endif

		// 清空标志位，可以响应新的中断请求
		USART_ClearITPendingBit(USART3, USART_IT_RXNE);
	}

	portYIELD_FROM_ISR(xHigherPriorityTaskWoken);
}
