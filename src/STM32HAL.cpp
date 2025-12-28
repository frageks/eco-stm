#include "STM32HAL.h"

STM32HAL::STM32HAL(SPI_HandleTypeDef* hspi)
    // Значення для RadioLibHal: input, output, low, high, rising, falling
    : RadioLibHal(GPIO_MODE_INPUT, GPIO_MODE_OUTPUT_PP,
                  GPIO_PIN_RESET, GPIO_PIN_SET,
                  GPIO_MODE_IT_RISING, GPIO_MODE_IT_FALLING),
      _hspi(hspi) {}

void STM32HAL::init() {}
void STM32HAL::term() {}

GPIO_TypeDef* STM32HAL::idx_to_port(uint32_t pin) {
    uint8_t port_idx = (pin >> 16) & 0xFF;
    switch (port_idx) {
        case 0: return GPIOA;
        case 1: return GPIOB;
        case 2: return GPIOC;
        case 3: return GPIOD;
        default: return GPIOA;
    }
}

uint16_t STM32HAL::get_raw_pin(uint32_t pin) {
    return static_cast<uint16_t>(pin & 0xFFFF);
}

void STM32HAL::pinMode(uint32_t, uint32_t) {
    // Піни налаштовані CubeMX; нічого не робимо
}

void STM32HAL::digitalWrite(uint32_t pin, uint32_t value) {
    HAL_GPIO_WritePin(idx_to_port(pin), get_raw_pin(pin), static_cast<GPIO_PinState>(value));
}

uint32_t STM32HAL::digitalRead(uint32_t pin) {
    return static_cast<uint32_t>(HAL_GPIO_ReadPin(idx_to_port(pin), get_raw_pin(pin)));
}

void STM32HAL::attachInterrupt(uint32_t, void (*)(void), uint32_t) {
    // Для SX1276 DIO0 часто не потрібні апаратні IRQ; залишимо порожньо
}

void STM32HAL::detachInterrupt(uint32_t) {
    // Порожньо
}

void STM32HAL::delay(RadioLibTime_t ms) {
    HAL_Delay(ms);
}

void STM32HAL::delayMicroseconds(RadioLibTime_t us) {
    // Груба затримка (для 100 МГц)
    uint32_t count = us * 10;
    while (count--) { __NOP(); }
}

RadioLibTime_t STM32HAL::millis() {
    return HAL_GetTick();
}

RadioLibTime_t STM32HAL::micros() {
    // Наближено: мс * 1000
    return HAL_GetTick() * 1000;
}

long STM32HAL::pulseIn(uint32_t pin, uint32_t state, RadioLibTime_t timeout) {
    uint32_t start = micros();
    // Чекаємо початку імпульсу
    while (digitalRead(pin) == state) {
        if ((micros() - start) > timeout) return 0;
    }
    while (digitalRead(pin) != state) {
        if ((micros() - start) > timeout) return 0;
    }
    uint32_t pulseStart = micros();
    while (digitalRead(pin) == state) {
        if ((micros() - start) > timeout) break;
    }
    return static_cast<long>(micros() - pulseStart);
}

void STM32HAL::spiBegin() {
    // SPI вже ініціалізовано CubeMX
}

void STM32HAL::spiBeginTransaction() {
    // Немає апаратної транзакції — пропускаємо
}

void STM32HAL::spiTransfer(uint8_t* out, size_t len, uint8_t* in) {
    HAL_SPI_TransmitReceive(_hspi, out, in, len, 1000);
}

void STM32HAL::spiEndTransaction() {
    // Пропускаємо
}

void STM32HAL::spiEnd() {}