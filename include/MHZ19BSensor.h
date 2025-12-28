#ifndef MHZ19B_SENSOR_H
#define MHZ19B_SENSOR_H

#include "ISensor.h"
#include "Config.h"

class MHZ19BSensor : public ISensor {
private:
    float readingsBuffer[CO2_READINGS_BUFFER_SIZE];
    int currentIndex;

    float calculateAverage();
    void clearBuffer();

public:
    MHZ19BSensor();
    void begin() override;
    bool update() override;
    void addToPacket(SensorPacket& packet) override;
    
    // This should be called from the Input Capture callback
    void handleCapture(uint32_t high_time, uint32_t period);
};

#endif // MHZ19B_SENSOR_H

