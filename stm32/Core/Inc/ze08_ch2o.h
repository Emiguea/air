#ifndef __ZE08_CH2O_H
#define __ZE08_CH2O_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

#define ZE08_BUFFER_SIZE      32
#define ZE08_FRAME_SIZE       9

#define ZE08_CMD_READ         0x86
#define ZE08_CMD_SET_RANGE    0x87
#define ZE08_CMD_CALIBRATION  0x88

typedef struct {
    uint16_t ppb;
    float mgm3;
    uint8_t valid;
} ZE08_Data_t;

HAL_StatusTypeDef ZE08_Init(void);
HAL_StatusTypeDef ZE08_Read(ZE08_Data_t *data);
HAL_StatusTypeDef ZE08_RequestRead(void);
HAL_StatusTypeDef ZE08_ParseResponse(uint8_t *buffer, ZE08_Data_t *data);
void ZE08_UART_IRQHandler(void);

#ifdef __cplusplus
}
#endif

#endif
