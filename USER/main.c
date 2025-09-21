#include "includes.h"

static TaskHandle_t app_task_init_handle = NULL;					//初始化
static TaskHandle_t app_task_usart_handle = NULL;					//串口1用于测试
static TaskHandle_t app_task_dht11_handle = NULL;					//温湿度传感器
static TaskHandle_t app_task_mq2_handle = NULL;						//烟雾浓度传感器
static TaskHandle_t app_task_bh1750_handle = NULL;					//光强传感器
static TaskHandle_t app_task_esp8266_handle = NULL;  				//热点连接、mqtt连接
static TaskHandle_t app_task_json_handle = NULL;  					//json解析
static TaskHandle_t app_task_motor_handle = NULL; 					//门锁
static TaskHandle_t app_task_keyboard_test_handle = NULL;			//矩阵键盘测试
static TaskHandle_t app_task_oled_test_handle = NULL;			//oled测试
static TaskHandle_t app_task_w25q16_test_handle = NULL;			//FLASH存储测试
static TaskHandle_t app_task_oled_handle = NULL;			//菜单页面，用于修改密码、查看密码
static TaskHandle_t app_task_menu_handle = NULL;			//菜单页面，用于修改密码、查看密码


SemaphoreHandle_t g_mutex_printf;//输出语句用互斥量，安全输出
SemaphoreHandle_t g_mutex_motor;//门锁用互斥量，避免密码跟app同时点击开锁
SemaphoreHandle_t g_mutex_oled;//oled互斥锁
//SemaphoreHandle_t g_mutex_keyboard;//键盘互斥量

QueueHandle_t g_queue_usart;//串口消息队列，用于获取串口数据
QueueHandle_t g_queue_mqtt;//mqtt消息队列

EventGroupHandle_t g_door_event_group;//事件标志组，用于门锁开关


/* 任务1 */ 
static void app_task_init(void* pvParameters);  //初始化任务

/* 任务2 */  
static void app_task_usart(void* pvParameters); //串口数据处理

static void app_task_mq2(void* pvParameters);
static void app_task_dht11(void* pvParameters);
static void app_task_bh1750(void* pvParameters);

static void app_task_esp8266(void* pvParameters);
static void app_task_json(void* pvParameters);

static void app_task_motor(void* pvParameters);
static void app_task_keyboard_test(void* pvParameters);
static void app_task_oled_test(void* pvParameters);
static void app_task_w25q16_test(void* pvParameters);
static void app_task_oled(void* pvParameters);
static void app_task_menu(void* pvParameters);


static float g_temp, g_humi, lux;
static int is_first=0;
static int g_door,g_led,g_smoke;
static float voltage, lpg_ppm, ch4_ppm, h2_ppm;

//要写入到W25Q16的字符串数组
const u8 PASS_Buffer[]={"password can save here"};
const u8 TEXT2_BUF[]={"123456"};
#define PASS_SIZE sizeof(TEXT2_BUF)	


struct task_status
{
	uint32_t task_keyboard : 1;
	uint32_t task_dht11 : 1;
	uint32_t task_bh1750 : 1;
	uint32_t task_mq2 : 1;
	uint32_t task_json : 1;
	uint32_t task_motor : 1;
};


struct task_status g_task_sta;

void dgb_printf_safe(const char *format, ...)
{

	va_list args;
	va_start(args, format);

	/* 获取互斥信号量 */
	xSemaphoreTake(g_mutex_printf, portMAX_DELAY);

	vprintf(format, args);

	/* 释放互斥信号量 */
	xSemaphoreGive(g_mutex_printf);

	va_end(args);
}

