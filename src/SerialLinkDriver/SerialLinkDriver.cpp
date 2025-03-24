#include "SerialLinkDriver.h"
#include "Arduino.h"

// Add debug control - can disable all debug prints with one change
#define SERIAL_LINK_DEBUG true

// Debug print macro
#define DEBUG_PRINT(x) if(SERIAL_LINK_DEBUG) { Serial.print("[SLD] "); Serial.println(x); }
#define DEBUG_PRINTF(format, ...) if(SERIAL_LINK_DEBUG) { Serial.print("[SLD] "); Serial.printf(format, __VA_ARGS__); Serial.println(); }


// Standardized packet types to match steeringWheel module
#define START_BYTE 0xAA
#define ACK_PACKET_TYPE 0x06
#define BATTERY_PACKET_TYPE 0x03
#define DASH_PACKET_TYPE 0x02
#define HELLO_PACKET_TYPE 0x00
#define SPEED_PACKET_TYPE 0x04
#define MODE_PACKET_TYPE 0x05
#define BREAK_PACKET_TYPE 0x07




SerialLinkDriver::SerialLinkDriver() {}

void SerialLinkDriver::init()
{
    DEBUG_PRINT("Initializing SerialLinkDriver...");
    
    Serial1.setTX(0);
    Serial1.setRX(1);
    Serial1.setFIFOSize(64);
    Serial1.begin(115200);
    
    DEBUG_PRINT("Waiting for Serial1...");
    
    while (!Serial1)
    {
        if (millis() > 5000)
        {
            DEBUG_PRINT("Serial1 timeout after 5 seconds");
            break;
        }
    }
    
    DEBUG_PRINT("Sending initial HELLO packet");
    sendPacket(HELLO_PACKET_TYPE, nullptr, 0);
    
    isConnected = waitForAck();
    DEBUG_PRINTF("Initial connection result: %s", isConnected ? "CONNECTED" : "FAILED");
}

void SerialLinkDriver::update()
{
    static unsigned long lastAttempt = 0;
    unsigned long now = millis();
    
    // Limit reconnection attempts to once per second
    if (!isConnected && (now - lastAttempt > 1000))
    {
        DEBUG_PRINT("Not connected. Sending hello packet...");
        sendPacket(HELLO_PACKET_TYPE, nullptr, 0);
        isConnected = waitForAck();
        DEBUG_PRINTF("Connection attempt result: %s", isConnected ? "CONNECTED" : "FAILED");
        lastAttempt = now;
    }

    if (isConnected)
    {
        bool packetReceived = readPacket();
        if (packetReceived) {
            DEBUG_PRINT("Successfully processed a packet");
        }
    }
}

void SerialLinkDriver::getBatteryData()
{
    if (isConnected)
    {
        DEBUG_PRINT("Requesting battery data");
        sendPacket(BATTERY_PACKET_TYPE, nullptr, 0);
    }
    else
    {
        DEBUG_PRINT("Cannot request battery data - not connected");
    }
}

void SerialLinkDriver::getDashboardData()
{
    if (isConnected)
    {
        DEBUG_PRINT("Requesting dashboard data");
        sendPacket(DASH_PACKET_TYPE, nullptr, 0);
    }
    else
    {
        DEBUG_PRINT("Cannot request dashboard data - not connected");
    }
}

