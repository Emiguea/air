#include "gp2y1010au0f.h"

static void GP2Y10_DelayUs(uint32_t us)
{
    uint32_t i;
    for (i = 0; i < us * 8; i++);
}

HAL_StatusTypeDef GP2Y10_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    GPIO_InitStruct.Pin = GP2Y10_LED_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GP2Y10_LED_PORT, &GPIO_InitStruct);
    
    HAL_GPIO_WritePin(GP2Y10_LED_PORT, GP2Y10_LED_PIN, GPIO_PIN_SET);
    
    return HAL_OK;
}

HAL_StatusTypeDef GP2Y10_Read(GP2Y10_Data_t *data)
{
    uint32_t adc_value;
    
    if (data == NULL) return HAL_ERROR;
    
    HAL_GPIO_WritePin(GP2Y10_LED_PORT, GP2Y10_LED_PIN, GPIO_PIN_RESET);
    
    GP2Y10_DelayUs(GP2Y10_SAMPLE_TIME_US);
    
    HAL_ADC_Start(&GP2Y10_ADC);
    
    if (HAL_ADC_PollForConversion(&GP2Y10_ADC, 100) == HAL_OK)
    {
        adc_value = HAL_ADC_GetValue(&GP2Y10_ADC);
    }
    else
    {
        HAL_GPIO_WritePin(GP2Y10_LED_PORT, GP2Y10_LED_PIN, GPIO_PIN_SET);
        return HAL_TIMEOUT;
    }
    
    GP2Y10_DelayUs(GP2Y10_LED_ON_US - GP2Y10_SAMPLE_TIME_US);
    
    HAL_GPIO_WritePin(GP2Y10_LED_PORT, GP2Y10_LED_PIN, GPIO_PIN_SET);
    
    data->adc_value = (uint16_t)adc_value;
    data->voltage = (float)adc_value * GP2Y10_V_REF / GP2Y10_ADC_MAX;
    data->pm25 = GP2Y10_CalculatePM25(data->voltage);
    data->dust_density = data->pm25;
    data->valid = 1;
    
    return HAL_OK;
}

HAL_StatusTypeDef GP2Y10_ReadAverage(GP2Y10_Data_t *data, uint8_t samples)
{
    GP2Y10_Data_t sample;
    uint32_t sum_adc = 0;
    uint8_t valid_samples = 0;
    uint8_t i;
    HAL_StatusTypeDef status;
    
    if (data == NULL || samples == 0) return HAL_ERROR;
    
    for (i = 0; i < samples; i++)
    {
        status = GP2Y10_Read(&sample);
        
        if (status == HAL_OK && sample.valid)
        {
            sum_adc += sample.adc_value;
            valid_samples++;
        }
        
        HAL_Delay(10);
    }
    
    if (valid_samples == 0)
    {
        return HAL_ERROR;
    }
    
    data->adc_value = (uint16_t)(sum_adc / valid_samples);
    data->voltage = (float)data->adc_value * GP2Y10_V_REF / GP2Y10_ADC_MAX;
    data->pm25 = GP2Y10_CalculatePM25(data->voltage);
    data->dust_density = data->pm25;
    data->valid = 1;
    
    return HAL_OK;
}

float GP2Y10_CalculatePM25(float voltage)
{
    float density;
    
    if (voltage < 0.6f)
    {
        voltage = 0.6f;
    }
    
    density = (voltage - 0.6f) * GP2Y10_DUST_DENSITY_COEFF;
    
    if (density < 0.0f)
    {
        density = 0.0f;
    }
    
    return density * 1000.0f;
}
