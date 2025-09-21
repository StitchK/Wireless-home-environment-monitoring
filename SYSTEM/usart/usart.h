#ifndef __USART_H
#define __USART_H
#include "stdio.h"	
#include "stm32f4xx_conf.h"
#include "sys.h" 

extern volatile uint8_t  g_usart2_rx_buf[64];
extern volatile uint32_t g_usart2_rx_cnt;
extern volatile uint32_t g_usart2_rx_end;


extern void uart_init(u32 baud);

extern void usart2_init(uint32_t baud);

void usart3_init(uint32_t baud);

void usart3_send_str(char *str);

void usart3_send_bytes(uint8_t *buf,uint32_t len);


#endif


