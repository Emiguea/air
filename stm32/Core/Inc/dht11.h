#ifndef __DHT11_H
#define __DHT11_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

#define DHT11_TIMEOUT     10000

typedef struct {
    uint8_t humidity_int;
    uint8_t humidity_dec;
    uint8_t temp_int;
    uint8_t temp_dec;
    uint8_t checksum;
} DHT11_Data_t;

HAL_StatusTypeDef DHT11_Init(void);
HAL_StatusTypeDef DHT11_Read(DHT11_Data_t *data);
HAL_StatusTypeDef DHT11_ReadFloat(float *temperature, float *humidity);

#ifdef __cplusplus
}
#endif

#endif
