#include "HM3301Sensor.h"
#include <string.h>

extern I2C_HandleTypeDef SENSOR_I2C;

HM3301Sensor::HM3301Sensor() : currentIndex(0) {
    clearBuffers();
}

void HM3301Sensor::begin() {
    // I2C initialized by CubeMX
    // Optional: send init command if needed by sensor
}

bool HM3301Sensor::update() {
    if (HAL_I2C_Master_Receive(&SENSOR_I2C, I2C_ADDR, dataBuffer, 29, 100) == HAL_OK) {
        if (verifyChecksum(dataBuffer)) {
            pm1Buffer[currentIndex] = (dataBuffer[10] << 8) | dataBuffer[11];
            pm25Buffer[currentIndex] = (dataBuffer[12] << 8) | dataBuffer[13];
            pm10Buffer[currentIndex] = (dataBuffer[14] << 8) | dataBuffer[15];
            
            currentIndex = (currentIndex + 1) % DUST_READINGS_BUFFER_SIZE;
            return true;
        }
    }
    return false;
}

bool HM3301Sensor::verifyChecksum(uint8_t* data) {
    uint8_t sum = 0;
    for (int i = 0; i < 28; i++) {
        sum += data[i];
    }
    return (sum == data[28]);
}

int HM3301Sensor::calculateAverage(int* buffer) {
    int sum = 0;
    int count = 0;
    for (int i = 0; i < DUST_READINGS_BUFFER_SIZE; i++) {
        if (buffer[i] > 0) {
            sum += buffer[i];
            count++;
        }
    }
    return count > 0 ? sum / count : 0;
}

void HM3301Sensor::addToPacket(SensorPacket& packet) {
    packet.pm1_0 = (uint16_t)calculateAverage(pm1Buffer);
    packet.pm2_5 = (uint16_t)calculateAverage(pm25Buffer);
    packet.pm10 = (uint16_t)calculateAverage(pm10Buffer);
    clearBuffers();
}

void HM3301Sensor::clearBuffers() {
    memset(pm1Buffer, 0, sizeof(pm1Buffer));
    memset(pm25Buffer, 0, sizeof(pm25Buffer));
    memset(pm10Buffer, 0, sizeof(pm10Buffer));
}

