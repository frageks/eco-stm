#include "PMS5003Sensor.h"
#include <string.h>

extern UART_HandleTypeDef DUST_UART;

PMS5003Sensor::PMS5003Sensor() : currentIndex(0) {
    clearBuffers();
}

void PMS5003Sensor::begin() {
    // UART initialized by CubeMX
}

bool PMS5003Sensor::update() {
    uint8_t startByte;
    // Look for start byte 0x42
    if (HAL_UART_Receive(&DUST_UART, &startByte, 1, 10) == HAL_OK && startByte == 0x42) {
        // Read the rest of the frame
        if (HAL_UART_Receive(&DUST_UART, dataBuffer, DATA_LENGTH, 100) == HAL_OK) {
            if (dataBuffer[0] == 0x4d) { // Second start byte
                if (verifyChecksum(dataBuffer, DATA_LENGTH)) {
                    pm1Buffer[currentIndex] = (dataBuffer[3] << 8) | dataBuffer[4];
                    pm25Buffer[currentIndex] = (dataBuffer[5] << 8) | dataBuffer[6];
                    pm10Buffer[currentIndex] = (dataBuffer[7] << 8) | dataBuffer[8];

                    currentIndex = (currentIndex + 1) % DUST_READINGS_BUFFER_SIZE;
                    return true;
                }
            }
        }
    }
    return false;
}

bool PMS5003Sensor::verifyChecksum(uint8_t* buffer, int length) {
    uint16_t sum = 0x42; // First start byte
    for (int i = 0; i < (length - 2); i++) {
        sum += buffer[i];
    }
    uint16_t check = (buffer[length - 2] << 8) | buffer[length - 1];
    return (sum == check);
}

int PMS5003Sensor::calculateAverage(int* buffer) {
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

void PMS5003Sensor::addToPacket(SensorPacket& packet) {
    packet.pm1_0 = (uint16_t)calculateAverage(pm1Buffer);
    packet.pm2_5 = (uint16_t)calculateAverage(pm25Buffer);
    packet.pm10 = (uint16_t)calculateAverage(pm10Buffer);
    clearBuffers();
}

void PMS5003Sensor::clearBuffers() {
    memset(pm1Buffer, 0, sizeof(pm1Buffer));
    memset(pm25Buffer, 0, sizeof(pm25Buffer));
    memset(pm10Buffer, 0, sizeof(pm10Buffer));
}

