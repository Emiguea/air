#include "ze08_ch2o.h"

static uint8_t ze08_rx_buffer[ZE08_BUFFER_SIZE];
static uint16_t ze08_rx_index = 0;
static uint8_t ze08_data_ready = 0;

static uint8_t ZE08_CalculateChecksum(uint8_t *data, uint8_t len)
{
    uint8_t i, checksum = 0;
    
    for (i = 1; i < len - 1; i++)
    {
        checksum += data[i];
    }
    
    checksum = (~checksum) + 1;
    
    return checksum;
}

HAL_StatusTypeDef ZE08_Init(void)
{
    ze08_rx_index = 0;
    ze08_data_ready = 0;
    
    __HAL_UART_ENABLE_IT(&ZE08_UART, UART_IT_RXNE);
    
    return HAL_OK;
}

HAL_StatusTypeDef ZE08_RequestRead(void)
{
    uint8_t cmd[9] = {0xFF, 0x01, ZE08_CMD_READ, 0x00, 0x00, 0x00, 0x00, 0x00, 0x79};
    
    ze08_rx_index = 0;
    ze08_data_ready = 0;
    
    if (HAL_UART_Transmit(&ZE08_UART, cmd, 9, 100) != HAL_OK)
    {
        return HAL_ERROR;
    }
    
    return HAL_OK;
}

HAL_StatusTypeDef ZE08_ParseResponse(uint8_t *buffer, ZE08_Data_t *data)
{
    uint8_t checksum;
    
    if (data == NULL) return HAL_ERROR;
    
    if (buffer[0] != 0xFF || buffer[1] != ZE08_CMD_READ)
    {
        return HAL_ERROR;
    }
    
    checksum = ZE08_CalculateChecksum(buffer, ZE08_FRAME_SIZE);
    
    if (checksum != buffer[8])
    {
        return HAL_ERROR;
    }
    
    data->ppb = (buffer[2] << 8) | buffer[3];
    data->mgm3 = (float)data->ppb * 0.00125f;
    data->valid = 1;
    
    return HAL_OK;
}

HAL_StatusTypeDef ZE08_Read(ZE08_Data_t *data)
{
    uint32_t timeout = 0;
    HAL_StatusTypeDef status;
    
    if (data == NULL) return HAL_ERROR;
    
    status = ZE08_RequestRead();
    if (status != HAL_OK) return status;
    
    while (ze08_data_ready == 0)
    {
        timeout++;
        if (timeout > 1000000) return HAL_TIMEOUT;
    }
    
    status = ZE08_ParseResponse(ze08_rx_buffer, data);
    
    return status;
}

void ZE08_UART_IRQHandler(void)
{
    uint8_t rx_byte;
    
    if (__HAL_UART_GET_FLAG(&ZE08_UART, UART_FLAG_RXNE))
    {
        rx_byte = (uint8_t)(ZE08_UART.Instance->DR & 0xFF);
        
        if (ze08_rx_index == 0 && rx_byte != 0xFF)
        {
            return;
        }
        
        ze08_rx_buffer[ze08_rx_index++] = rx_byte;
        
        if (ze08_rx_index >= ZE08_FRAME_SIZE)
        {
            ze08_data_ready = 1;
            ze08_rx_index = 0;
        }
        
        __HAL_UART_CLEAR_PEFLAG(&ZE08_UART);
    }
}
