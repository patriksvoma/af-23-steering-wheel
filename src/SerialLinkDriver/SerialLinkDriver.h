#ifndef SERIAL_LINK_DRIVER_H
#define SERIAL_LINK_DRIVER_H

#include "pico/stdlib.h"
#include <cstdint>

struct DashboardInfo{
  uint16_t rpm;
  uint8_t battery;
  uint8_t temperature;
  uint8_t speedMode;
  uint8_t rideMode;
};

class SerialLinkDriver {
public:
 
    enum PacketType : uint8_t {
        BUTTONS = 0x01,
        DASHBOARD = 0x02,
        BATTERY = 0x03,
        STATUS = 0x04,
        HELLO = 0x00,
        ACK = 0x06
    };

  SerialLinkDriver();
  

    
    void init();
    void update();
    
    bool waitForAck();

    void getBatteryData();
    void getDashboardData();
    uint8_t batteryData[8][3];
    DashboardInfo dashboardInfo;



  

    bool isConnected; //Indicates if the steering wheel is connect to the controll unit 



private:
 void buildPacketHeader(PacketType type, uint8_t* buffer, size_t& length);
    void calculateCRC(uint8_t* buffer, size_t length, uint8_t& crc);

   
  void sendPacket(PacketType type, const uint8_t* data, size_t length);
    void readPacket();
    void processPacket(uint8_t packetType, uint8_t* buffer, size_t length);

 
    static const uint START_BYTE = 0xAA;
};

#endif 
