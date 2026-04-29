#include "esp8266_at.h"
#include <string.h>
#include <stdio.h>

static char esp8266_rx_buffer[ESP8266_BUFFER_SIZE];
static uint16_t esp8266_rx_index = 0;
static uint8_t esp8266_data_ready = 0;

static uint8_t wifi_connected = 0;
static uint8_t tcp_connected = 0;

void ESP8266_ClearBuffer(void)
{
    memset(esp8266_rx_buffer, 0, ESP8266_BUFFER_SIZE);
    esp8266_rx_index = 0;
    esp8266_data_ready = 0;
}

ESP_StatusTypeDef ESP8266_SendCommand(char *cmd, char *response, uint32_t timeout)
{
    uint32_t tick_start;
    
    if (cmd == NULL) return ESP_ERROR;
    
    ESP8266_ClearBuffer();
    
    if (HAL_UART_Transmit(&ESP8266_UART, (uint8_t*)cmd, strlen(cmd), timeout / 2) != HAL_OK)
    {
        return ESP_TIMEOUT;
    }
    
    if (response == NULL) return ESP_OK;
    
    tick_start = HAL_GetTick();
    
    while ((HAL_GetTick() - tick_start) < timeout)
    {
        if (esp8266_data_ready || strstr(esp8266_rx_buffer, response) != NULL)
        {
            return ESP_OK;
        }
    }
    
    if (strstr(esp8266_rx_buffer, "ERROR") != NULL)
    {
        return ESP_ERROR;
    }
    
    return ESP_TIMEOUT;
}

ESP_StatusTypeDef ESP8266_TestAT(void)
{
    return ESP8266_SendCommand("AT\r\n", "OK", 1000);
}

ESP_StatusTypeDef ESP8266_SetMode(uint8_t mode)
{
    char cmd[32];
    
    snprintf(cmd, sizeof(cmd), "AT+CWMODE_CUR=%d\r\n", mode);
    
    return ESP8266_SendCommand(cmd, "OK", 2000);
}

ESP_StatusTypeDef ESP8266_ConnectWiFi(char *ssid, char *password)
{
    char cmd[128];
    ESP_StatusTypeDef status;
    
    snprintf(cmd, sizeof(cmd), "AT+CWJAP_CUR=\"%s\",\"%s\"\r\n", ssid, password);
    
    status = ESP8266_SendCommand(cmd, "OK", 10000);
    
    if (status == ESP_OK)
    {
        wifi_connected = 1;
    }
    
    return status;
}

ESP_StatusTypeDef ESP8266_GetIP(void)
{
    return ESP8266_SendCommand("AT+CIFSR\r\n", "OK", 2000);
}

ESP_StatusTypeDef ESP8266_StartTCPConnection(char *ip, uint16_t port)
{
    char cmd[64];
    ESP_StatusTypeDef status;
    
    snprintf(cmd, sizeof(cmd), "AT+CIPSTART=\"TCP\",\"%s\",%d\r\n", ip, port);
    
    status = ESP8266_SendCommand(cmd, "OK", 5000);
    
    if (status == ESP_OK)
    {
        tcp_connected = 1;
    }
    
    return status;
}

ESP_StatusTypeDef ESP8266_CloseTCPConnection(void)
{
    ESP_StatusTypeDef status;
    
    status = ESP8266_SendCommand("AT+CIPCLOSE\r\n", "OK", 2000);
    
    if (status == ESP_OK)
    {
        tcp_connected = 0;
    }
    
    return status;
}

ESP_StatusTypeDef ESP8266_SendData(char *data, uint16_t len)
{
    char cmd[32];
    ESP_StatusTypeDef status;
    
    snprintf(cmd, sizeof(cmd), "AT+CIPSEND=%d\r\n", len);
    
    status = ESP8266_SendCommand(cmd, ">", 2000);
    
    if (status != ESP_OK) return status;
    
    ESP8266_ClearBuffer();
    
    if (HAL_UART_Transmit(&ESP8266_UART, (uint8_t*)data, len, 5000) != HAL_OK)
    {
        return ESP_TIMEOUT;
    }
    
    status = ESP8266_SendCommand(NULL, "SEND OK", 5000);
    
    return status;
}

ESP_StatusTypeDef ESP8266_SendJSON(SensorData_t *data)
{
    char json_buffer[256];
    uint16_t len;
    
    if (data == NULL) return ESP_ERROR;
    
    len = snprintf(json_buffer, sizeof(json_buffer),
                    "POST /api/data HTTP/1.1\r\n"
                    "Host: %s:%d\r\n"
                    "Content-Type: application/json\r\n"
                    "Connection: close\r\n"
                    "Content-Length: ",
                    SERVER_IP, SERVER_PORT);
    
    char body[128];
    uint16_t body_len = snprintf(body, sizeof(body),
                                  "{\"temperature\":%.1f,\"humidity\":%.1f,\"ch2o\":%.3f,\"pm25\":%.1f}",
                                  data->temperature, data->humidity, data->ch2o, data->pm25);
    
    len += snprintf(json_buffer + len, sizeof(json_buffer) - len,
                     "%d\r\n\r\n%s\r\n",
                     body_len, body);
    
    if (!tcp_connected)
    {
        if (ESP8266_StartTCPConnection(SERVER_IP, SERVER_PORT) != ESP_OK)
        {
            return ESP_ERROR;
        }
    }
    
    return ESP8266_SendData(json_buffer, len);
}

HAL_StatusTypeDef ESP8266_Init(void)
{
    uint8_t retry = 0;
    ESP_StatusTypeDef status;
    
    __HAL_UART_ENABLE_IT(&ESP8266_UART, UART_IT_RXNE);
    
    HAL_Delay(1000);
    
    while (retry < ESP8266_RETRY_COUNT)
    {
        status = ESP8266_TestAT();
        
        if (status == ESP_OK)
        {
            break;
        }
        
        retry++;
        HAL_Delay(500);
    }
    
    if (status != ESP_OK)
    {
        return HAL_ERROR;
    }
    
    ESP8266_SetMode(1);
    
    HAL_Delay(100);
    
    return HAL_OK;
}

void ESP8266_UART_IRQHandler(void)
{
    uint8_t rx_byte;
    
    if (__HAL_UART_GET_FLAG(&ESP8266_UART, UART_FLAG_RXNE))
    {
        rx_byte = (uint8_t)(ESP8266_UART.Instance->DR & 0xFF);
        
        if (esp8266_rx_index < ESP8266_BUFFER_SIZE - 1)
        {
            esp8266_rx_buffer[esp8266_rx_index++] = rx_byte;
            esp8266_rx_buffer[esp8266_rx_index] = '\0';
        }
        else
        {
            esp8266_data_ready = 1;
        }
        
        if (rx_byte == '\n' || rx_byte == '\r')
        {
            esp8266_data_ready = 1;
        }
        
        __HAL_UART_CLEAR_PEFLAG(&ESP8266_UART);
    }
}