int main(void)
{

	/* 设置系统中断优先级分组4，几乎所有RTOS只支持抢占优先级，当前是16级抢占优先级 */
	NVIC_PriorityGroupConfig(NVIC_PriorityGroup_4);
	
	/* 系统定时器中断频率为configTICK_RATE_HZ */
	SysTick_Config(SystemCoreClock/configTICK_RATE_HZ);									
	
	/* 初始化串口1 */
	uart_init(115200);   
	//usart3_init(9600);    //蓝牙模块不用了,串口三改成用esp8266 WiFi模块
	
	
	
	/* 创建app_task_init任务 */
	xTaskCreate(app_task_init,"app_task_init",512,NULL,4,&app_task_init_handle);	/* 任务控制块指针 */ 
			    
	//xTaskCreate(app_task4,"app_task4",512,NULL,5,&app_task4_handle);

	/* 手动开启任务调度 */
	vTaskStartScheduler(); 
			  
			  
	while(1);

}
static void app_task_init(void* pvParameters)//初始化函数
{
	//创建互斥锁
	g_mutex_printf = xSemaphoreCreateMutex();
	g_mutex_motor = xSemaphoreCreateMutex();
	g_mutex_oled = xSemaphoreCreateMutex();

	// 创建消息队列，队列长度为5，元素大小为32字节
	g_queue_usart = xQueueCreate(5, 32);
	
	g_queue_mqtt = xQueueCreate(10, 350); // 10 为队列长度，根据需要调整
	
	g_door_event_group=xEventGroupCreate();
	
	//g_door=0,g_led=0,g_smoke=0;
	
	dgb_printf_safe("[app_task_init][info]: create success\r\n");
	/* 进入临界区，实际上会停止内核调度还有关闭中断 */
//	taskENTER_CRITICAL();
	
	//灯初始化
	LED_Init();
	beep_init();
	// adc初始化，用于MQ2测量烟雾浓度
	ADC1_Init();
	//温湿度模块初始化
	dht11_init();
	//光照强度初始化
	BH1750_Init();
	//门锁初始化
	motor_init();
	//矩阵键盘初始化
	key_board_init();
	//初始化OLED屏幕
	OLED_Init();	
	rtc_init();


	// 初始化 W25Q16
	//delay_init(168);     //初始化延时函数
	W25QXX_Init();			//W25QXX初始化
	
	dgb_printf_safe("[app_task_init][info]: init success!\r\n");
	
	xTaskCreate(app_task_usart, "app_task_usart", 512, NULL, 5, &app_task_usart_handle);
	
	xTaskCreate(app_task_dht11,"app_task_dht11",512,NULL,4,&app_task_dht11_handle);
	
	xTaskCreate(app_task_mq2,"app_task_mq2",512,NULL,4,&app_task_mq2_handle);
	
	xTaskCreate(app_task_bh1750, "app_task_bh1750", 512, NULL, 5, &app_task_bh1750_handle);
	
	xTaskCreate(app_task_esp8266, "app_task_esp8266", 512, NULL, 5, &app_task_esp8266_handle);
	
	xTaskCreate(app_task_json,"app_task_json",512,NULL,4,&app_task_json_handle);
	
	xTaskCreate(app_task_motor,"app_task_motor",512,NULL,4,&app_task_motor_handle);
	
//	xTaskCreate(app_task_keyboard_test,"app_task_keyboard_test",512,NULL,4,&app_task_keyboard_test_handle);
	
//	xTaskCreate(app_task_oled_test,"app_task_oled_test",512,NULL,4,&app_task_oled_test_handle);
	
	xTaskCreate(app_task_menu,"app_task_menu",512,NULL,4,app_task_menu_handle);
	
	xTaskCreate(app_task_oled,"app_task_oled",512,NULL,4,&app_task_oled_handle);
	
//	xTaskCreate(app_task_w25q16_test,"app_task_w25q16_test",512,NULL,4,&app_task_w25q16_test_handle);
	
	/* 退出临界区，实际上恢复内核调度还有打开中断 */
//	taskEXIT_CRITICAL();

	vTaskSuspend(app_task_oled_handle);

	// 当初始化所有完毕，当前任务要删除，释放占用的内存空间
	vTaskDelete(NULL);
	
}   

static void app_task_usart(void* pvParameters)
{
	uint8_t buf[32] = {0};
	for(;;)//while(1)
	{
		xQueueReceive(g_queue_usart, buf, portMAX_DELAY);
		
		dgb_printf_safe("recive %s \r\n",buf);
	}
} 



/*温湿度模块*/
static void app_task_dht11(void *pvParameters)
{
	
	uint8_t dht11_data[5] = {0};
	int32_t rt;
//	int i = 0;
//	float avg_temp = 0;
//	float avg_humi = 0;
	
	dgb_printf_safe("[app_task_dht11][create]: success\r\n");

	while (1)
	{

		rt = dht11_read_data(dht11_data);

		if (rt == 0)
		{
			//dgb_printf_safe("[app_task_dht11][info]: H:%d.%d T:%d.%d\r\n", dht11_data[0], dht11_data[1], dht11_data[2], dht11_data[3]);
			g_temp = dht11_data[2] + dht11_data[3] * 0.1f;
			g_humi = dht11_data[0] + dht11_data[1] * 0.1f;
		}
		
		//dgb_printf_safe("rt=%d\r\n",rt);
		
//		avg_temp += g_temp;
//		avg_humi += g_humi;
//		
//		i++;
//		
//		if(i == 100)
//		{
//			g_temp = avg_temp/100.0;
//			g_humi = avg_humi/100.0;
//			
//			i = 0;
//		}

		delay_ms(2000);
	}
}


/*mq2模块测甲烷，丁烷，氢气*/
static void app_task_mq2(void *pvParameters)
{
	float Ro, Rs, rs_ro,warn_val;
	warn_val = 20000;
	//dgb_printf_safe("app_task_mq2 start\r\n\r\n");
	/*
	if (mq2_sleep)
	{
		vTaskSuspend(NULL);
	}
	*/
	//dgb_printf_safe("app_task_mq2 running\r\n\r\n");

	Ro = Calibrate_Ro();

	while (1)
	{
		delay_ms(3000);
		voltage = Read_Sensor_Voltage();
		Rs = Calculate_RsRo(voltage);
		rs_ro = Rs / Ro;
		Gas_Concentration_Calculate(rs_ro, &lpg_ppm, &ch4_ppm, &h2_ppm);
		{
			//dgb_printf_safe("Voltage: %.2fV, LPG: %.1fppm, CH4: %.1fppm, H2: %.1fppm\r\n", voltage, lpg_ppm, ch4_ppm, h2_ppm);
			if(ch4_ppm >= warn_val)
			{
				dgb_printf_safe("The smoke concentration exceeds the standard!\r\n");
				led_on();
				beep_on();
				dgb_printf_safe("led on!\r\n");
				dgb_printf_safe("beep on!\r\n");
				mqtt_report_devices_led_door_status(0,1,1);//(门锁状态、led灯状态、烟雾是否浓度超标)
			}
		}
	}
}


