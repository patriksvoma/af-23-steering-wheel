#include "BatteryInfo.h"

#include "./Display/Display.h"
#include "./InputHandler/InputHandler.h"
#include "./AppManager/AppManager.h"
#include "./Apps/MenuApp/MenuApp.h"
#include "./SerialLinkDriver/SerialLinkDriver.h"

extern Display display;
extern InputHandler inputHandler;
extern AppManager appManager;
extern SerialLinkDriver serialLinkDriver;

extern MenuApp menuApp;

void BatteryInfo::init()
{
    serialLinkDriver.getBatteryData();
}

void BatteryInfo::update()
{
    if ((display.isRegionTouched({0, 0, 320, 240}) && display.getTouchState() == PRESSED) || inputHandler.getButtonState(LEFT_WHITE_BUTTON) == BUTTON_PRESSED)
    {

        appManager.setApp(&menuApp);
    }

    drawScreen();
}

void BatteryInfo::drawScreen()
{

    display.sprite.fillRect(0, 0, 320, 240, TFT_BLACK);
    display.sprite.setTextFont(0);

    display.sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    display.sprite.setTextDatum(TL_DATUM);
    display.sprite.setTextSize(1);

    uint8_t batteryIndex = 0;

    // Top left
    display.sprite.drawRect(8, 8, 148, 110, 0x667c);
    for (uint8_t i = 0; i < 4; i++)
    {

        uint8_t cellIndex = batteryIndex * 3;
        display.drawBattery(13 + 39 * i, 14, batteryIndex + 1,
                            serialLinkDriver.batteryData[cellIndex + 1],     // Temperature
                            serialLinkDriver.batteryData[cellIndex] / 10.0f, // Voltage
                            serialLinkDriver.batteryData[cellIndex + 2]);    // Status
        batteryIndex++;
    }

    // Top center
    display.sprite.drawRect(164, 8, 70, 110, 0x667c);
    for (uint8_t i = 0; i < 2; i++)
    {
        uint8_t cellIndex = batteryIndex * 3;
        display.drawBattery(169 + 39 * i, 14, batteryIndex + 1,
                            serialLinkDriver.batteryData[cellIndex],             // Voltage
                            serialLinkDriver.batteryData[cellIndex + 1] / 10.0f, // Temperature
                            serialLinkDriver.batteryData[cellIndex + 2]);        // Status
        batteryIndex++;
    }

    // Top right
    display.sprite.drawRect(242, 8, 70, 110, 0x667c);
    for (uint8_t i = 0; i < 2; i++)
    {
        uint8_t cellIndex = batteryIndex * 3;
        display.drawBattery(247 + 39 * i, 14, batteryIndex + 1,
                            serialLinkDriver.batteryData[cellIndex],             // Voltage
                            serialLinkDriver.batteryData[cellIndex + 1] / 10.0f, // Temperature
                            serialLinkDriver.batteryData[cellIndex + 2]);        // Status
        batteryIndex++;
    }

    display.sprite.pushSprite(0, 0);
}
