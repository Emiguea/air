2#include "main.h"
#include "FreeRTOS.h"
#include "task.h"
#include "queue.h"
#include "semphr.h"

#include "dht11.h"
#include "ze08_ch2o.h"
#include "gp2y1010au0f.h"
#include "oled_ssd1306.h"
#include "esp8266_at.h"

ADC_HandleTypeDef hadc1;
I2C_HandleTypeDef hi2c1;
UART_HandleTypeDef huart1;
UART_HandleTypeDef huart2;

SensorData_t sensorData = {0};
AlarmStatus_t alarmStatus = {0};

SemaphoreHandle_t xDataMutex = NULL;
SemaphoreHandle_t xAlarmMutex = NULL;

TaskHandle_t xTaskDHT11_Handle = NULL;
TaskHandle_t xTaskZE08_Handle = NULL;
TaskHandle_t xTaskGP2Y10_Handle = NULL;
TaskHandle_t xTaskOLED_Handle = NULL;
TaskHandle_t xTaskAlarm_Handle = NULL;
TaskHandle_t xTaskWiFi_Handle = NULL;

void SystemClock_Config(void);
static void MX_GPIO_Init(void);
static void MX_ADC1_Init(void);
static void MX_I2C1_Init(void);
static void MX_USART1_UART_Init(void);
static void MX_USART2_UART_Init(void);

void vTaskDHT11(void *pvParameters);
void vTaskZE08(void *pvParameters);
void vTaskGP2Y10(void *pvParameters);
void vTaskOLED(void *pvParameters);
void vTaskAlarm(void *pvParameters);
void vTaskWiFi(void *pvParameters);

int main(void)
{
    HAL_Init();
    SystemClock_Config();
    
    MX_GPIO_Init();
    MX_ADC1_Init();
    MX_I2C1_Init();
    MX_USART1_UART_Init();
    MX_USART2_UART_Init();
    
    xDataMutex = xSemaphoreCreateMutex();
    xAlarmMutex = xSemaphoreCreateMutex();
    
    xTaskCreate(vTaskDHT11, "DHT11", 128, NULL, 3, &xTaskDHT11_Handle);
    xTaskCreate(vTaskZE08, "ZE08", 128, NULL, 3, &xTaskZE08_Handle);
    xTaskCreate(vTaskGP2Y10, "GP2Y10", 128, NULL, 3, &xTaskGP2Y10_Handle);
    xTaskCreate(vTaskOLED, "OLED", 256, NULL, 2, &xTaskOLED_Handle);
    xTaskCreate(vTaskAlarm, "ALARM", 128, NULL, 4, &xTaskAlarm_Handle);
    xTaskCreate(vTaskWiFi, "WIFI", 512, NULL, 1, &xTaskWiFi_Handle);
    
    vTaskStartScheduler();
    
    while (1)
    {
    }
}

void SystemClock_Config(void)
{
    RCC_OscInitTypeDef RCC_OscInitStruct = {0};
    RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};
    RCC_PeriphCLKInitTypeDef PeriphClkInit = {0};

    RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
    RCC_OscInitStruct.HSEState = RCC_HSE_ON;
    RCC_OscInitStruct.HSEPredivValue = RCC_HSE_PREDIV_DIV1;
    RCC_OscInitStruct.HSIState = RCC_HSI_ON;
    RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
    RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
    RCC_OscInitStruct.PLL.PLLMUL = RCC_PLL_MUL9;
    if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
    {
        Error_Handler();
    }

    RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK|RCC_CLOCKTYPE_SYSCLK
                              |RCC_CLOCKTYPE_PCLK1|RCC_CLOCKTYPE_PCLK2;
    RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
    RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
    RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV2;
    RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

    if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_2) != HAL_OK)
    {
        Error_Handler();
    }
    PeriphClkInit.PeriphClockSelection = RCC_PERIPHCLK_ADC;
    PeriphClkInit.AdcClockSelection = RCC_ADCPCLK2_DIV6;
    if (HAL_RCCEx_PeriphCLKConfig(&PeriphClkInit) != HAL_OK)
    {
        Error_Handler();
    }
}