void app_task_esp8266(void *arg)
{
	uint32_t delay_1ms_cnt = 0;
//	vTaskSuspend(app_task_oled_handle);
	
	
	OLED_Clear();
	OLED_ShowString(0,2,"Net connecting..",16);

	while (esp8266_mqtt_init())
	{
		dgb_printf_safe("esp8266_mqtt_init ...");

		delay_ms(1000);
	}

	// dht11_sleep = 0;
	// mq2_sleep = 0;
	//  bh1750_sleep = 0;
	g_task_sta.task_json = 1;

	// vTaskResume(app_task_dht11_handle);
	// vTaskResume(app_task_mq2_handle);
	//  vTaskResume(app_task_bh1750_handle);
	vTaskResume(app_task_json_handle);
	vTaskResume(app_task_oled_handle);

	while (1)
	{
		delay_1ms_cnt++;
		delay_ms(1);

		// 3秒时间到达
		if ((delay_1ms_cnt % 3000) == 0)
		{
			if (g_temp != 0 || g_humi != 0 || lux != 0)
			{
				// 上报设备状态
				mqtt_report_devices_status(g_temp, g_humi, lux);//(温度、湿度、光照强度)
				//dgb_printf_safe("tem、hum、lux is the last data\r\n");
				if(is_first==0)
				{
					//app初始化上报数据为一切正常
					mqtt_report_devices_led_door_status(0,0,0);//(门锁状态、led灯状态、烟雾是否浓度超标)
					dgb_printf_safe("status fitst report success!\r\n");
					is_first=1;
				}
			}
			//dgb_printf_safe("door、led、smoke is the last data\r\n");
		}

		// 60秒时间到达
		if ((delay_1ms_cnt % 60000) == 0)
		{
			/*
				设备端在保活时间间隔内(保护时间在mqtt_connect设置为60s)，至少需要发送一次报文，包括ping请求。
				连接保活时间的取值范围为30秒~1200秒。建议取值300秒以上。
				从物联网平台发送CONNACK响应CONNECT消息时，开始心跳计时。收到PUBLISH、SUBSCRIBE、PING或 PUBACK消息时，会重置计时器。
			*/
			// 发送心跳包，过于频繁发送心跳包，服务器将会持续一段时间不发送响应信息[可选]
			mqtt_send_heart();
		}
	}
}

/*光强度检测，超过多少可以执行其他动作，相对准确，范围在0到3000*/
static void app_task_bh1750(void *pvParameters)
{
	// BH1750初始化序列
	BH1750_WriteCmd(BHPowOn);
	BH1750_WriteCmd(BHModeH1);
	delay_ms(180); // 必须等待首次测量完成，才能进行后续测量

	while (1)
	{
		uint16_t raw = BH1750_ReadData();
		if (raw != 0xFFFF)
		{ // 有效数据检查
			lux = raw / 1.2f;
			//dgb_printf_safe("Illuminance: %.2f lx\r\n", lux);
		}
		delay_ms(2000);
	}
}


