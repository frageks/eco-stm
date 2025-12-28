#ifndef SENSOR_PACKET_H
#define SENSOR_PACKET_H

#include <stdint.h>

/**
 * Binary packet structure for LoRa transmission.
 * Packed attribute ensures no padding between fields.
 */
struct __attribute__((packed)) SensorPacket {
    uint16_t device_id;
    uint16_t co2;
    uint16_t pm1_0;
    uint16_t pm2_5;
    uint16_t pm10;
    int16_t temperature; // Value * 10 (e.g., 255 for 25.5C)
    uint16_t humidity;    // Value * 10
    uint32_t uptime;     // Uptime in seconds
};

#endif // SENSOR_PACKET_H

