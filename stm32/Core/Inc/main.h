#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C" {
#endif

#include "stm32f1xx_hal.h"

#define TEMP_THRESHOLD      35.0f
#define HUMIDITY_THRESHOLD  80.0f
#define CH2O_THRESHOLD      0.08f
#define PM25_THRESHOLD      75.0f

#define DHT11_PIN           GPIO_PIN_0
#define DHT11_PORT          GPIOA

#define ZE08_UART           huart1
#define GP2Y10_ADC          hadc1

#define OLED_I2C            hi2c1
#define OLED_ADDR           0x78

#define ESP8266_UART        huart2

#define BUZZER_PIN          GPIO_PIN_1
#define BUZZER_PORT         GPIOA

#define LED_PIN             GPIO_PIN_13
#define LED_PORT            GPIOC

typedef struct {
    float temperature;
    float humidity;
    float ch2o;
    float pm25;
    uint8_t temp_valid;
    uint8_t humidity_valid;
    uint8_t ch2o_valid;
    uint8_t pm25_valid;
} SensorData_t;

typedef struct {
    uint8_t temp_alarm;
    uint8_t humidity_alarm;
    uint8_t ch2o_alarm;
    uint8_t pm25_alarm;
} AlarmStatus_t;

extern SensorData_t sensorData;
extern AlarmStatus_t alarmStatus;

extern ADC_HandleTypeDef hadc1;
extern I2C_HandleTypeDef hi2c1;
extern UART_HandleTypeDef huart1;
extern UART_HandleTypeDef huart2;

void Error_Handler(void);

#ifdef __cplusplus
}
#endif

#endif
