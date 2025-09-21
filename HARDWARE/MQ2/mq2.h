#ifndef __MQ2_H__
#define __MQ2_H__ 	

#define Vc 5.0f              // 传感器回路电压
#define RL 5.0f              // 负载电阻（千欧）
#define DIVIDER_RATIO (2.0f) // 分压电阻比例（R1=5kΩ, R2=10kΩ → 分压比=5/(5+10)=1/3）


// 函数声明
extern void ADC1_Init(void);
extern float Read_Sensor_Voltage(void);
extern float Calculate_RsRo(float voltage);
extern void Gas_Concentration_Calculate(float rs_ro, float *lpg, float *ch4, float *h2);
extern float Calibrate_Ro(void);

#endif /* __MQ2_H__ */
