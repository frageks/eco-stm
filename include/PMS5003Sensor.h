#ifndef PMS5003_SENSOR_H
#define PMS5003_SENSOR_H

#include "ISensor.h"
#include "Config.h"

class PMS5003Sensor : public ISensor {
private:
    static const int DATA_LENGTH = 31;
    uint8_t dataBuffer[DATA_LENGTH];
    
    int pm1Buffer[DUST_READINGS_BUFFER_SIZE];
    int pm25Buffer[DUST_READINGS_BUFFER_SIZE];
    int pm10Buffer[DUST_READINGS_BUFFER_SIZE];
    int currentIndex;

    bool verifyChecksum(uint8_t* buffer, int length);
    int calculateAverage(int* buffer);
    void clearBuffers();

public:
    PMS5003Sensor();
    void begin() override;
    bool update() override;
    void addToPacket(SensorPacket& packet) override;
};

#endif // PMS5003_SENSOR_H

