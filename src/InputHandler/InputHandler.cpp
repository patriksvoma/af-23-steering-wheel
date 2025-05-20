/*
    Module for handling user input (buttons and rotary encoder)

    Authors:
    Jakub Aldorf
    Patrik Švoma
*/

#include "InputHandler.h"

#define ENCODER_A 28
#define ENCODER_B 27

#define PISO_DATA 4
#define PISO_CLOCK 26
#define PISO_LATCH 14

#define HOLD_THRESHOLD 30

#include "./SerialLinkDriver/SerialLinkDriver.h"
#include "./Apps/Timer/TimerApp.h"
#include "./Apps/MenuApp/MenuApp.h"

#include "./AppManager/AppManager.h"

extern InputHandler inputHandler;
extern SerialLinkDriver serialLinkDriver;
extern TimerApp timerApp;
extern AppManager appManager;

extern MenuApp menuApp;

void encoderISR1() { inputHandler.handleEncoderRotation(); }

void InputHandler::init()
{
    pinMode(PISO_DATA, INPUT);
    pinMode(PISO_CLOCK, OUTPUT);
    pinMode(PISO_LATCH, OUTPUT);

    buttons.assign(16, ButtonState());

    // Init the encoder
    encoder.rotary = new Rotary(28, 27);
    encoder.position = 0;
    attachInterrupt(digitalPinToInterrupt(ENCODER_A), encoderISR1, CHANGE);
    attachInterrupt(digitalPinToInterrupt(ENCODER_B), encoderISR1, CHANGE);
}

void InputHandler::registerCallback(InputEventCallback callback)
{
    callbacks.push_back(callback);
}

bool InputHandler::isButtonPressed(uint8_t buttonId)
{
    readButtons();
    // Serial.println(buttons.size());

    if (buttonId < buttons.size())
    { // Check if buttonId is valid
        return buttons[buttonId].state == BUTTON_PRESSED || buttons[buttonId].state == BUTTON_HOLDING;
    }
    return false;
}

void InputHandler::update()
{
    // Speed modes
    if (inputHandler.getButtonState(BUTTON_SPEED_HIGH) == BUTTON_PRESSED)
    {
        serialLinkDriver.changeSpeedMode(2);
    }
    else if (inputHandler.getButtonState(BUTTON_SPEED_MEDIUM) == BUTTON_PRESSED)
    {
        serialLinkDriver.changeSpeedMode(1);
    }
    else if (inputHandler.getButtonState(BUTTON_SPEED_LOW) == BUTTON_PRESSED)
    {
        serialLinkDriver.changeSpeedMode(0);
    }

    // Ride modes
    if (inputHandler.getButtonState(BUTTON_FORWARD) == BUTTON_PRESSED)
    {
        serialLinkDriver.changeRideMode(1);
    }
    else if (inputHandler.getButtonState(BUTTON_NEUTRAL) == BUTTON_PRESSED)
    {
        serialLinkDriver.changeRideMode(0);
    }
    else if (inputHandler.getButtonState(BUTTON_REVERSE) == BUTTON_PRESSED)
    {
        serialLinkDriver.changeRideMode(2);
    }

    // Turn signals and hazards
    if (inputHandler.getButtonState(BUTTON_TURN_LEFT) == BUTTON_PRESSED)
    {
        serialLinkDriver.setLedMode(10);
    }
    else if (inputHandler.getButtonState(BUTTON_TURN_RIGHT) == BUTTON_PRESSED)
    {
        serialLinkDriver.setLedMode(20);
    }
    else if (inputHandler.getButtonState(BUTTON_HAZARDS) == BUTTON_PRESSED)
    {
        serialLinkDriver.setLedMode(30);
    }

    // Timer controls
    if (inputHandler.getButtonState(BUTTON_LAP) == BUTTON_PRESSED)
    {
        timerApp.lap();
    }
    else if (inputHandler.getButtonState(BUTTON_TIMER) == BUTTON_PRESSED)
    {
        timerApp.startStop();
    }

    // Menu
    if (inputHandler.getButtonState(BUTTON_MENU) == BUTTON_PRESSED && appManager.menuActive == false)
    {
        appManager.setApp(&menuApp);
        appManager.menuActive = true;
    }

    // Main screen
    if (inputHandler.getButtonState(BUTTON_BACK) == BUTTON_PRESSED)
    {
        appManager.setApp(&mainApp);
        appManager.menuActive = false;
    }

    // Motor brake controls
    if (inputHandler.getButtonState(BUTTON_BRAKE_DECREASE) == BUTTON_PRESSED)
    {
        serialLinkDriver.changeBrake(false);
    }
    else if (inputHandler.getButtonState(BUTTON_BRAKE_INCREASE) == BUTTON_PRESSED)
    {
        serialLinkDriver.changeBrake(true);
    }
}

ButtonStateType InputHandler::getButtonState(uint8_t buttonId)
{
    readButtons();
    // Serial.println(buttons.size());

    if (buttonId < buttons.size())
    { // Check if buttonId is valid
        return buttons[buttonId].state;
    }

    return BUTTON_UNPRESSED;
}
int InputHandler::getEncoderPosition()
{
    return encoder.position;
}

void InputHandler::readButtons()
{
    int bitCount = 16;

    digitalWrite(PISO_LATCH, LOW);
    digitalWrite(PISO_LATCH, HIGH);

    uint32_t currentTime = millis();

    for (int i = 0; i < bitCount; i++)
    {
        int bit = digitalRead(PISO_DATA);

        if (bit == 1)
        { // Button is pressed
            if (!buttons[i].isPressed)
            { // Transition from UNPRESSED to PRESSED
                buttons[i].state = BUTTON_PRESSED;
                buttons[i].pressTime = currentTime;
                Serial.println(i);
            }
            else if (currentTime - buttons[i].pressTime > HOLD_THRESHOLD)
            { // Holding
                buttons[i].state = BUTTON_HOLDING;
            }
        }
        else
        { // Button is not pressed
            buttons[i].state = BUTTON_UNPRESSED;
            buttons[i].pressTime = 0;
        }

        buttons[i].isPressed = (bit == 1);

        digitalWrite(PISO_CLOCK, HIGH); // Shift out the next bit
        digitalWrite(PISO_CLOCK, LOW);
    }
}

void InputHandler::handleEncoderRotation()
{
    unsigned char result = encoder.rotary->process();

    if (result == DIR_CW)
    {
        encoder.position++;
        for (auto &callback : callbacks)
        {
            callback({ROTATE_CW, 0});
        }
    }
    else if (result == DIR_CCW)
    {
        encoder.position--;
        for (auto &callback : callbacks)
        {
            callback({ROTATE_CCW, 0});
        }
    }
}