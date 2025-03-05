#include "SerialLinkDriver.h"
#include "Arduino.h"

#include "./Display/Display.h"
#include "./InputHandler/InputHandler.h"
#include "./AppManager/AppManager.h"
#include "./Apps/MenuApp/MenuApp.h"
#include "./SerialLinkDriver/SerialLinkDriver.h"

extern Display display;

SerialLinkDriver::SerialLinkDriver() {}

void SerialLinkDriver::init()
{
    Serial.begin(115200);
    while (!Serial)
    {

        if (millis() > 5000)
            break;
    }
    sendPacket(SerialLinkDriver::HELLO, nullptr, 0);
    isConnected = waitForAck();
}

void SerialLinkDriver::update()
{
    if (!isConnected)
    {
        sendPacket(SerialLinkDriver::HELLO, nullptr, 0);
        isConnected = waitForAck();
    }

    if (isConnected)
    {
        readPacket();
    }
}

void SerialLinkDriver::getBatteryData()
{

    if (isConnected)
    {
        sendPacket(SerialLinkDriver::BATTERY, nullptr, 0);
    }
}

//could be subsription in the future
void SerialLinkDriver::getDashboardData()
{

    if (isConnected)
    {
        sendPacket(SerialLinkDriver::DASHBOARD, nullptr, 0);
    }
}

void SerialLinkDriver::readPacket()
{
    static uint8_t buffer[256];
    static size_t bufferIndex = 0;

    while (Serial.available() > 0)
    {
        uint8_t incomingByte = Serial.read();

        // Start of a new packet
        if (bufferIndex == 0 && incomingByte == START_BYTE)
        {
            buffer[bufferIndex++] = incomingByte;
        }
        // Waiting for packet type
        else if (bufferIndex == 1)
        {
            buffer[bufferIndex++] = incomingByte;
        }
        // Waiting for data length
        else if (bufferIndex == 2)
        {
            buffer[bufferIndex++] = incomingByte;

            if (incomingByte > 200)
            {
                bufferIndex = 0;
                return;
            }
        }
        // Read data bytes
        else if (bufferIndex < (3 + buffer[3] + 2))
        { // +2 for CRC byte
            buffer[bufferIndex++] = incomingByte;
        }

        // Check if the packet is complete
        if (bufferIndex >= (3 + buffer[3] + 2))
        {
            // Calculate CRC
            uint8_t calculatedCRC;
            calculateCRC(&buffer[1], bufferIndex - 2, calculatedCRC);
            Serial.print(calculatedCRC);

            Serial.println("\n--- Packet Received ---");
            Serial.print("Raw Bytes (HEX): ");
            for (size_t i = 0; i < bufferIndex; i++)
            {
                Serial.print(buffer[i], HEX);
                Serial.print(" ");
            }
            Serial.println();

            // DEBUG: Print key fields
            Serial.print("Packet Type: 0x");
            Serial.println(buffer[2], HEX); // Second byte is type
            Serial.print("Data Length: ");
            Serial.println(buffer[3]); // Third byte is length
            Serial.print("Calculated CRC: 0x");
            Serial.println(calculatedCRC, HEX);
            Serial.print("Received CRC: 0x");
            Serial.println(buffer[bufferIndex - 1], HEX);

            // Verify CRC
            if (calculatedCRC == buffer[bufferIndex - 1])
            {
                processPacket(buffer[2], buffer, bufferIndex - 1);
            }
            else
            {

                // Optional: Add error handling for CRC mismatch
            }

            // Reset buffer
            bufferIndex = 0;
        }
    }
}

void SerialLinkDriver::processPacket(uint8_t packetType, uint8_t *buffer, size_t length)
{

    switch (packetType)
    {

    case BATTERY:
        if (length >= 24)
        {
            memcpy(batteryData, &buffer[4], 24);
        }
        break;
    case ACK:

        break;
    case DASHBOARD:
        if (length >= 9) { 
        

       
        dashboardInfo.rpm = static_cast<uint16_t>(buffer[4]) << 8 | buffer[5]; 

       
        dashboardInfo.battery = buffer[6];      
        dashboardInfo.temperature = buffer[7];  

    
        uint8_t modeByte = buffer[7];
        dashboardInfo.speedMode = (modeByte >> 4) & 0x0F;  
        dashboardInfo.rideMode = modeByte & 0x0F;        
        }
        break;
        
    default:

        break;
    }
}

void SerialLinkDriver::sendPacket(PacketType type, const uint8_t *data, size_t length)
{
    Serial.flush();

    uint8_t packet[256];
    size_t packet_length = 0;

    buildPacketHeader(type, packet, packet_length);

    uint32_t timestamp = millis();
    memcpy(&packet[packet_length], &timestamp, 4);
    packet_length += 4;

    packet[packet_length] = length;
    packet_length++;

    if (data != nullptr && length > 0)
    {
        memcpy(&packet[packet_length], data, length);
        packet_length += length;
    }

    uint8_t crc;
    calculateCRC(packet, packet_length, crc);
    packet[packet_length] = crc;
    packet_length++;

    Serial.write(packet, packet_length);
    Serial.flush();
}

void SerialLinkDriver::buildPacketHeader(PacketType type, uint8_t *buffer, size_t &length)
{
    buffer[length] = START_BYTE;
    length++;

    buffer[length] = static_cast<uint8_t>(type);
    length++;
}

void SerialLinkDriver::calculateCRC(uint8_t *buffer, size_t length, uint8_t &crc)
{
    crc = 0;
    for (size_t i = 0; i < length; i++)
    {
        crc ^= buffer[i];
    }
}

bool SerialLinkDriver::waitForAck()
{
    unsigned long startTime = millis();
    unsigned long timeout = 1000;

    while (millis() - startTime < timeout)
    {
        if (Serial.available() > 0)
        {
            uint8_t incomingByte = Serial.read();

            if (incomingByte == START_BYTE)
            {
                if (Serial.available() > 0)
                {
                    uint8_t packetType = Serial.read();
                    if (packetType == ACK)
                    {

                        return true;
                    }
                }
            }
        }
    }

    return false;
}