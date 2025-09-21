#include "stm32f4xx.h"
#include "includes.h"

// I2C初始化
void BH1750_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOB, ENABLE);

    // SCL配置
    GPIO_InitStruct.GPIO_Pin = I2C_SCL_PIN;
    GPIO_InitStruct.GPIO_Mode = GPIO_Mode_OUT;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_OD;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd = GPIO_PuPd_UP;
    GPIO_Init(I2C_PORT, &GPIO_InitStruct);

    // SDA配置（初始为输出）
    GPIO_InitStruct.GPIO_Pin = I2C_SDA_PIN;
    GPIO_Init(I2C_PORT, &GPIO_InitStruct);

    SCL_HIGH();
    SDA_HIGH();
}

// SDA模式切换
void SDA_Mode(GPIOMode_TypeDef mode)
{
    GPIO_InitTypeDef GPIO_InitStruct;

    GPIO_InitStruct.GPIO_Pin = I2C_SDA_PIN;
    GPIO_InitStruct.GPIO_Mode = mode;
    GPIO_InitStruct.GPIO_OType = GPIO_OType_OD;
    GPIO_InitStruct.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStruct.GPIO_PuPd = (mode == GPIO_Mode_IN) ? GPIO_PuPd_UP : GPIO_PuPd_NOPULL;

    GPIO_Init(I2C_PORT, &GPIO_InitStruct);
}

// I2C基础函数
void I2C_Start(void)
{
    SDA_HIGH();
    SCL_HIGH();
    delay_us(6);
    SDA_LOW();
    delay_us(6);
    SCL_LOW();
    delay_us(6);
}

void I2C_Stop(void)
{
    SCL_LOW();
    SDA_LOW();
    delay_us(6);
    SCL_HIGH();
    delay_us(6);
    SDA_HIGH();
    delay_us(6);
}

uint8_t I2C_Wait_Ack(void)
{
    uint8_t ack = 1;

    SDA_Mode(GPIO_Mode_IN);
    SCL_HIGH();
    delay_us(6);
    ack = SDA_READ();
    SCL_LOW();
    SDA_Mode(GPIO_Mode_OUT);

    return ack; // 0: ACK, 1: NACK
}

void I2C_SendByte(uint8_t data)
{
    for (int i = 7; i >= 0; i--)
    {
        (data & (1 << i)) ? SDA_HIGH() : SDA_LOW();
        delay_us(3);
        SCL_HIGH();
        delay_us(6);
        SCL_LOW();
        delay_us(3);
    }
}

uint8_t I2C_ReadByte(uint8_t ack)
{
    uint8_t data = 0;

    SDA_Mode(GPIO_Mode_IN);
    for (int i = 7; i >= 0; i--)
    {
        SCL_HIGH();
        delay_us(3);
        if (SDA_READ())
            data |= (1 << i);
        delay_us(3);
        SCL_LOW();
        delay_us(3);
    }
    SDA_Mode(GPIO_Mode_OUT);

    // 发送ACK/NACK
    ack ? SDA_LOW() : SDA_HIGH();
    delay_us(3);
    SCL_HIGH();
    delay_us(6);
    SCL_LOW();
    SDA_HIGH();

    return data;
}

// BH1750操作函数
void BH1750_WriteCmd(uint8_t cmd)
{
    uint8_t retries = 3;

    do
    {
        I2C_Start();
        I2C_SendByte(BHAddWrite);
        if (I2C_Wait_Ack() == 0)
            break;
        I2C_Stop();
    } while (retries--);

    I2C_SendByte(cmd);
    I2C_Wait_Ack();
    I2C_Stop();
}

uint16_t BH1750_ReadData(void)
{
    uint16_t data = 0;
    uint8_t retries = 3;

    do
    {
        I2C_Start();
        I2C_SendByte(BHAddRead);
        if (I2C_Wait_Ack() == 0)
            break;
        I2C_Stop();
    } while (retries--);

    data = I2C_ReadByte(1) << 8; // 发送ACK
    data |= I2C_ReadByte(0);     // 发送NACK
    I2C_Stop();

    return data;
}