void mqtt_cjson_parse(char *pbuf)
{
	cJSON *json, *json_params, *json_id, *json_tem, *json_method, *json_hum, *json_lux, *json_led,*json_door,*json_smoke;

	char *p = pbuf;

	dgb_printf_safe("%s\r\n", p);
	// 解析数据包
	json = cJSON_Parse(p);
	if (!json)
	{
		cJSON_Delete(json);
		json = NULL;
		return;
	}

	// 根据method键获取值
	json_method = cJSON_GetObjectItem(json, "method");
	if (json_method->type == cJSON_String)
	{
		dgb_printf_safe("method:%s\r\n", json_method->valuestring);
	}

	json_id = cJSON_GetObjectItem(json, "id");
	if (json_id->type == cJSON_String)
	{
		dgb_printf_safe("id:%s\r\n", json_id->valuestring);
	}

	json_params = cJSON_GetObjectItem(json, "params");
	if (json_params)
	{
		json_tem = cJSON_GetObjectItem(json_params, "temperature");
		if (json_tem->type == cJSON_Number)
		{
			dgb_printf_safe("led1:%d\r\n", json_tem->valueint);
		}

		json_hum = cJSON_GetObjectItem(json_params, "Humidity");
		if (json_hum->type == cJSON_Number)
		{
			dgb_printf_safe("switch_led_g:%d\r\n", json_hum->valueint);
		}

		
		
		
		json_led = cJSON_GetObjectItem(json_params, "LightSwitch");//json解析灯开关，按键按下开则开灯，关则关灯
		if (json_led->type == cJSON_Number)
		{
			dgb_printf_safe("switch_led_b:%d\r\n", json_led->valueint);
			if (json_led->valueint == 1)
			{
				dgb_printf_safe("led turn on!\r\n");
				g_led=1;
				led_on();
				delay_ms(10);
			}
			if (json_led->valueint == 0)
			{
				dgb_printf_safe("led turn off!\r\n");
				g_led=0;
				led_off();
				if(PAout(2) == 1)
				{
					beep_off();
					mqtt_report_devices_led_door_status(0,0,0);
				}
				delay_ms(10);
			}
		}
		
		
		
		json_door = cJSON_GetObjectItem(json_params, "LockState");//json解析门锁
		if (json_door->type == cJSON_Number)
		{
			dgb_printf_safe("switch_door_b:%d\r\n", json_led->valueint);
			if (json_door->valueint == 1)
			{
				//dgb_printf_safe("door open!\r\n");
				xEventGroupSetBits(g_door_event_group, EVENT_MQTT_OPEN);
				delay_ms(10);
			}
			if (json_door->valueint == 0)
			{
				//dgb_printf_safe("door close!\r\n");
				xEventGroupSetBits(g_door_event_group, EVENT_MQTT_CLOSE);
				delay_ms(10);
			}
		}
		
		json_lux = cJSON_GetObjectItem(json_params, "LightLux");
		if (json_lux->type == cJSON_Number)
		{
			dgb_printf_safe("switch_dj:%d\r\n", json_lux->valueint);
		}
	}
	cJSON_Delete(json);
	json = NULL;
}


/*处理串口三通过消息队列传来的数据，并解析成json格式*/
void app_task_json(void *arg)
{
	uint8_t local_buf[350];
	char *json_data = NULL;
	int i = 0;

	if (g_task_sta.task_json == 0)
	{
		vTaskSuspend(NULL);
	}

	while (1)
	{
		xQueueReceive(g_queue_mqtt, local_buf, portMAX_DELAY);

		for (i = 0; i < 350; i++)
		{
			if (local_buf[i] == '{')
			{
				json_data = (char *)&local_buf[i];
				break;
			}
		}
		if (json_data != NULL)
		{
			dgb_printf_safe("json: %s\r\n", (char *)local_buf);
			mqtt_cjson_parse(json_data);
		}
	}
}


static void app_task_motor(void* pvParameters)//门锁逻辑
{
	EventBits_t eb = 0;
	while(1)
	{
		eb = xEventGroupWaitBits(g_door_event_group, EVENT_PASSWORD_OPEN | EVENT_MQTT_OPEN | EVENT_MQTT_CLOSE, pdTRUE, pdFALSE, portMAX_DELAY);
		
		if (eb & EVENT_PASSWORD_OPEN) {
			
			if(g_door==0)//若门未开则开门
			{
				/* 获取互斥信号量 */
				xSemaphoreTake(g_mutex_motor, portMAX_DELAY);
				
				motor_corotation_double_pos();
				dgb_printf_safe("door open from password\r\n");
				g_door=1;
				//mqtt_report_devices_led_door_status(g_door,g_led,g_smoke);//(门锁状态、led灯状态、烟雾是否浓度超标)
				/* 释放互斥信号量 */
				xSemaphoreGive(g_mutex_motor);
			}
			
			
//			//超时则自动关门，无需再次点击
//			for(int t=0;t<5000;t++)
//			{
//				
//			}
//			if(g_door==1)	
//			{
//				/* 获取互斥信号量 */
//				xSemaphoreTake(g_mutex_motor, portMAX_DELAY);
//				motor_corotation_double_rev();
//			
//				dgb_printf_safe("door close\r\n");
//				g_door=0;
//				mqtt_report_devices_led_door_status(g_door,g_led,g_smoke);//(门锁状态、led灯状态、烟雾是否浓度超标)
//				/* 释放互斥信号量 */
//				xSemaphoreGive(g_mutex_motor);
//			}
			
			
		}

		if (eb & EVENT_MQTT_OPEN) {
			if(g_door==0)//若门未开则开门
			{
				/* 获取互斥信号量 */
				xSemaphoreTake(g_mutex_motor, portMAX_DELAY);
				dgb_printf_safe("door open from MQTT!\r\n");
				motor_corotation_double_pos();
				g_door=1;
				//mqtt_report_devices_led_door_status(g_door,g_led,g_smoke);//(门锁状态、led灯状态、烟雾是否浓度超标)
				/* 释放互斥信号量 */
				xSemaphoreGive(g_mutex_motor);
			}
			
//			for(int t=0;t<5000;t++)
//			{
//				
//			}
//			
//			if(g_door==1)	
//			{
//				/* 获取互斥信号量 */
//				xSemaphoreTake(g_mutex_motor, portMAX_DELAY);
//				motor_corotation_double_rev();
//				g_door=0;
//				mqtt_report_devices_led_door_status(g_door,g_led,g_smoke);//(门锁状态、led灯状态、烟雾是否浓度超标)
//				dgb_printf_safe("door close\r\n");
//				/* 释放互斥信号量 */
//				xSemaphoreGive(g_mutex_motor);
//			}
		}

		if (eb & EVENT_MQTT_CLOSE) {
			if(g_door==1)
			{
				/* 获取互斥信号量 */
				xSemaphoreTake(g_mutex_motor, portMAX_DELAY);
				motor_corotation_double_rev();
				dgb_printf_safe("door close from MQTT\r\n");
				g_door=0;
				//mqtt_report_devices_led_door_status(g_door,g_led,g_smoke);//(门锁状态、led灯状态、烟雾是否浓度超标)
				/* 释放互斥信号量 */
				xSemaphoreGive(g_mutex_motor);
			}
		}
}


}

