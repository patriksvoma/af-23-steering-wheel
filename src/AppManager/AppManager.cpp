#include "AppManager.h"

#include <Arduino.h>
#include "./SerialLinkDriver/SerialLinkDriver.h"
#include "./LEDController/LEDController.h"

extern SerialLinkDriver serialLinkDriver;
extern LEDController ledController;

uint32_t lastDashboardDataUpdate;

void AppManager::setApp(App *app)
{
  currentApp = app;
  currentApp->init();
}

void AppManager::update()
{
  if (currentApp)
  {
    // Update the dashboard data if necessary
    if (millis() - lastDashboardDataUpdate > 1000)
    {
      serialLinkDriver.getDashboardData();
      lastDashboardDataUpdate = millis();

      // Update the LEDs
      ledController.setLedsByCount(15 * (serialLinkDriver.dashboardInfo.speedKmph) / 50);
    }

    currentApp->update();
  }
}
