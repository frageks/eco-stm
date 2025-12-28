#include "LoRaHandler.h"
#include "STM32HAL.h"
#include <stdio.h>

// External SPI handle from main.c
extern SPI_HandleTypeDef hspi2;

// RadioLib Module setup
// Pin mapping for RadioLib STM32 HAL:
// NSS, DIO0, DIO1, RESET
static Module* radioModule;
static STM32HAL* radioHal;

// ... у конструкторі LoRaHandler ...
LoRaHandler::LoRaHandler() : radio(nullptr), initialized(false) {
    // Initialize RadioLib HAL з використанням hspi2
    radioHal = new STM32HAL(&hspi2);

    uint32_t nss = ST_PIN(LORA_NSS_GPIO_PORT, LORA_NSS_PIN);
    uint32_t dio0 = ST_PIN(LORA_DIO0_GPIO_PORT, LORA_DIO0_PIN);
    uint32_t rst = ST_PIN(LORA_RESET_GPIO_PORT, LORA_RESET_PIN);

    // RadioLib Module expects: HAL, CS, DI0, DI1, RST
    radioModule = new Module(radioHal, nss, dio0, RADIOLIB_NC, rst);
}

LoRaHandler::~LoRaHandler() {
    if (radio) delete radio;
    if (radioModule) delete radioModule;
    if (radioHal) delete radioHal;
}

bool LoRaHandler::begin() {
    radio = new SX1276(radioModule);

    // Initializing SX1276 with config from Config.h
    int state = radio->begin(LORA_FREQ, LORA_BW, LORA_SF, LORA_CR, LORA_SYNC_WORD, LORA_POWER);

    if (state == RADIOLIB_ERR_NONE) {
        initialized = true;
        return true;
    }

    return false;
}

bool LoRaHandler::sendData(const SensorPacket& packet) {
    if (!initialized) return false;

    // Sending binary data
    int state = radio->transmit((uint8_t*)&packet, sizeof(SensorPacket));

    return (state == RADIOLIB_ERR_NONE);
}