static void app_task_keyboard_test(void* pvParameters)//矩阵键盘测试
{
	uint32_t key_sta=0;
	char key_old=0;
	char key_cur=0;


	//使能端口A的硬件时钟，就是对端口A供电
	RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);
	
	delay_ms(500);

	dgb_printf_safe("This is key board test\r\n");
	
	while(1)
	{
		/* 使用状态机思想得到按键的状态 */
		switch(key_sta)
		{
			case 0://获取按下的按键
			{
				
				key_cur = get_key_board();	

				if(key_cur != 'N')
				{
					key_old = key_cur;
					key_sta=1;
				}
					
			
			}break;
			
			
			case 1://确认按下的按键
			{
				
				key_cur = get_key_board();	
					
				if((key_cur != 'N') && (key_cur == key_old))
				{
					printf("KEY %c Down\r\n",key_cur);
					
					key_sta=2;
				
				}
								
			
			}break;
		
			case 2://获取释放的按键
			{
				
				key_cur = get_key_board();	
					
				if(key_cur == 'N')
				{
					printf("KEY %c Up\r\n",key_old);
					
					key_sta=0;
					
					key_old =  'N';
				
				}
								
			
			}break;

			default:break;
		}

	}
}

static void app_task_oled_test(void* pvParameters)//oled测试页面
{
	OLED_Clear() ; 
	

	//x=0,y=0,"hello",16
	OLED_ShowString(0,0,"hello",16);

	//x=20,y=4,"wen",16
	OLED_ShowString(20,4,"Stitch",16);
	
	//x=30,y=2,"teacher",16
	OLED_ShowString(30,2,"kzh",16);	
	
	//x=30,y=6,"gec",12
	OLED_ShowString(30,6,"gec",12);	
	
	delay_ms(2000);
	
	//OLED_DrawBMP(0,0,128,8,BMP2);

	//x0=0 y0=0，显示的起始位置
	//x1=128,y1=8，显示的结束位置
	//BMP1，就是图片数据
	//OLED_DrawBMP(0,0,128,8,BMP1);
	
	delay_ms(5000);
	
	//OLED_Clear()  	; 

	//x0=30 y0=0，显示的起始位置
	//x1=94,y1=8，显示的结束位置
	//BMP1，就是图片数据
	//OLED_DrawBMP(30,0,94,8,BMP2);
	
	//while(1);
	
	OLED_Clear();
	while(1) 
	{		

			
		OLED_ShowCHinese(0,0,4);
		OLED_ShowCHinese(18,0,5);
		OLED_ShowCHinese(36,0,6);
		OLED_ShowCHinese(54,0,7);
			
		OLED_Clear();
		OLED_ShowString(20,4,"Stitch",16);

		delay_ms(5000);
		OLED_Clear();
	}	  
	
}

static void app_task_oled(void* pvParameters)//oled测试页面
{
	uint8_t buf[16] = {0};
	uint8_t str1[128] = {0};
	uint8_t str2[128] = {0};
	uint8_t str3[128] = {0};
	RTC_TimeTypeDef RTC_TimeStructure;
	OLED_Clear();
	//显示时间、温度、湿度、光照强度
	//两秒后显示各烟雾浓度
	while(1)
	{
		RTC_GetTime(RTC_Format_BCD, &RTC_TimeStructure);//获取时间

		/* 格式化字符串 */
		sprintf((char *)buf, "%02x:%02x:%02x", RTC_TimeStructure.RTC_Hours,
				RTC_TimeStructure.RTC_Minutes,
				RTC_TimeStructure.RTC_Seconds);
		
		sprintf((char *)str1, "temp:%.1f", g_temp);
		sprintf((char *)str2, "humi:%.1f%%",g_humi);
		sprintf((char *)str3, "Lux:%.1f", lux);
		//sprintf((char *)str2, "Voltage:%.2fV LPG:%.1fppm",voltage,lpg_ppm);
		//sprintf((char *)str3, "CH4:%.1fppm, H2:%.1fppm",ch4_ppm,h2_ppm);
		
		OLED_ShowString(0,0,buf,16);//显示时间
		OLED_ShowString(0,2,str1,16);
		OLED_ShowString(0,4,str2,16);
		OLED_ShowString(0,6,str3,16);
		
		// 延时 100 毫秒（确保时间更新频率）
        vTaskDelay(100 / portTICK_PERIOD_MS);
		
		//OLED_ShowString(0,2,str2,16);
		//OLED_ShowString(0,4,str3,16);
	}
}

