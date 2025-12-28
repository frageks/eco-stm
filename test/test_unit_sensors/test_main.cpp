#define private public
#define protected public

#include <unity.h>
#include <string.h>
#include "SensorPacket.h"
#include "DHT22Sensor.h"
#include "MHZ19BSensor.h"
#include "PMS5003Sensor.h"
#include "HM3301Sensor.h"
#include "stm32f4xx_hal.h"

#undef private
#undef protected

// Define externs required by sensors
I2C_HandleTypeDef hi2c1;
UART_HandleTypeDef huart1;
TIM_HandleTypeDef htim3;
UART_HandleTypeDef huart2;

// --- Helpers ----------------------------------------------------------------

static void resetPacket(SensorPacket& p) {
    memset(&p, 0, sizeof(p));
}

// --- Tests ------------------------------------------------------------------

void test_packet_packed_size() {
    TEST_ASSERT_EQUAL_UINT32(18, sizeof(SensorPacket));
}

void test_dht22_addToPacket_scaling() {
    DHT22Sensor dht;
    dht.temperature = 23.5f;
    dht.humidity = 40.7f;
    SensorPacket pkt;
    resetPacket(pkt);
    dht.addToPacket(pkt);
    TEST_ASSERT_EQUAL_INT16(235, pkt.temperature);
    TEST_ASSERT_EQUAL_UINT16(407, pkt.humidity);
}

void test_mhz19b_handleCapture_and_average() {
    MHZ19BSensor co2;
    // Simulate some measurements
    co2.handleCapture(2000, 10000); // 1000 ppm
    co2.handleCapture(3000, 10000); // 1500 ppm
    SensorPacket pkt;
    resetPacket(pkt);
    co2.addToPacket(pkt);
    // Average (1000 + 1500) / 2 = 1250
    TEST_ASSERT_EQUAL_UINT16(1250, pkt.co2);
}

void test_pms5003_calculateAverage() {
    PMS5003Sensor pms;
    memset(pms.pm1Buffer, 0, sizeof(pms.pm1Buffer));
    pms.pm1Buffer[0] = 10;
    pms.pm1Buffer[1] = 20;
    TEST_ASSERT_EQUAL_INT(15, pms.calculateAverage(pms.pm1Buffer));
}

void test_hm3301_calculateAverage() {
    HM3301Sensor hm;
    memset(hm.pm1Buffer, 0, sizeof(hm.pm1Buffer));
    hm.pm1Buffer[0] = 100;
    hm.pm1Buffer[1] = 200;
    TEST_ASSERT_EQUAL_INT(150, hm.calculateAverage(hm.pm1Buffer));
}

void test_pms5003_checksum_valid() {
    PMS5003Sensor pms;
    uint8_t frame[31] = {0};
    frame[0] = 0x4d;               // Second start byte (first 0x42 is added in verifyChecksum)
    frame[3] = 0x00; frame[4] = 0x0A; // pm1 = 10
    frame[5] = 0x00; frame[6] = 0x14; // pm2.5 = 20
    frame[7] = 0x00; frame[8] = 0x1E; // pm10 = 30
    
    // Calculate checksum
    uint16_t sum = 0x42; // First start byte
    for (int i = 0; i < 29; i++) {
        sum += frame[i];
    }
    frame[29] = (sum >> 8) & 0xFF;
    frame[30] = sum & 0xFF;
    
    TEST_ASSERT_TRUE(pms.verifyChecksum(frame, 31));
}

void test_hm3301_checksum_valid() {
    HM3301Sensor hm;
    uint8_t data[29] = {0};
    data[10] = 0x00; data[11] = 0x0A; // pm1 = 10
    data[12] = 0x00; data[13] = 0x14; // pm2.5 = 20
    data[14] = 0x00; data[15] = 0x1E; // pm10 = 30
    
    uint8_t sum = 0;
    for (int i = 0; i < 28; i++) sum += data[i];
    data[28] = sum;
    
    TEST_ASSERT_TRUE(hm.verifyChecksum(data));
}

// --- Main -------------------------------------------------------------------

int main(int argc, char **argv) {
    UNITY_BEGIN();
    RUN_TEST(test_packet_packed_size);
    RUN_TEST(test_dht22_addToPacket_scaling);
    RUN_TEST(test_mhz19b_handleCapture_and_average);
    RUN_TEST(test_pms5003_calculateAverage);
    RUN_TEST(test_hm3301_calculateAverage);
    RUN_TEST(test_pms5003_checksum_valid);
    RUN_TEST(test_hm3301_checksum_valid);
    return UNITY_END();
}

