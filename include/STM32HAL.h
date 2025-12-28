#ifndef STM32_HAL_H
#define STM32_HAL_H

#include <RadioLib.h>
#include "main.h"

#define ST_PIN(port, pin) (((uint32_t)port_to_idx(port) << 16) | (uint32_t)pin)

class STM32HAL : public RadioLibHal {
public:
    explicit STM32HAL(SPI_HandleTypeDef* hspi);

    // Обов’язкові методи RadioLibHal
    void pinMode(uint32_t pin, uint32_t mode) override;
    void digitalWrite(uint32_t pin, uint32_t value) override;
    uint32_t digitalRead(uint32_t pin) override;
    void attachInterrupt(uint32_t interruptNum, void (*interruptCb)(void), uint32_t mode) override;
    void detachInterrupt(uint32_t interruptNum) override;
    void delay(RadioLibTime_t ms) override;
    void delayMicroseconds(RadioLibTime_t us) override;
    RadioLibTime_t millis() override;
    RadioLibTime_t micros() override;
    long pulseIn(uint32_t pin, uint32_t state, RadioLibTime_t timeout) override;
    void spiBegin() override;
    void spiBeginTransaction() override;
    void spiTransfer(uint8_t* out, size_t len, uint8_t* in) override;
    void spiEndTransaction() override;
    void spiEnd() override;

    // Необов’язкові
    void init() override;
    void term() override;

private:
    SPI_HandleTypeDef* _hspi;
    GPIO_TypeDef* idx_to_port(uint32_t pin);
    uint16_t get_raw_pin(uint32_t pin);
};

// Допоміжна функція для перетворення порта в індекс
inline uint8_t port_to_idx(GPIO_TypeDef* port) {
    if (port == GPIOA) return 0;
    if (port == GPIOB) return 1;
    if (port == GPIOC) return 2;
    if (port == GPIOD) return 3;
    return 0;
}

#endif