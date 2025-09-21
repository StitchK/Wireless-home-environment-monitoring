#include "includes.h"

// ADC1初始化
void ADC1_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    ADC_InitTypeDef ADC_InitStructure;
    ADC_CommonInitTypeDef ADC_CommonInitStructure;

    // 端口A的硬件时钟
    RCC_AHB1PeriphClockCmd(RCC_AHB1Periph_GPIOA, ENABLE);

    // ADC1的硬件时钟
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_ADC1, ENABLE);

    // 配置PA5引脚为AN（模拟信号）模式
    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_4;    // 4号引脚
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AN; // 模拟模式
    GPIO_Init(GPIOA, &GPIO_InitStructure);

    // 配置ADC1相关参数
    ADC_CommonInitStructure.ADC_Mode = ADC_Mode_Independent;                     // 单个ADC工作
    ADC_CommonInitStructure.ADC_Prescaler = ADC_Prescaler_Div2;                  // ADC1的硬件时钟频率=84MHz/2=42MHz
    ADC_CommonInitStructure.ADC_DMAAccessMode = ADC_DMAAccessMode_Disabled;      // DMA关闭
    ADC_CommonInitStructure.ADC_TwoSamplingDelay = ADC_TwoSamplingDelay_5Cycles; // 5*(1/42MHz)
    ADC_CommonInit(&ADC_CommonInitStructure);

    ADC_InitStructure.ADC_Resolution = ADC_Resolution_12b;                      // 转换结果为6位的数据，更低的分辨率，波动电压影响更小
    ADC_InitStructure.ADC_ScanConvMode = DISABLE;                               // 单通道扫描
    ADC_InitStructure.ADC_ContinuousConvMode = DISABLE;                         // 连续工作
    ADC_InitStructure.ADC_ExternalTrigConvEdge = ADC_ExternalTrigConvEdge_None; // 不需要脉冲触发ADC工作
    ADC_InitStructure.ADC_DataAlign = ADC_DataAlign_Right;                      // 转换的结果右对齐存储
    ADC_InitStructure.ADC_NbrOfConversion = 1;                                  // 告诉ADC要扫描的通道数目，当前是1个
    ADC_Init(ADC1, &ADC_InitStructure);

    // 6. 配置规则通道
    ADC_RegularChannelConfig(ADC1, ADC_Channel_4, 1, ADC_SampleTime_3Cycles);
    // 5. 校准ADC
    ADC_Cmd(ADC1, ENABLE);
}

// 读取ADC原始电压（带分压计算）
float Read_Sensor_Voltage(void)
{
    ADC_SoftwareStartConv(ADC1);
    while (!ADC_GetFlagStatus(ADC1, ADC_FLAG_EOC))
        ;
    uint16_t adc_value = ADC_GetConversionValue(ADC1);

    // 转换为实际电压（考虑分压电路）
    float voltage_adc = (adc_value * 3.3f) / 4096.0f; // STM32F4 ADC参考电压3.3V
    return voltage_adc * DIVIDER_RATIO;               // 还原为传感器原始输出电压
}

// 计算Rs/Ro比率
float Calculate_RsRo(float voltage)
{
    float Vout = voltage;
    if (Vout < 0.1f)
        Vout = 0.1f; // 防止除以0
    float Rs = (Vc - Vout) / Vout * RL;
    return Rs;
}

// 气体浓度计算公式（严格匹配技术文档）
void Gas_Concentration_Calculate(float rs_ro, float *lpg, float *ch4, float *h2)
{
    /*-----------------------------------------------
      公式参数说明（需根据实际传感器校准）：
      - LPG（异丁烷）: ppm = 1000*(Rs/Ro)^-2.0
      - CH4（甲烷）  : ppm = 10000*(Rs/Ro)^-3.0
      - H2（氢气）   : ppm = 500*(Rs/Ro)^-2.5
    ------------------------------------------------*/
    *lpg = 1000.0f * powf(rs_ro, -2.0f);
    *ch4 = 10000.0f * powf(rs_ro, -3.0f);
    *h2 = 500.0f * powf(rs_ro, -2.5f);
}

// Ro校准函数（在洁净空气中运行）
float Calibrate_Ro(void)
{
    float sum = 0;
    for (int i = 0; i < 100; i++)
    {
        sum += Read_Sensor_Voltage();
    }
    float Vout = sum / 100.0f;
    return  (Vc - Vout) / Vout * RL; // 更新Ro值
}
