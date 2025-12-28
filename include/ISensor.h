#ifndef ISENSOR_H
#define ISENSOR_H

#include "SensorPacket.h"

/**
 * Base interface for all sensor classes in STM32 implementation.
 */
class ISensor {
public:
    virtual ~ISensor() {}

    /**
     * Initialize the sensor hardware using HAL
     */
    virtual void begin() = 0;

    /**
     * Update sensor readings (called in main loop)
     * @return true if update was successful
     */
    virtual bool update() = 0;

    /**
     * Add sensor data to the binary packet
     * @param packet Reference to the packet to fill
     */
    virtual void addToPacket(SensorPacket& packet) = 0;
};

#endif // ISENSOR_H

