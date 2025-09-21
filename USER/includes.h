#ifndef __INCLUDES_H__
#define __INCLUDES_H__

#include <string.h>
#include <stdlib.h>
#include <stdarg.h>
#include <ctype.h>
#include <math.h>
#include <stdbool.h>

#include "sys.h"
#include "delay.h"
#include "usart.h"
#include "led.h"
#include "beep.h"
#include "mq2.h"
#include "dht11.h"
#include "BH1750.h"
#include "motor.h"
#include "keyboard.h"
#include "oled.h"
#include "FreeRTOS.h"
#include "cjson.h"
#include "task.h"
#include "esp8266.h"
#include "esp8266_mqtt.h"

#include "spi.h"
#include "w25q16.h"
#include "rtc.h"
//#include "bmp.h"

#include "semphr.h"//互斥量
#include "queue.h"//消息队列
#include "event_groups.h"//事件标志组


/* 消息队列句柄 */
extern SemaphoreHandle_t g_mutex_printf;
extern QueueHandle_t g_queue_usart;
extern QueueHandle_t g_queue_mqtt;

#define EVENT_PASSWORD_OPEN		0x01
#define EVENT_MQTT_OPEN			0x02
#define EVENT_MQTT_CLOSE        0x04

//w25q16存储密码相关地址与密码长度
#define PASSWORD_ADDRESS 0x08010000  // 存储密码的地址
#define PASSWORD_LENGTH 6           // 密码长度

extern void dgb_printf_safe(const char *format, ...);

#endif