static void MX_ADC1_Init(void)
{
    ADC_ChannelConfTypeDef sConfig = {0};

    hadc1.Instance = ADC1;
    hadc1.Init.ScanConvMode = ADC_SCAN_DISABLE;
    hadc1.Init.ContinuousConvMode = DISABLE;
    hadc1.Init.DiscontinuousConvMode = DISABLE;
    hadc1.Init.ExternalTrigConv = ADC_SOFTWARE_START;
    hadc1.Init.DataAlign = ADC_DATAALIGN_RIGHT;
    hadc1.Init.NbrOfConversion = 1;
    if (HAL_ADC_Init(&hadc1) != HAL_OK)
    {
        Error_Handler();
    }

    sConfig.Channel = ADC_CHANNEL_0;
    sConfig.Rank = ADC_REGULAR_RANK_1;
    sConfig.SamplingTime = ADC_SAMPLETIME_55CYCLES_5;
    if (HAL_ADC_ConfigChannel(&hadc1, &sConfig) != HAL_OK)
    {
        Error_Handler();
    }
}

static void MX_I2C1_Init(void)
{
    hi2c1.Instance = I2C1;
    hi2c1.Init.ClockSpeed = 400000;
    hi2c1.Init.DutyCycle = I2C_DUTYCYCLE_2;
    hi2c1.Init.OwnAddress1 = 0;
    hi2c1.Init.AddressingMode = I2C_ADDRESSINGMODE_7BIT;
    hi2c1.Init.DualAddressMode = I2C_DUALADDRESS_DISABLE;
    hi2c1.Init.OwnAddress2 = 0;
    hi2c1.Init.GeneralCallMode = I2C_GENERALCALL_DISABLE;
    hi2c1.Init.NoStretchMode = I2C_NOSTRETCH_DISABLE;
    if (HAL_I2C_Init(&hi2c1) != HAL_OK)
    {
        Error_Handler();
    }
}

static void MX_USART1_UART_Init(void)
{
    huart1.Instance = USART1;
    huart1.Init.BaudRate = 9600;
    huart1.Init.WordLength = UART_WORDLENGTH_8B;
    huart1.Init.StopBits = UART_STOPBITS_1;
    huart1.Init.Parity = UART_PARITY_NONE;
    huart1.Init.Mode = UART_MODE_TX_RX;
    huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart1.Init.OverSampling = UART_OVERSAMPLING_16;
    if (HAL_UART_Init(&huart1) != HAL_OK)
    {
        Error_Handler();
    }
}

static void MX_USART2_UART_Init(void)
{
    huart2.Instance = USART2;
    huart2.Init.BaudRate = 115200;
    huart2.Init.WordLength = UART_WORDLENGTH_8B;
    huart2.Init.StopBits = UART_STOPBITS_1;
    huart2.Init.Parity = UART_PARITY_NONE;
    huart2.Init.Mode = UART_MODE_TX_RX;
    huart2.Init.HwFlowCtl = UART_HWCONTROL_NONE;
    huart2.Init.OverSampling = UART_OVERSAMPLING_16;
    if (HAL_UART_Init(&huart2) != HAL_OK)
    {
        Error_Handler();
    }
}

static void MX_GPIO_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStruct = {0};

    __HAL_RCC_GPIOC_CLK_ENABLE();
    __HAL_RCC_GPIOA_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_SET);
    HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);

    GPIO_InitStruct.Pin = LED_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(LED_PORT, &GPIO_InitStruct);

    GPIO_InitStruct.Pin = BUZZER_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(BUZZER_PORT, &GPIO_InitStruct);
}

void vTaskDHT11(void *pvParameters)
{
    float temperature, humidity;
    HAL_StatusTypeDef status;
    
    DHT11_Init();
    
    for (;;)
    {
        status = DHT11_ReadFloat(&temperature, &humidity);
        
        if (xSemaphoreTake(xDataMutex, portMAX_DELAY) == pdTRUE)
        {
            if (status == HAL_OK)
            {
                sensorData.temperature = temperature;
                sensorData.humidity = humidity;
                sensorData.temp_valid = 1;
                sensorData.humidity_valid = 1;
            }
            else
            {
                sensorData.temp_valid = 0;
                sensorData.humidity_valid = 0;
            }
            xSemaphoreGive(xDataMutex);
        }
        
        vTaskDelay(pdMS_TO_TICKS(2000));
    }
}

