#ifndef DHT22_SENSOR_H
#define DHT22_SENSOR_H

#include "ISensor.h"
#include "Config.h"

class DHT22Sensor : public ISensor {
private:
    float temperature;
    float humidity;

    void setPinOutput();
    void setPinInput();
    uint8_t readByte();
    void delayUs(uint32_t us);

public:
    DHT22Sensor();
    void begin() override;
    bool update() override;
    void addToPacket(SensorPacket& packet) override;
};

#endif // DHT22_SENSOR_H

