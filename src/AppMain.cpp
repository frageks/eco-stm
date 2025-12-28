#include "AppMain.h"
#include "Config.h"
#include "LoRaHandler.h"
#include "PMS5003Sensor.h"
#include "MHZ19BSensor.h"
#include "DHT22Sensor.h"
#include "HM3301Sensor.h"
#include <stdio.h>
#include <vector>

// Retarget printf to UART
extern UART_HandleTypeDef DEBUG_UART;

#ifdef __GNUC__
#define PUTCHAR_PROTOTYPE int __io_putchar(int ch)
#else
#define PUTCHAR_PROTOTYPE int fputc(int ch, FILE *f)
#endif

extern "C" {
    PUTCHAR_PROTOTYPE {
        HAL_UART_Transmit(&DEBUG_UART, (uint8_t *)&ch, 1, HAL_MAX_DELAY);
        return ch;
    }
    
    // For modern GCC
    int _write(int file, char *ptr, int len) {
        HAL_UART_Transmit(&DEBUG_UART, (uint8_t *)ptr, len, HAL_MAX_DELAY);
        return len;
    }
}

// Global objects
static LoRaHandler lora;
static SensorPacket currentPacket;

#if DUST_SENSOR == PMS_SENSOR
static PMS5003Sensor dustSensor;
#else
static HM3301Sensor dustSensor;
#endif

static MHZ19BSensor co2Sensor;
static DHT22Sensor weatherSensor;

static uint32_t previousMeasurement = 0;
static uint32_t startTime = 0;

void App_Main(void) {
    printf("\r\n=== STM32 Nucleo Environmental Monitor ===\r\n");
    printf("Initializing...\r\n");
    auto a = lora;
    auto b = lora.begin();

    // Initialize LoRa
    if (!a.begin()) {
        printf("Fatal: LoRa module initialization failed!\r\n");
        while (1) {
            HAL_Delay(1000);
        }
    }
    printf("%d", b);
    printf("LoRa initialized successfully.\r\n");

    // Initialize Sensors
    dustSensor.begin();
    co2Sensor.begin();
    weatherSensor.begin();

    startTime = HAL_GetTick();
    printf("Initialization complete! Collecting data...\r\n");

    while (1) {
        // Continuous updates for averaging
        dustSensor.update();
        co2Sensor.update();
        // Weather sensor doesn't need high frequency updates

        uint32_t currentTime = HAL_GetTick();

        if (currentTime >= STARTUP_DELAY_MS &&
            currentTime - previousMeasurement >= MEASUREMENT_INTERVAL_MS) {
            
            printf("==============================\r\n");
            printf("Uptime: %lu seconds\r\n", (currentTime - startTime) / 1000);
            
            // Prepare packet
            currentPacket.device_id = DEVICE_ID;
            currentPacket.uptime = (currentTime - startTime) / 1000;
            
            printf("Reading sensors:\r\n");
            
            // Get weather data
            weatherSensor.update();
            
            // Add all data to packet
            co2Sensor.addToPacket(currentPacket);
            dustSensor.addToPacket(currentPacket);
            weatherSensor.addToPacket(currentPacket);
            
            printf("CO2: %u ppm, PM2.5: %u ug/m3, T: %.1f C, H: %.1f %%\r\n", 
                   currentPacket.co2, currentPacket.pm2_5, 
                   currentPacket.temperature / 10.0f, currentPacket.humidity / 10.0f);

            // Send via LoRa
            if (lora.sendData(currentPacket)) {
                printf("LoRa: Packet sent successfully\r\n");
            } else {
                printf("LoRa: Failed to send data\r\n");
            }

            previousMeasurement = currentTime;
            printf("==============================\r\n\r\n");
        }
        
        HAL_Delay(100); // Small delay to prevent tight loop
    }
}

