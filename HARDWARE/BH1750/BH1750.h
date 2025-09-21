#ifndef __BH1750_H__
#define __BH1750_H__

// 硬件配置
#define I2C_SCL_PIN GPIO_Pin_8
#define I2C_SDA_PIN GPIO_Pin_9
#define I2C_PORT GPIOB

// BH1750指令集
#define BHPowOn 0x01
#define BHPowOff 0x00
#define BHModeH1 0x10   // 连续高精度模式
#define BHAddWrite 0x46 // 0x23 << 1 (7位地址 + 写方向)
#define BHAddRead 0x47  // 0x23 << 1 | 0x01

// GPIO操作宏
#define SCL_HIGH() GPIO_SetBits(I2C_PORT, I2C_SCL_PIN)
#define SCL_LOW() GPIO_ResetBits(I2C_PORT, I2C_SCL_PIN)
#define SDA_HIGH() GPIO_SetBits(I2C_PORT, I2C_SDA_PIN)
#define SDA_LOW() GPIO_ResetBits(I2C_PORT, I2C_SDA_PIN)
#define SDA_READ() GPIO_ReadInputDataBit(I2C_PORT, I2C_SDA_PIN)

void BH1750_Init(void);
void SDA_Mode(GPIOMode_TypeDef mode);
void I2C_Start(void);
void I2C_Stop(void);
uint8_t I2C_Wait_Ack(void);
uint8_t BH1750_i2c_wait_ack(void);
void I2C_SendByte(uint8_t data);
uint8_t I2C_ReadByte(uint8_t ack);
void BH1750_WriteCmd(uint8_t cmd);
uint16_t BH1750_ReadData(void);
int32_t BH1750_read(void);

#endif /* __BH1750_H__ */
