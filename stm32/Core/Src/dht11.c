#include "dht11.h"

static void DHT11_DelayUs(uint32_t us)
{
    uint32_t i;
    for (i = 0; i < us * 8; i++);
}

static void DHT11_SetOutput(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DHT11_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(DHT11_PORT, &GPIO_InitStruct);
}

static void DHT11_SetInput(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DHT11_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    HAL_GPIO_Init(DHT11_PORT, &GPIO_InitStruct);
}

static uint8_t DHT11_ReadBit(void)
{
    uint32_t timeout = 0;
    
    while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_RESET)
    {
        timeout++;
        if (timeout > DHT11_TIMEOUT) return 0;
    }
    
    DHT11_DelayUs(40);
    
    if (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_SET)
    {
        timeout = 0;
        while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_SET)
        {
            timeout++;
            if (timeout > DHT11_TIMEOUT) break;
        }
        return 1;
    }
    else
    {
        return 0;
    }
}

static uint8_t DHT11_ReadByte(void)
{
    uint8_t i, byte = 0;
    
    for (i = 0; i < 8; i++)
    {
        byte <<= 1;
        byte |= DHT11_ReadBit();
    }
    
    return byte;
}

HAL_StatusTypeDef DHT11_Init(void)
{
    __HAL_RCC_GPIOA_CLK_ENABLE();
    
    DHT11_SetOutput();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);
    
    return HAL_OK;
}

HAL_StatusTypeDef DHT11_Read(DHT11_Data_t *data)
{
    uint32_t timeout = 0;
    uint8_t checksum;
    
    if (data == NULL) return HAL_ERROR;
    
    DHT11_SetOutput();
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_RESET);
    DHT11_DelayUs(18000);
    
    HAL_GPIO_WritePin(DHT11_PORT, DHT11_PIN, GPIO_PIN_SET);
    DHT11_DelayUs(30);
    
    DHT11_SetInput();
    
    while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_SET)
    {
        timeout++;
        if (timeout > DHT11_TIMEOUT) return HAL_TIMEOUT;
    }
    timeout = 0;
    
    while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_RESET)
    {
        timeout++;
        if (timeout > DHT11_TIMEOUT) return HAL_TIMEOUT;
    }
    timeout = 0;
    
    while (HAL_GPIO_ReadPin(DHT11_PORT, DHT11_PIN) == GPIO_PIN_SET)
    {
        timeout++;
        if (timeout > DHT11_TIMEOUT) return HAL_TIMEOUT;
    }
    
    data->humidity_int = DHT11_ReadByte();
    data->humidity_dec = DHT11_ReadByte();
    data->temp_int = DHT11_ReadByte();
    data->temp_dec = DHT11_ReadByte();
    data->checksum = DHT11_ReadByte();
    
    checksum = data->humidity_int + data->humidity_dec + 
               data->temp_int + data->temp_dec;
    
    if (checksum != data->checksum)
    {
        return HAL_ERROR;
    }
    
    return HAL_OK;
}

HAL_StatusTypeDef DHT11_ReadFloat(float *temperature, float *humidity)
{
    DHT11_Data_t data;
    HAL_StatusTypeDef status;
    
    if (temperature == NULL || humidity == NULL) return HAL_ERROR;
    
    status = DHT11_Read(&data);
    
    if (status == HAL_OK)
    {
        *temperature = (float)data.temp_int + (float)data.temp_dec / 10.0f;
        *humidity = (float)data.humidity_int + (float)data.humidity_dec / 10.0f;
    }
    
    return status;
}
