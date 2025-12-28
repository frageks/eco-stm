#ifndef LORA_HANDLER_H
#define LORA_HANDLER_H

#include <RadioLib.h>
#include "Config.h"
#include "SensorPacket.h"

class LoRaHandler {
private:
    SX1276* radio;
    bool initialized;

public:
    LoRaHandler();
    ~LoRaHandler();

    bool begin();
    bool sendData(const SensorPacket& packet);
    bool isReady() const { return initialized; }
};

#endif // LORA_HANDLER_H