static void app_task_w25q16_test(void* pvParameters)//FLASH存储读取测试
{
//	uint8_t mid,did;
//	uint8_t buf[64]={0};
//	uint32_t i;
//	
//	printf("This is spi flash test\r\n");
//	
//	
//	w25q16_read_id(&mid,&did);
//	
//	printf("mid=%02X did=%02X\r\n",mid,did);//读取到EF17就是正确
//	
//	//擦除扇区0
//	w25q16_erase_sector(0);
//	
//	//设置buf的内容全为"K"
//	memset(buf,'K',sizeof(buf));
//	
//	w25q16_page_program(0,buf,64);
//	
//	
//	memset(buf,0,sizeof(buf));

//	w25q16_read(0,buf,sizeof(buf));
//	
//	printf("read data at addr 0:");
//	
//	for(i=0; i<64; i++)
//	{
//		printf("%02X ",buf[i]);
//	
//	}
//	
//	printf("\r\n");
//	
//	while(1)
//	{

//		
//	}

	uint8_t key;
	uint16_t i=0;
	uint8_t datatemp[SIZE];
	uint32_t FLASH_SIZE;
	
 	dgb_printf_safe("This is spi test\r\n");
	dgb_printf_safe("ID: %02X\r\n",W25QXX_ReadID());	
	while(W25QXX_ReadID()!=W25Q16)								//检测不到W25Q16
	{
		dgb_printf_safe("ID: %02X\r\n",W25QXX_ReadID());
		dgb_printf_safe("W25Q16 Check Failed!\r\n");
		delay_ms(500);
		dgb_printf_safe("Please Check!\r\n");
		delay_ms(500);
	}
	dgb_printf_safe("W25Q16 Ready!\r\n"); 
	delay_ms(100);
	FLASH_SIZE=16*1024*1024;	//FLASH 大小为2M字节
	W25QXX_Read(datatemp,FLASH_SIZE-100,PASS_SIZE);					//从倒数第100个地址处开始,读出SIZE个字节
	dgb_printf_safe("The Data Readed Is:\r\n");	//提示传送完成
	dgb_printf_safe("%s\r\n",datatemp);					//显示读到的字符串
//	dgb_printf_safe("Start Write W25Q16....\r\n");
//	W25QXX_Write((u8*)PASS_BUF,FLASH_SIZE-100,SIZE);		//从倒数第100个地址处开始,写入SIZE长度的数据
//	dgb_printf_safe("W25Q16 Write Finished!\r\n");	//提示传送完成
//	dgb_printf_safe("Start Read W25Q16....\r\n");
//	W25QXX_Read(datatemp,FLASH_SIZE-100,SIZE);					//从倒数第100个地址处开始,读出SIZE个字节
//	dgb_printf_safe("The Data Readed Is:\r\n");	//提示传送完成
//	dgb_printf_safe("%s\r\n",datatemp);					//显示读到的字符串
	while(1)
	{ 
 				   
	}       


}


