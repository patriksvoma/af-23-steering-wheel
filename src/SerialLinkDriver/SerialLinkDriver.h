#ifndef SERIAL_LINK_DRIVER_H
#define SERIAL_LINK_DRIVER_H

#include <Arduino.h>

class SerialLinkDriver
{

private:
    bool isConnected = false;
    static const uint8_t START_BYTE = 0xAA;

public:
    // Dashboard info structure
    struct DashboardInfo {
        uint16_t rpm;
        uint8_t battery;
        float temperature;
        uint8_t speedMode;
        uint8_t rideMode =1;
        u8_t motorBreak=0;
    };
    
    DashboardInfo dashboardInfo;
    uint8_t batteryData[24];

    SerialLinkDriver();
    void init();
    void update();
    void getBatteryData();
    void getDashboardData();
    void changeSpeedMode(u8_t speedMode);
    void changeRideMode(u8_t rideMode);
    bool readPacket();
    void processPacket(uint8_t packetType, uint8_t *data, size_t dataLength);
    void sendPacket(uint8_t packetType, const uint8_t *data, size_t length);
    void changeBreak(bool plus);
    uint8_t calculateCRC(uint8_t *buffer, size_t length);
    bool waitForAck();
};

#endif