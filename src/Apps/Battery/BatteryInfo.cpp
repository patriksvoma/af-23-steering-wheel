#include "BatteryInfo.h"

#include "./Display/Display.h"
#include "./InputHandler/InputHandler.h"
#include "./AppManager/AppManager.h"
#include "./Apps/MenuApp/MenuApp.h"

extern Display display;
extern InputHandler inputHandler;
extern AppManager appManager;

extern MenuApp menuApp;

void BatteryInfo::init()
{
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

    u16_t batteryIndex = 0;

    // Top left
    display.sprite.drawRect(8, 8, 148, 110, 0x667c);
    for (uint8_t i = 0; i < 4; i++)
    {
        display.drawBattery(13 + 39 * i, 14, batteryIndex + 1, 80, 3.2f, 30);
        batteryIndex++;
    }

    // Top center
    display.sprite.drawRect(164, 8, 70, 110, 0x667c);
    for (uint8_t i = 0; i < 2; i++)
    {
        display.drawBattery(169 + 39 * i, 14, batteryIndex + 1, 70, 3.2f, 30);
        batteryIndex++;
    }

    // Top right
    display.sprite.drawRect(242, 8, 70, 110, 0x667c);
    for (uint8_t i = 0; i < 2; i++)
    {
        display.drawBattery(247 + 39 * i, 14, batteryIndex + 1, 50, 3.2f, 42);
        batteryIndex++;
    }

    display.sprite.pushSprite(0, 0);
}
