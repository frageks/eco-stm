#ifndef HM3301_SENSOR_H
#define HM3301_SENSOR_H

#include "ISensor.h"
#include "Config.h"

class HM3301Sensor : public ISensor {
private:
    static const uint8_t I2C_ADDR = 0x40 << 1;
    uint8_t dataBuffer[30];
    
    int pm1Buffer[DUST_READINGS_BUFFER_SIZE];
    int pm25Buffer[DUST_READINGS_BUFFER_SIZE];
    int pm10Buffer[DUST_READINGS_BUFFER_SIZE];
    int currentIndex;

    bool verifyChecksum(uint8_t* data);
    int calculateAverage(int* buffer);
    void clearBuffers();

public:
    HM3301Sensor();
    void begin() override;
    bool update() override;
    void addToPacket(SensorPacket& packet) override;
};

#endif // HM3301_SENSOR_H