static void app_task_menu(void* pvParameters)//菜单页面，包括比对密码、更改密码、查看密码
{
	uint32_t key_sta=0;
	char key_old=0;
	char key_cur=0;
	int flag = 0; //flag为1则为修改密码，flag为2为显示密码，flag为3为退出
	int i = 0;
	int if_start = 0;
	int if_show_first = 0;
	int if_show_first1 = 0;
	int if_in_2 = 0;
	int if_in_1 = 0;
	char new_pass[64] = {0};
	char pass_compare[64] = {0};
	uint32_t FLASH_SIZE=16*1024*1024;	//FLASH 大小为2M字节;
	uint8_t datatemp[64];
	char data[64] = {0};
	
	//dgb_printf_safe("Click any key to start the password comparison\r\n");
	
	
	while(1)
	{
		switch(key_sta)
		{
			case 0://获取按下的按键
			{
				
				key_cur = get_key_board();	

				if(key_cur != 'N')
				{
					key_old = key_cur;
					key_sta=1;
				}
					
			
			}break;
			
			
			case 1://确认按下的按键
			{
				
				key_cur = get_key_board();	
					
				if((key_cur != 'N') && (key_cur == key_old))
				{
					if(flag == 2)//更改密码
					{
						//OLED_Clear();
						new_pass[i] = key_cur;
						i++;
						dgb_printf_safe("[PASSWORD] input: %s\r\n",new_pass);
						OLED_ShowString(0,0,"NEW PASSWORD:",16);
						OLED_ShowString(0,4,new_pass,16);
					}
					if(flag == 4)//比对密码
					{
						//OLED_Clear();
						pass_compare[i] = key_cur;
						i++;
						dgb_printf_safe("[PASSWORD] input: %s\r\n",pass_compare);
						OLED_ShowString(0,0,"PASSWORD INPUT:",16);
						OLED_ShowString(0,4,pass_compare,16);
					}
					
					if(key_cur == '2' && if_start == 1 && flag == 0)
					{
						flag = 2;
						if_in_2 = 1;
					}
					
					if(key_cur == '1' && if_start == 1 && flag == 0)
					{
						flag = 1;
						if_in_1 = 1;
					}
					
					if(if_start == 1 && if_show_first == 0 && if_in_2 == 1)
					{
						dgb_printf_safe("[PASSWORD CHANGE]:start\r\n");
						OLED_Clear();
						OLED_ShowString(0,0,"NEW PASSWORD:",16);
						if_show_first = 1;
					}
					
					if(if_start == 1 && if_show_first1 == 0 && if_in_1 == 1)
					{
						dgb_printf_safe("[PASSWORD SHOW]:\r\n");
						OLED_Clear();
						OLED_ShowString(0,0,"PASSWORD:",16);
						if_show_first1 = 1;
					}
					
					
					
					if(key_cur == '3' && if_start == 1 && if_in_1 == 0 && if_in_2 == 0)
					{
						flag = 3;
						dgb_printf_safe("EXIT\r\n");
					}
					
					if(key_cur == '*' && if_start == 0 && flag == 0)
					{
						vTaskSuspend(app_task_oled_handle);
						dgb_printf_safe("Please input your password:\r\n");
						OLED_Clear();
						OLED_ShowString(0,0,"PASSWORD INPUT:",16);
						flag = 4;
					}
					
					key_sta=2;
				
				}
								
			
			}break;
		
			case 2://获取释放的按键
			{
				
				key_cur = get_key_board();	
					
				if(key_cur == 'N')
				{
					key_sta=0;
					
					key_old =  'N';				
				}
								
			
			}break;

			default:break;
		}
			if(i == 6 && flag == 2 && if_in_2 == 1)//密码修改
			{
				dgb_printf_safe("[PASSWORD CHANGE]:success!\r\n");
//				dgb_printf_safe("[PASSWORD]:%s\r\n",new_pass);
				while(W25QXX_ReadID()!=W25Q16)								//检测不到W25Q16
				{
					dgb_printf_safe("ID: %02X\r\n",W25QXX_ReadID());
					dgb_printf_safe("W25Q16 Check Failed!\r\n");
					delay_ms(500);
					dgb_printf_safe("Please Check!\r\n");
					delay_ms(500);
				}
				dgb_printf_safe("W25Q16 Ready!\r\n"); 
				delay_ms(100);
				FLASH_SIZE=16*1024*1024;	//FLASH 大小为2M字节
				dgb_printf_safe("Start Write W25Q16....\r\n");
				W25QXX_Write((u8*)new_pass,FLASH_SIZE-100,PASS_SIZE);		//从倒数第100个地址处开始,写入sizeof(new_pass)长度的数据
				dgb_printf_safe("W25Q16 Write Finished!\r\n");	//提示传送完成
				dgb_printf_safe("Start Read W25Q16....\r\n");
				W25QXX_Read(datatemp,FLASH_SIZE-100,PASS_SIZE);					//从倒数第100个地址处开始,读出SIZE个字节
				dgb_printf_safe("The Data Readed Is:\r\n");	//提示传送完成
				dgb_printf_safe("[PASSWORD SAVE]:%s\r\n",datatemp);					//显示读到的字符串
				OLED_Clear();
				OLED_ShowString(0,0,"new pass:",16);
				OLED_ShowString(0,4,datatemp,16);
				
				memset(new_pass,0,sizeof(new_pass));
				delay_ms(1000);
				OLED_Clear();
				OLED_ShowString(0,0,"[1]:show pass",16);
				OLED_ShowString(0,2,"[2]:change pass",16);
				OLED_ShowString(0,4,"[3]:EXIT",16);
				dgb_printf_safe("[1]:Show current password   [2]:Change password   [3]:Exit \r\n");
				flag = 0;
				i = 0;
				if_show_first = 0;
				if_in_2 = 0;
			}
			
			if(i == 6 && flag == 4)//密码比对
			{
				while(W25QXX_ReadID()!=W25Q16)								//检测不到W25Q16
				{
					dgb_printf_safe("ID: %02X\r\n",W25QXX_ReadID());
					dgb_printf_safe("W25Q16 Check Failed!\r\n");
					delay_ms(500);
					dgb_printf_safe("Please Check!\r\n");
					delay_ms(500);
				}
				dgb_printf_safe("W25Q16 Ready!\r\n"); 
				delay_ms(100);
				FLASH_SIZE=16*1024*1024;	//FLASH 大小为2M字节
				dgb_printf_safe("Start Compare Password....\r\n");
				W25QXX_Read(datatemp,FLASH_SIZE-100,PASS_SIZE);					//从倒数第100个地址处开始,读出SIZE个字节
				if (strcmp((const char*)datatemp, pass_compare) == 0)
				{
					dgb_printf_safe("[PASSWORD COMPARE]: SUCCESS!\r\n");
					if_start = 1;
					dgb_printf_safe("[1]:Show current password   [2]:Change password   [3]:Exit \r\n");
					OLED_Clear();
					OLED_ShowString(0,0,"[1]:show pass",16);
					OLED_ShowString(0,2,"[2]:change pass",16);
					OLED_ShowString(0,4,"[3]:EXIT",16);
				}
				else	
				{
					dgb_printf_safe("[PASSWORD COMPARE]: FAILED!\r\n");
					dgb_printf_safe("Please Click '*' to try again\r\n");
					OLED_Clear();
					OLED_ShowString(0,0,"Pass wrong",16);
					OLED_ShowString(0,4,"'*' to retry",16);
				}
				flag = 0;
				i = 0;
				memset(pass_compare,0,sizeof(pass_compare));
			}
			
			if(flag == 1 && if_in_1 == 1 && if_in_2==0)//密码显示
			{
				while(W25QXX_ReadID()!=W25Q16)								//检测不到W25Q16
				{
					dgb_printf_safe("ID: %02X\r\n",W25QXX_ReadID());
					dgb_printf_safe("W25Q16 Check Failed!\r\n");
					delay_ms(500);
					dgb_printf_safe("Please Check!\r\n");
					delay_ms(500);
				}
				dgb_printf_safe("W25Q16 Ready!\r\n"); 
				delay_ms(100);
				FLASH_SIZE=16*1024*1024;	//FLASH 大小为2M字节
				W25QXX_Read(datatemp,FLASH_SIZE-100,PASS_SIZE);					//从倒数第100个地址处开始,读出SIZE个字节
				dgb_printf_safe("Current password:\r\n");
				dgb_printf_safe("%s\r\n",datatemp);					//显示读到的字符串
				OLED_ShowString(0,4,datatemp,16);
				
				delay_ms(1000);
				OLED_Clear();
				OLED_ShowString(0,0,"[1]:show pass",16);
				OLED_ShowString(0,2,"[2]:change pass",16);
				OLED_ShowString(0,4,"[3]:EXIT",16);
				dgb_printf_safe("[1]:Show current password   [2]:Change password   [3]:Exit \r\n");
				flag = 0;
				if_show_first1 = 0;
				if_in_1 = 0;
			}
			if(flag == 3 && if_in_2 !=1)
			{
				//退出之后继续重新展示温湿度、光照强度和烟雾浓度
				if_start = 0;
				flag = 0;
				OLED_Clear();
				vTaskResume(app_task_oled_handle);
				
			}
	}
}


