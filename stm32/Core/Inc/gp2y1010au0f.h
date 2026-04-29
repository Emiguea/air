#ifndef __GP2Y1010AU0F_H
#define __GP2Y1010AU0F_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

#define GP2Y10_LED_PIN        GPIO_PIN_4
#define GP2Y10_LED_PORT       GPIOA

#define GP2Y10_SAMPLE_TIME_US 280
#define GP2Y10_LED_ON_US      320
#define GP2Y10_SAMPLE_INTERVAL 10000

#define GP2Y10_V_REF          3.3f
#define GP2Y10_ADC_MAX        4095.0f

#define GP2Y10_DUST_DENSITY_COEFF  0.17f
#define GP2Y10_DUST_DENSITY_OFFSET 0.1f

typedef struct {
    uint16_t adc_value;
    float voltage;
    float dust_density;
    float pm25;
    uint8_t valid;
} GP2Y10_Data_t;

HAL_StatusTypeDef GP2Y10_Init(void);
HAL_StatusTypeDef GP2Y10_Read(GP2Y10_Data_t *data);
HAL_StatusTypeDef GP2Y10_ReadAverage(GP2Y10_Data_t *data, uint8_t samples);
float GP2Y10_CalculatePM25(float voltage);

#ifdef __cplusplus
}
#endif

#endif
