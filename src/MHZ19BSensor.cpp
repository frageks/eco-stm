#include "MHZ19BSensor.h"
#include <string.h>

extern TIM_HandleTypeDef CO2_PWM_TIMER;

static MHZ19BSensor* instance = nullptr;

MHZ19BSensor::MHZ19BSensor() : currentIndex(0) {
    instance = this;
    clearBuffer();
}

void MHZ19BSensor::begin() {
    HAL_TIM_IC_Start_IT(&CO2_PWM_TIMER, CO2_PWM_CHANNEL);
}

bool MHZ19BSensor::update() {
    // Logic is handled via interrupts (handleCapture)
    return true; 
}

void MHZ19BSensor::handleCapture(uint32_t high_time, uint32_t period) {
    if (period == 0) return;
    
    // MH-Z19B Formula: C = 5000 * (Th - 2ms) / (Th + Tl - 4ms)
    // For 1004ms period: Th is high time, Tl is low time
    // Simplified: ppm = 5000 * (high_time) / period
    
    float ppm = 5000.0f * (float)high_time / (float)period;
    
    if (ppm > 0 && ppm < 10000) {
        readingsBuffer[currentIndex] = ppm;
        currentIndex = (currentIndex + 1) % CO2_READINGS_BUFFER_SIZE;
    }
}

float MHZ19BSensor::calculateAverage() {
    float sum = 0;
    int count = 0;
    for (int i = 0; i < CO2_READINGS_BUFFER_SIZE; i++) {
        if (readingsBuffer[i] > 0) {
            sum += readingsBuffer[i];
            count++;
        }
    }
    return count > 0 ? sum / count : 0;
}

void MHZ19BSensor::addToPacket(SensorPacket& packet) {
    packet.co2 = (uint16_t)(calculateAverage() + 0.5f);
    clearBuffer();
}

void MHZ19BSensor::clearBuffer() {
    memset(readingsBuffer, 0, sizeof(readingsBuffer));
}

// Global HAL Callback for Timer Input Capture
extern "C" void HAL_TIM_IC_CaptureCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == CO2_PWM_TIMER.Instance) {
        // Here we would typically read two capture values:
        // Channel 1: Falling edge (Pulse width)
        // Channel 2: Rising edge (Period)
        // Assuming PWM Input mode is configured in CubeMX
        uint32_t high_time = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_1);
        uint32_t period = HAL_TIM_ReadCapturedValue(htim, TIM_CHANNEL_2);
        
        if (instance) {
            instance->handleCapture(high_time, period);
        }
    }
}