void vTaskZE08(void *pvParameters)
{
    ZE08_Data_t ze08_data;
    HAL_StatusTypeDef status;
    
    ZE08_Init();
    
    for (;;)
    {
        status = ZE08_Read(&ze08_data);
        
        if (xSemaphoreTake(xDataMutex, portMAX_DELAY) == pdTRUE)
        {
            if (status == HAL_OK && ze08_data.valid)
            {
                sensorData.ch2o = ze08_data.mgm3;
                sensorData.ch2o_valid = 1;
            }
            else
            {
                sensorData.ch2o_valid = 0;
            }
            xSemaphoreGive(xDataMutex);
        }
        
        vTaskDelay(pdMS_TO_TICKS(3000));
    }
}

void vTaskGP2Y10(void *pvParameters)
{
    GP2Y10_Data_t gp2y_data;
    HAL_StatusTypeDef status;
    
    GP2Y10_Init();
    
    for (;;)
    {
        status = GP2Y10_ReadAverage(&gp2y_data, 5);
        
        if (xSemaphoreTake(xDataMutex, portMAX_DELAY) == pdTRUE)
        {
            if (status == HAL_OK && gp2y_data.valid)
            {
                sensorData.pm25 = gp2y_data.pm25;
                sensorData.pm25_valid = 1;
            }
            else
            {
                sensorData.pm25_valid = 0;
            }
            xSemaphoreGive(xDataMutex);
        }
        
        vTaskDelay(pdMS_TO_TICKS(2500));
    }
}

