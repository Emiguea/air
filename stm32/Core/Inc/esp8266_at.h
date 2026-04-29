#ifndef __ESP8266_AT_H
#define __ESP8266_AT_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

#define ESP8266_BUFFER_SIZE      512
#define ESP8266_TIMEOUT_MS       5000
#define ESP8266_RETRY_COUNT      3

#define WIFI_SSID                "your_wifi_ssid"
#define WIFI_PASSWORD            "your_wifi_password"

#define SERVER_IP                "192.168.1.100"
#define SERVER_PORT              5000

typedef enum {
    ESP_OK = 0,
    ESP_ERROR = -1,
    ESP_TIMEOUT = -2,
    ESP_BUFFER_FULL = -3
} ESP_StatusTypeDef;

HAL_StatusTypeDef ESP8266_Init(void);
ESP_StatusTypeDef ESP8266_SendCommand(char *cmd, char *response, uint32_t timeout);
ESP_StatusTypeDef ESP8266_TestAT(void);
ESP_StatusTypeDef ESP8266_SetMode(uint8_t mode);
ESP_StatusTypeDef ESP8266_ConnectWiFi(char *ssid, char *password);
ESP_StatusTypeDef ESP8266_GetIP(void);
ESP_StatusTypeDef ESP8266_StartTCPConnection(char *ip, uint16_t port);
ESP_StatusTypeDef ESP8266_CloseTCPConnection(void);
ESP_StatusTypeDef ESP8266_SendData(char *data, uint16_t len);
ESP_StatusTypeDef ESP8266_SendJSON(SensorData_t *data);
void ESP8266_UART_IRQHandler(void);
void ESP8266_ClearBuffer(void);

#ifdef __cplusplus
}
#endif

#endif
