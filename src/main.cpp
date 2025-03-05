#include "LEDController/LEDController.h"
#include "InputHandler/InputHandler.h"
#include "Display/Display.h"
#include "AppManager/AppManager.h"
#include "SerialLinkDriver/SerialLinkDriver.h"
#include <TFT_eSPI.h>

#include "RTOS/RTOS.h"
#include "Apps/app.h"
#include "Apps/MenuApp/MenuApp.h"
#include "Apps/MainScreen/MainScreen.h"
#include "Apps/Battery/BatteryInfo.h"
#include "Apps/Timer/TimerApp.h"
#include "Apps/BlockGame/BlockGame.h"



// Cooperative task scheduler
// Round-Robin Scheduler
// Task priorization
//

// Drivers

LEDController ledController;
InputHandler inputHandler;
Display display;
SerialLinkDriver serialLinkDriver;

AppManager appManager;

MenuApp menuApp;
MainApp mainApp;
BatteryInfo batteryInfo;
TimerApp timerApp;
BlockGameApp blockGameApp;

void setup()
{
  // Initialize all modules

  ledController.init();
  inputHandler.init();
  serialLinkDriver.init();
  display.init();
  
  // display.Displaycalibrate();
  appManager.setApp(&menuApp);

  serialLinkDriver.getBatteryData();


}

unsigned long lastUpdateTime = 0;
void loop()
{ // TODO! moves drives to different core like input and data trasfer and the apps would run on other core
  unsigned long currentTime = millis();
  if (currentTime - lastUpdateTime >= 50)
  {
   
    display.update();
    appManager.update();
    serialLinkDriver.update();
    lastUpdateTime = currentTime;
   // Serial.println(inputHandler.getEncoderPosition());
    
    inputHandler.isButtonPressed(BOTTOM_RED_BUTTON);

  }
}
