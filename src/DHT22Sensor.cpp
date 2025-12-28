#include "DHT22Sensor.h"
#include <string.h>

DHT22Sensor::DHT22Sensor() : temperature(0), humidity(0) {}

void DHT22Sensor::begin() {
    // GPIO initialized by CubeMX based on Config.h
}

void DHT22Sensor::delayUs(uint32_t us) {
    // Assuming 100MHz HCLK. Simple loop for microsecond delay
    // For more precision, use a hardware timer (e.g., TIM3)
    uint32_t count = us * 10; 
    while(count--) {
        __NOP();
    }
}

void DHT22Sensor::setPinOutput() {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DHT22_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
    GPIO_InitStruct.Pull = GPIO_NOPULL;
    GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(DHT22_GPIO_PORT, &GPIO_InitStruct);
}

void DHT22Sensor::setPinInput() {
    GPIO_InitTypeDef GPIO_InitStruct = {0};
    GPIO_InitStruct.Pin = DHT22_PIN;
    GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
    GPIO_InitStruct.Pull = GPIO_PULLUP;
    HAL_GPIO_Init(DHT22_GPIO_PORT, &GPIO_InitStruct);
}

bool DHT22Sensor::update() {
    uint8_t data[5] = {0};

    // Start signal
    setPinOutput();
    HAL_GPIO_WritePin(DHT22_GPIO_PORT, DHT22_PIN, GPIO_PIN_RESET);
    HAL_Delay(20); // 20ms
    HAL_GPIO_WritePin(DHT22_GPIO_PORT, DHT22_PIN, GPIO_PIN_SET);
    delayUs(30);
    setPinInput();

    // Wait for response
    uint32_t timeout = 10000;
    while(HAL_GPIO_ReadPin(DHT22_GPIO_PORT, DHT22_PIN) == GPIO_PIN_SET) {
        if (--timeout == 0) return false;
    }
    
    // Wait for 80us low and 80us high
    timeout = 10000;
    while(HAL_GPIO_ReadPin(DHT22_GPIO_PORT, DHT22_PIN) == GPIO_PIN_RESET) {
        if (--timeout == 0) return false;
    }
    timeout = 10000;
    while(HAL_GPIO_ReadPin(DHT22_GPIO_PORT, DHT22_PIN) == GPIO_PIN_SET) {
        if (--timeout == 0) return false;
    }

    // Read 40 bits
    for (int i = 0; i < 40; i++) {
        timeout = 10000;
        while(HAL_GPIO_ReadPin(DHT22_GPIO_PORT, DHT22_PIN) == GPIO_PIN_RESET) {
            if (--timeout == 0) return false;
        }
        delayUs(40);
        if (HAL_GPIO_ReadPin(DHT22_GPIO_PORT, DHT22_PIN) == GPIO_PIN_SET) {
            data[i/8] |= (1 << (7 - (i%8)));
            timeout = 10000;
            while(HAL_GPIO_ReadPin(DHT22_GPIO_PORT, DHT22_PIN) == GPIO_PIN_SET) {
                if (--timeout == 0) return false;
            }
        }
    }

    // Checksum
    if (data[4] != ((data[0] + data[1] + data[2] + data[3]) & 0xFF)) {
        return false;
    }

    humidity = ((data[0] << 8) | data[1]) * 0.1f;
    temperature = (((data[2] & 0x7F) << 8) | data[3]) * 0.1f;
    if (data[2] & 0x80) temperature *= -1;

    return true;
}

void DHT22Sensor::addToPacket(SensorPacket& packet) {
    packet.temperature = (int16_t)(temperature * 10);
    packet.humidity = (uint16_t)(humidity * 10);
}

