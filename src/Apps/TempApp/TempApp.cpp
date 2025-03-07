#include "TempApp.h"

#include "./Display/Display.h"
#include "./InputHandler/InputHandler.h"
#include "./LEDController/LEDController.h"

#include "./AppManager/AppManager.h"
#include "./Apps/MenuApp/MenuApp.h"

#include <iostream>
#include <iomanip>
#include "images/formula.h"

#include "./SerialLinkDriver/SerialLinkDriver.h"


extern SerialLinkDriver serialLinkDriver;
extern Display display;
extern InputHandler inputHandler;
extern AppManager appManager;
extern LEDController ledController;

extern TimerApp timerApp;


extern MenuApp menuApp;

void TempApp::init()
{

}

void TempApp::update()
{
    if ((display.isRegionTouched({0, 0, 320, 240}) && display.getTouchState() == PRESSED) || inputHandler.getButtonState(LEFT_WHITE_BUTTON) == BUTTON_PRESSED)
    {

        appManager.setApp(&menuApp);
    }

    
    drawScreen();
    
}

void TempApp::drawScreen()
{

    display.sprite.fillRect(0, 0, 320, 240, TFT_BLACK);
    display.sprite.setTextFont(0);
    display.sprite.pushImage((320 - FORMULA_WIDTH) / 2, (240 - FORMULA_HEIGHT) / 2, FORMULA_WIDTH, FORMULA_HEIGHT, Formula);


  

    display.sprite.pushSprite(0, 0);
}

