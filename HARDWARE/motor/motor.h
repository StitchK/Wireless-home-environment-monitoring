#ifndef __MOTOR_H__
#define __MOTOR_H__

#define MOTOR_IN1		PCout(9)
#define MOTOR_IN2		PCout(11)
#define MOTOR_IN3		PEout(6)
#define MOTOR_IN4		PAout(8)

void motor_init(void);//初始化步进电机(门锁)

void motor_corotation_double_pos(void);//开锁

void motor_corotation_double_rev(void);//关锁


#endif