bool SerialLinkDriver::readPacket()
{
    static uint8_t buffer[256];
    static size_t bufferIndex = 0;
    bool packetProcessed = false;

    // Debug bytes available
    if (Serial1.available() > 0) {
        DEBUG_PRINTF("Serial1 has %d bytes available", Serial1.available());
    }

    while (Serial1.available() > 0)
    {
        uint8_t incomingByte = Serial1.read();

        // Start of a new packet
        if (bufferIndex == 0 && incomingByte == START_BYTE)
        {
            DEBUG_PRINT("Found START_BYTE");
            buffer[bufferIndex++] = incomingByte;
        }
        // Continue adding bytes to the buffer if we've already started a packet
        else if (bufferIndex > 0)
        {
            buffer[bufferIndex++] = incomingByte;
            
            // Prevent buffer overflow
            if (bufferIndex >= 256)
            {
                DEBUG_PRINT("Buffer overflow! Resetting buffer");
                bufferIndex = 0;
                return false;
            }

            // Once we've read the header + timestamp + data length byte
            if (bufferIndex == 7)
            {
                // Read the data length
                uint8_t dataLength = buffer[6];
                DEBUG_PRINTF("Packet header received. Data length: %d", dataLength);
                
                // Make sure the data length is reasonable
                if (dataLength > 200)
                {
                    DEBUG_PRINTF("Invalid data length: %d. Resetting buffer", dataLength);
                    bufferIndex = 0;
                    return false;
                }
            }
            
            // Check if we have a complete packet
            if (bufferIndex >= 8) // We have at least the header and length byte
            {
                uint8_t dataLength = buffer[6];
                size_t expectedPacketLength = 8 + dataLength; // header(7) + data + CRC(1)
                DEBUG_PRINTF("Buffer Index: %d", bufferIndex);
                
                // If we have read the complete packet
                if (bufferIndex >= expectedPacketLength)
                {
                    DEBUG_PRINT("Complete packet received");
                    
                    // Calculate CRC
                    uint8_t calculatedCRC = calculateCRC(buffer, bufferIndex - 1);
                    uint8_t receivedCRC = buffer[bufferIndex - 1];
                    
                    DEBUG_PRINT("--- Packet Received ---");
                    DEBUG_PRINT("Raw Bytes (HEX): ");
                    String hexData = "";
                    for (size_t i = 0; i < bufferIndex; i++)
                    {
                        char hex[4];
                        sprintf(hex, "%02X ", buffer[i]);
                        hexData += hex;
                    }
                    DEBUG_PRINT(hexData);
                    
                    DEBUG_PRINTF("Packet Type: 0x%02X", buffer[1]);
                    DEBUG_PRINTF("Data Length: %d", buffer[6]);
                    DEBUG_PRINTF("Calculated CRC: 0x%02X", calculatedCRC);
                    DEBUG_PRINTF("Received CRC: 0x%02X", receivedCRC);
                    
                    // Verify CRC
                    if (calculatedCRC == receivedCRC)
                    {
                        // Extract packet components
                        uint8_t packetType = buffer[1];
                        uint8_t* data = &buffer[7]; // Data starts after header
                        
                        DEBUG_PRINTF("Processing packet type: 0x%02X", packetType);
                        
                        // Process the packet
                        processPacket(packetType, data, dataLength);
                        packetProcessed = true;
                    }
                    else
                    {
                        DEBUG_PRINT("CRC mismatch, discarding packet");
                    }
                    
                    // Reset buffer for next packet
                    bufferIndex = 0;
                }
            }
        }
    }
    
    return packetProcessed;
}

void SerialLinkDriver::processPacket(uint8_t packetType, uint8_t *data, size_t dataLength)
{
    switch (packetType)
    {
    case BATTERY_PACKET_TYPE:
        if (dataLength >= 24)
        {
            DEBUG_PRINT("Received battery data:");
            String batteryHex = "";
            for (int i = 0; i < 24; i++) {
                char hex[4];
                sprintf(hex, "%02X ", data[i]);
                batteryHex += hex;
            }
            DEBUG_PRINT(batteryHex);
            
            // Copy battery data directly
            memcpy(batteryData, data, 24);
            
            // Print the first few values
            DEBUG_PRINTF("Cell 1: Voltage=%d, Temp=%d, Status=%d", 
                batteryData[0], batteryData[1], batteryData[2]);
        }
        else
        {
            DEBUG_PRINTF("Battery data too short: %d bytes", dataLength);
        }
        break;
        
    case ACK_PACKET_TYPE:
        DEBUG_PRINT("Received ACK packet");
        break;
        
    case DASH_PACKET_TYPE:
        if (dataLength >= 7) 
        {
            DEBUG_PRINT("Received dashboard data");
            
            // Parse dashboard data according to the protocol
            // RPM (2 bytes, big endian)
            dashboardInfo.rpm = static_cast<uint16_t>(data[0]) << 8 | data[1];
            
            // Temperature
            u16_t temp = static_cast<uint16_t>(data[2]) << 8 | data[3];
            dashboardInfo.temperature = float(temp) / 100.0;


            
            // Speed
            dashboardInfo.battery = data[4];
            
            // Status flags
            uint8_t statusByte = data[5];

            uint8_t breakValue = data[6];


            dashboardInfo.speedMode = (statusByte >> 4) & 0x0F;
            dashboardInfo.rideMode = statusByte & 0x0F;
            dashboardInfo.motorBreak = breakValue;
            
            DEBUG_PRINTF("Dashboard: RPM=%d, Temp=%.2f, Speed=%d, Mode=%d:%d, Break=%d", 
                dashboardInfo.rpm, dashboardInfo.temperature,
                dashboardInfo.battery, dashboardInfo.speedMode, dashboardInfo.rideMode,breakValue);
        }
        else
        {
            DEBUG_PRINTF("Dashboard data too short: %d bytes", dataLength);
        }
        break;
        
    default:
        DEBUG_PRINTF("Unknown packet type: 0x%02X", packetType);
        break;
    }
}

