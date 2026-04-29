#ifndef __OLED_SSD1306_H
#define __OLED_SSD1306_H

#ifdef __cplusplus
extern "C" {
#endif

#include "main.h"

#define OLED_WIDTH          128
#define OLED_HEIGHT         64
#define OLED_PAGES          8

#define SSD1306_SET_CONTRAST        0x81
#define SSD1306_DISPLAY_ALL_ON_RESUME 0xA4
#define SSD1306_DISPLAY_ALL_ON      0xA5
#define SSD1306_NORMAL_DISPLAY      0xA6
#define SSD1306_INVERT_DISPLAY      0xA7
#define SSD1306_DISPLAY_OFF         0xAE
#define SSD1306_DISPLAY_ON          0xAF
#define SSD1306_SET_DISPLAY_OFFSET  0xD3
#define SSD1306_SET_COM_PINS        0xDA
#define SSD1306_SET_VCOM_DETECT     0xDB
#define SSD1306_SET_DISPLAY_CLOCK_DIV 0xD5
#define SSD1306_SET_PRECHARGE       0xD9
#define SSD1306_SET_MULTIPLEX       0xA8
#define SSD1306_SET_LOW_COLUMN      0x00
#define SSD1306_SET_HIGH_COLUMN     0x10
#define SSD1306_SET_START_LINE      0x40
#define SSD1306_MEMORY_MODE         0x20
#define SSD1306_COM_SCAN_INC        0xC0
#define SSD1306_COM_SCAN_DEC        0xC8
#define SSD1306_SEG_REMAP           0xA0
#define SSD1306_CHARGE_PUMP         0x8D

#define FONT6x8        0
#define FONT8x16       1

HAL_StatusTypeDef OLED_Init(void);
HAL_StatusTypeDef OLED_WriteCommand(uint8_t cmd);
HAL_StatusTypeDef OLED_WriteData(uint8_t *data, uint16_t size);
HAL_StatusTypeDef OLED_Clear(void);
HAL_StatusTypeDef OLED_DisplayOn(void);
HAL_StatusTypeDef OLED_DisplayOff(void);
HAL_StatusTypeDef OLED_SetCursor(uint8_t x, uint8_t y);
HAL_StatusTypeDef OLED_ShowChar(uint8_t x, uint8_t y, char ch, uint8_t font_size);
HAL_StatusTypeDef OLED_ShowString(uint8_t x, uint8_t y, char *str, uint8_t font_size);
HAL_StatusTypeDef OLED_ShowNum(uint8_t x, uint8_t y, float num, uint8_t len, uint8_t font_size);
HAL_StatusTypeDef OLED_DrawBitmap(uint8_t x, uint8_t y, uint8_t *bitmap, uint8_t w, uint8_t h);
HAL_StatusTypeDef OLED_Update(void);
HAL_StatusTypeDef OLED_DisplaySensorData(SensorData_t *data, AlarmStatus_t *alarm);

#ifdef __cplusplus
}
#endif

#endif
