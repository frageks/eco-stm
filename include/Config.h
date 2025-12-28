#ifndef CONFIG_H
#define CONFIG_H

#include "main.h"

// Device Configuration
#define DEVICE_ID 22
#define MEASUREMENT_INTERVAL_MS 120000
#define STARTUP_DELAY_MS 120000

// LoRa Configuration (RadioLib)
#define LORA_FREQ 868.0
#define LORA_BW 125.0
#define LORA_SF 7
#define LORA_CR 5
#define LORA_SYNC_WORD 0x12
#define LORA_POWER 17

// LoRa Pins (SPI1)
#define LORA_NSS_GPIO_PORT  GPIOB
#define LORA_NSS_PIN        GPIO_PIN_12 // PB12
#define LORA_RESET_GPIO_PORT GPIOC
#define LORA_RESET_PIN      GPIO_PIN_7  // PC7
#define LORA_DIO0_GPIO_PORT GPIOA
#define LORA_DIO0_PIN       GPIO_PIN_1  // PA1

// Sensor Pins
#define DHT22_GPIO_PORT     GPIOA
#define DHT22_PIN           GPIO_PIN_8

#define CO2_PWM_TIMER       htim3
#define CO2_PWM_CHANNEL     TIM_CHANNEL_1

#define DUST_UART           huart1
#define SENSOR_I2C          hi2c1

#define DEBUG_UART          huart2

// Buffer Sizes
#define CO2_READINGS_BUFFER_SIZE 150
#define DUST_READINGS_BUFFER_SIZE 150

#endif // CONFIG_H