void SerialLinkDriver::changeSpeedMode(u8_t speedMode){
    uint8_t data[1];
    data[0] = speedMode;
sendPacket(SPEED_PACKET_TYPE,data,1);
}

void SerialLinkDriver::changeRideMode(u8_t rideMode){
    uint8_t data[1];
    data[0] = rideMode;
sendPacket(MODE_PACKET_TYPE,data,1);
}

void SerialLinkDriver::changeBreak(bool plus){
    u8_t data[1];
    if(plus){
        data[0] = 10;
    }
    else{
        data[0] = 20;
    }
    sendPacket(BREAK_PACKET_TYPE,data,1);
}

void SerialLinkDriver::sendPacket(uint8_t packetType, const uint8_t *data, size_t length)
{
    Serial1.flush();

    uint8_t packet[256];
    size_t packetIndex = 0;

    // Add start byte
    packet[packetIndex++] = START_BYTE;
    
    // Add packet type
    packet[packetIndex++] = packetType;
    
    // Add timestamp (4 bytes), big-endian
    uint32_t timestamp = millis();
    packet[packetIndex++] = (timestamp >> 24) & 0xFF;
    packet[packetIndex++] = (timestamp >> 16) & 0xFF;
    packet[packetIndex++] = (timestamp >> 8) & 0xFF;
    packet[packetIndex++] = timestamp & 0xFF;
    
    // Add data length
    packet[packetIndex++] = length;
    
    // Add data
    if (data != nullptr && length > 0)
    {
        memcpy(&packet[packetIndex], data, length);
        packetIndex += length;
    }
    
    // Calculate CRC
    uint8_t crc = calculateCRC(packet, packetIndex);
    packet[packetIndex++] = crc;

    // Debug output
    DEBUG_PRINT("Sending packet:");
    String packetHex = "";
    for (size_t i = 0; i < packetIndex; i++) {
        char hex[4];
        sprintf(hex, "%02X ", packet[i]);
        packetHex += hex;
    }
    DEBUG_PRINT(packetHex);

    // Send the packet
    size_t bytesWritten = Serial1.write(packet, packetIndex);
    DEBUG_PRINTF("Sent %d bytes", bytesWritten);
}

uint8_t SerialLinkDriver::calculateCRC(uint8_t *buffer, size_t length)
{
    uint8_t crc = 0;
    for (size_t i = 0; i < length; i++)
    {
        crc ^= buffer[i];
    }
    return crc;
}

bool SerialLinkDriver::waitForAck()
{
    unsigned long startTime = millis();
    unsigned long timeout = 200; // Match steeringWheel's timeout

    DEBUG_PRINT("Waiting for ACK...");
    
    while (millis() - startTime < timeout)
    {
        static uint8_t buffer[256];
        static size_t bufferIndex = 0;
        
        if (Serial1.available() > 0)
        {
            uint8_t incomingByte = Serial1.read();
            
            // Debug the incoming byte
            DEBUG_PRINTF("Received byte: 0x%02X", incomingByte);
            
            // Start of a new packet
            if (bufferIndex == 0 && incomingByte == START_BYTE)
            {
                buffer[bufferIndex++] = incomingByte;
            }
            // Continue adding bytes if we've started a packet
            else if (bufferIndex > 0)
            {
                buffer[bufferIndex++] = incomingByte;
                
                // Minimum ACK packet is 8 bytes (START_BYTE + type + timestamp(4) + length(0) + CRC)
                if (bufferIndex >= 8)
                {
                    // Check if it's an ACK packet
                    if (buffer[1] == ACK_PACKET_TYPE)
                    {
                        DEBUG_PRINT("Found ACK packet");
                        
                        // Validate CRC
                        uint8_t calculatedCRC = calculateCRC(buffer, bufferIndex - 1);
                        uint8_t receivedCRC = buffer[bufferIndex - 1];
                        
                        DEBUG_PRINTF("ACK CRC check: calculated=0x%02X, received=0x%02X", 
                            calculatedCRC, receivedCRC);
                        
                        if (calculatedCRC == receivedCRC)
                        {
                            DEBUG_PRINT("ACK validated successfully");
                            bufferIndex = 0;
                            return true;
                        }
                        else
                        {
                            DEBUG_PRINT("ACK CRC mismatch");
                        }
                    }
                    
                    // Reset for next packet
                    bufferIndex = 0;
                }
            }
        }
    }

    DEBUG_PRINT("ACK timeout - no response received");
    return false;
}