void vTaskOLED(void *pvParameters)
{
    SensorData_t local_data;
    AlarmStatus_t local_alarm;
    
    OLED_Init();
    
    for (;;)
    {
        if (xSemaphoreTake(xDataMutex, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            local_data = sensorData;
            xSemaphoreGive(xDataMutex);
        }
        
        if (xSemaphoreTake(xAlarmMutex, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            local_alarm = alarmStatus;
            xSemaphoreGive(xAlarmMutex);
        }
        
        OLED_DisplaySensorData(&local_data, &local_alarm);
        
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void vTaskAlarm(void *pvParameters)
{
    SensorData_t local_data;
    uint8_t any_alarm = 0;
    uint32_t alarm_tick = 0;
    
    for (;;)
    {
        if (xSemaphoreTake(xDataMutex, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            local_data = sensorData;
            xSemaphoreGive(xDataMutex);
        }
        
        if (xSemaphoreTake(xAlarmMutex, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            alarmStatus.temp_alarm = (local_data.temperature > TEMP_THRESHOLD) && local_data.temp_valid;
            alarmStatus.humidity_alarm = (local_data.humidity > HUMIDITY_THRESHOLD) && local_data.humidity_valid;
            alarmStatus.ch2o_alarm = (local_data.ch2o > CH2O_THRESHOLD) && local_data.ch2o_valid;
            alarmStatus.pm25_alarm = (local_data.pm25 > PM25_THRESHOLD) && local_data.pm25_valid;
            xSemaphoreGive(xAlarmMutex);
        }
        
        any_alarm = alarmStatus.temp_alarm || alarmStatus.humidity_alarm ||
                     alarmStatus.ch2o_alarm || alarmStatus.pm25_alarm;
        
        if (any_alarm)
        {
            alarm_tick++;
            
            if (alarm_tick % 2 == 0)
            {
                HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_SET);
                HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_RESET);
            }
            else
            {
                HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
                HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_SET);
            }
        }
        else
        {
            alarm_tick = 0;
            HAL_GPIO_WritePin(BUZZER_PORT, BUZZER_PIN, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(LED_PORT, LED_PIN, GPIO_PIN_SET);
        }
        
        vTaskDelay(pdMS_TO_TICKS(500));
    }
}

void vTaskWiFi(void *pvParameters)
{
    SensorData_t local_data;
    ESP_StatusTypeDef status;
    uint8_t wifi_connected = 0;
    uint8_t tcp_connected = 0;
    
    uint32_t wifi_retry_delay = 5000;
    uint32_t tcp_retry_delay = 2000;
    uint8_t wifi_consecutive_failures = 0;
    uint8_t tcp_consecutive_failures = 0;
    
    const uint32_t WIFI_RETRY_MIN = 5000;
    const uint32_t WIFI_RETRY_MAX = 60000;
    const uint32_t TCP_RETRY_MIN = 2000;
    const uint32_t TCP_RETRY_MAX = 30000;
    
    vTaskDelay(pdMS_TO_TICKS(3000));
    
    if (ESP8266_Init() == HAL_OK)
    {
        status = ESP8266_ConnectWiFi(WIFI_SSID, WIFI_PASSWORD);
        if (status == ESP_OK)
        {
            wifi_connected = 1;
            wifi_consecutive_failures = 0;
            wifi_retry_delay = WIFI_RETRY_MIN;
        }
        else
        {
            wifi_consecutive_failures = 1;
        }
    }
    
    for (;;)
    {
        if (!wifi_connected)
        {
            status = ESP8266_ConnectWiFi(WIFI_SSID, WIFI_PASSWORD);
            if (status == ESP_OK)
            {
                wifi_connected = 1;
                wifi_consecutive_failures = 0;
                wifi_retry_delay = WIFI_RETRY_MIN;
                tcp_connected = 0;
            }
            else
            {
                wifi_consecutive_failures++;
                
                if (wifi_consecutive_failures <= 3)
                {
                    wifi_retry_delay = WIFI_RETRY_MIN;
                }
                else if (wifi_consecutive_failures <= 6)
                {
                    wifi_retry_delay = 15000;
                }
                else if (wifi_consecutive_failures <= 10)
                {
                    wifi_retry_delay = 30000;
                }
                else
                {
                    wifi_retry_delay = WIFI_RETRY_MAX;
                }
                
                vTaskDelay(pdMS_TO_TICKS(wifi_retry_delay));
                continue;
            }
        }
        
        if (!tcp_connected)
        {
            status = ESP8266_StartTCPConnection(SERVER_IP, SERVER_PORT);
            if (status == ESP_OK)
            {
                tcp_connected = 1;
                tcp_consecutive_failures = 0;
                tcp_retry_delay = TCP_RETRY_MIN;
            }
            else
            {
                tcp_consecutive_failures++;
                
                if (tcp_consecutive_failures >= 5)
                {
                    tcp_connected = 0;
                    wifi_connected = 0;
                    ESP8266_CloseTCPConnection();
                    continue;
                }
                
                if (tcp_consecutive_failures <= 2)
                {
                    tcp_retry_delay = TCP_RETRY_MIN;
                }
                else
                {
                    tcp_retry_delay = 10000;
                }
                
                vTaskDelay(pdMS_TO_TICKS(tcp_retry_delay));
                continue;
            }
        }
        
        if (xSemaphoreTake(xDataMutex, pdMS_TO_TICKS(100)) == pdTRUE)
        {
            local_data = sensorData;
            xSemaphoreGive(xDataMutex);
        }
        
        if (local_data.temp_valid || local_data.humidity_valid ||
            local_data.ch2o_valid || local_data.pm25_valid)
        {
            status = ESP8266_SendJSON(&local_data);
            
            if (status != ESP_OK)
            {
                tcp_consecutive_failures++;
                ESP8266_CloseTCPConnection();
                tcp_connected = 0;
                
                if (tcp_consecutive_failures >= 3)
                {
                    wifi_connected = 0;
                    tcp_consecutive_failures = 0;
                }
            }
            else
            {
                tcp_consecutive_failures = 0;
                wifi_consecutive_failures = 0;
            }
        }
        
        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}

void USART1_IRQHandler(void)
{
    ZE08_UART_IRQHandler();
}

void USART2_IRQHandler(void)
{
    ESP8266_UART_IRQHandler();
}

void Error_Handler(void)
{
    __disable_irq();
    while (1)
    {
    }
}

#ifdef USE_FULL_ASSERT
void assert_failed(uint8_t *file, uint32_t line)
{
}
#endif
