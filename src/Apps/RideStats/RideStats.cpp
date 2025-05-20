/*
    App showing ride statistics like total and trip distance, max speed and acceleration

    Authors:
    Jakub Aldorf
*/

#include "RideStats.h"

#include "./Display/Display.h"
#include "./InputHandler/InputHandler.h"
#include "./LEDController/LEDController.h"

#include "./AppManager/AppManager.h"
#include "./Apps/MenuApp/MenuApp.h"

#include <iostream>
#include <iomanip>

#include "./SerialLinkDriver/SerialLinkDriver.h"

#define RIDESTATS_UPDATE_DELAY 250

extern SerialLinkDriver serialLinkDriver;
extern Display display;
extern InputHandler inputHandler;
extern AppManager appManager;
extern LEDController ledController;

extern TimerApp timerApp;

extern MenuApp menuApp;

const float DISTANCE_UPDATE_INTERVAL_s = 1; // Number of seconds needed to pass before the distance driven variable is updated

uint32_t lastRideStatsDataUpdate;

void RideStatsApp::init()
{
    serialLinkDriver.sendPacket(0x09, nullptr, 0);
}

void RideStatsApp::update()
{
    float accel_times[10] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    if (millis() - lastRideStatsDataUpdate > RIDESTATS_UPDATE_DELAY)
    {
        // ??? Probably request ride stats
        serialLinkDriver.sendPacket(0x09, nullptr, 0);
        lastRideStatsDataUpdate = millis();
    }

    // TODO: max_speed_kmph is not sent in the rideStatsData
    drawStats(serialLinkDriver.rideStatsData.trip_distance_km, serialLinkDriver.rideStatsData.total_distance_km, serialLinkDriver.rideStatsData.max_rpm, 0, serialLinkDriver.rideStatsData.best_accel_times);
    Serial.print(serialLinkDriver.rideStatsData.trip_distance_km);
}

void RideStatsApp::drawScreen()
{
    display.sprite.fillRect(0, 0, 320, 240, TFT_BLACK);

    display.sprite.pushSprite(0, 0);
}

void RideStatsApp::drawStats(float distance_driven_trip_m, float distance_driven_total_m, int max_rpm, float max_speed_kmph, float accel_times[])
{
    display.sprite.fillRect(0, 0, 320, 240, TFT_BLACK);
    display.sprite.setTextFont(0);
    display.sprite.setTextColor(TFT_WHITE, TFT_BLACK);
    display.sprite.setTextDatum(TL_DATUM);

    display.sprite.setTextSize(1);
    display.sprite.setTextColor(TFT_CYAN);
    display.sprite.drawString("VEHICLE STATISTICS", 10, 5);
    display.sprite.setTextColor(TFT_WHITE);
    display.sprite.drawFastHLine(0, 20, 320, TFT_CYAN);

    String str;
    display.sprite.setTextColor(TFT_YELLOW);
    if (distance_driven_trip_m > 1000)
    {
        str = String(distance_driven_trip_m / 1000, 1) + " km";
    }
    else
    {
        str = String(distance_driven_trip_m) + " m";
    }
    display.sprite.drawString("Trip distance:", 10, 30);
    display.sprite.setTextColor(TFT_WHITE);
    display.sprite.drawString(str, 100, 30);

    display.sprite.setTextColor(TFT_YELLOW);
    if (distance_driven_total_m > 1000)
    {
        str = String(distance_driven_total_m / 1000, 1) + " km";
    }
    else
    {
        str = String(distance_driven_total_m) + " m";
    }
    display.sprite.drawString("Total distance:", 10, 50);
    display.sprite.setTextColor(TFT_WHITE);
    display.sprite.drawString(str, 100, 50);

    display.sprite.setTextColor(TFT_YELLOW);
    display.sprite.drawString("Max RPM:", 160, 30);
    display.sprite.setTextColor(TFT_WHITE);
    display.sprite.drawString(String(max_rpm), 225, 30);

    display.sprite.setTextColor(TFT_YELLOW);
    display.sprite.drawString("Max speed:", 160, 50);
    display.sprite.setTextColor(TFT_WHITE);
    display.sprite.drawString(String(max_speed_kmph) + " km/h", 225, 50);

    display.sprite.drawFastHLine(0, 70, 320, TFT_CYAN);

    display.sprite.setTextColor(TFT_CYAN);
    display.sprite.drawString("ACCELERATION TIMES", 10, 80);

    int leftX = 10;
    int rightX = 160;
    int startY = 100;
    int rowSpacing = 14;

    // First column (0-5 to 0-25)
    for (int i = 0; i < 5; i++)
    {
        int speed = (i + 1) * 10;
        display.sprite.setTextColor(TFT_YELLOW);
        display.sprite.drawString("0-" + String(speed) + " km/h:", leftX, startY + i * rowSpacing);
        display.sprite.setTextColor(TFT_WHITE);
        display.sprite.drawString(String(accel_times[i]) + " s", leftX + 90, startY + i * rowSpacing);
    }

    // No idea why this is commented out

    /*   // Second column (0-30 to 0-50)
       for (int i = 5; i < 10; i++)
       {
           int speed = (i + 1) * 5;
           display.sprite.setTextColor(TFT_YELLOW);
           display.sprite.drawString("0-" + String(speed) + " km/h:", rightX, startY + (i - 5) * rowSpacing);
           display.sprite.setTextColor(TFT_WHITE);
           display.sprite.drawString(String(accel_times[i]) + " s", rightX + 90, startY + (i - 5) * rowSpacing);
       }
   */
    // Push to display
    display.sprite.pushSprite(0, 0);
}