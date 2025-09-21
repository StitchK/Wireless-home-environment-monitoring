#ifndef __ES8266_MQTT_H
#define __ES8266_MQTT_H

#include "stm32f4xx.h"



//�˴��ǰ����Ʒ������ĵ�½����-------------------------------------ע���޸�Ϊ�Լ����Ʒ����豸��Ϣ��������
#define MQTT_BROKERADDRESS 		"a1epvosDjK9.iot-as-mqtt.cn-shanghai.aliyuncs.com"
#define MQTT_CLIENTID 			"0001|securemode=3,signmethod=hmacsha1|"
#define MQTT_USARNAME 			"device0&a1epvosDjK9"
#define MQTT_PASSWD 			"E44D6DFA405E4FD326D47CD7F79C3EF72C78F5C5"
#define	MQTT_PUBLISH_TOPIC 		"/sys/a1epvosDjK9/device0/thing/event/property/post"
#define MQTT_SUBSCRIBE_TOPIC 	"/sys/a1epvosDjK9/device0/thing/service/property/set"


#define BYTE0(dwTemp)       (*( char *)(&dwTemp))
#define BYTE1(dwTemp)       (*((char *)(&dwTemp) + 1))
#define BYTE2(dwTemp)       (*((char *)(&dwTemp) + 2))
#define BYTE3(dwTemp)       (*((char *)(&dwTemp) + 3))
	

//MQTT���ӷ�����
extern int32_t mqtt_connect(char *client_id,char *user_name,char *password);

//MQTT��Ϣ����
extern int32_t mqtt_subscribe_topic(char *topic,uint8_t qos,uint8_t whether);

//MQTT��Ϣ����
extern uint16_t mqtt_publish_data(char *topic, char *message, uint8_t qos);

//MQTT����������
extern void mqtt_send_heart(void);

extern int32_t esp8266_mqtt_init(void);

void mqtt_report_devices_status(float temperature,float humidity, float lux);

//void mqtt_report_devices_led_door_status(int door_status, int led_status);
void mqtt_report_devices_led_door_status(int door_status, int led_status,int smoke_status);


#endif