/*
static void app_task4(void *parg)
{
	while(1)
	{
		printf("app task4 is running.......\r\n");
		vTaskDelay(4000);
	}
	
}
*/
/*-----------------------------------------------------------*/

void vApplicationMallocFailedHook( void )
{
	/* vApplicationMallocFailedHook() will only be called if
	configUSE_MALLOC_FAILED_HOOK is set to 1 in FreeRTOSConfig.h.  It is a hook
	function that will get called if a call to pvPortMalloc() fails.
	pvPortMalloc() is called internally by the kernel whenever a task, queue,
	timer or semaphore is created.  It is also called by various parts of the
	demo application.  If heap_1.c or heap_2.c are used, then the size of the
	heap available to pvPortMalloc() is defined by configTOTAL_HEAP_SIZE in
	FreeRTOSConfig.h, and the xPortGetFreeHeapSize() API function can be used
	to query the size of free heap space that remains (although it does not
	provide information on how the remaining heap might be fragmented). */
	taskDISABLE_INTERRUPTS();
	for( ;; );
}
/*-----------------------------------------------------------*/

void vApplicationIdleHook( void )
{
	/* vApplicationIdleHook() will only be called if configUSE_IDLE_HOOK is set
	to 1 in FreeRTOSConfig.h.  It will be called on each iteration of the idle
	task.  It is essential that code added to this hook function never attempts
	to block in any way (for example, call xQueueReceive() with a block time
	specified, or call vTaskDelay()).  If the application makes use of the
	vTaskDelete() API function (as this demo application does) then it is also
	important that vApplicationIdleHook() is permitted to return to its calling
	function, because it is the responsibility of the idle task to clean up
	memory allocated by the kernel to any task that has since been deleted. */
}
/*-----------------------------------------------------------*/

void vApplicationStackOverflowHook( TaskHandle_t pxTask, char *pcTaskName )
{
	( void ) pcTaskName;
	( void ) pxTask;

	/* Run time stack overflow checking is performed if
	configCHECK_FOR_STACK_OVERFLOW is defined to 1 or 2.  This hook
	function is called if a stack overflow is detected. */
	taskDISABLE_INTERRUPTS();
	for( ;; );
}


void vApplicationTickHook( void )
{

}
