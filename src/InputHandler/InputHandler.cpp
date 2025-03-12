#include "InputHandler.h"

#define ENCODER_A 28
#define ENCODER_B 27

#define PISO_DATA 4
#define PISO_CLOCK 26
#define PISO_LATCH 14

#define HOLD_THRESHOLD 30

extern InputHandler inputHandler;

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
    //Serial.println(buttons.size());

    if (buttonId < buttons.size())
    { // Check if buttonId is valid
        return buttons[buttonId].state == BUTTON_PRESSED || buttons[buttonId].state == BUTTON_HOLDING;
    }
    return false;
}

ButtonStateType InputHandler::getButtonState(uint8_t buttonId)
{

    readButtons();
    //Serial.println(buttons.size());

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

    int bitCount = 15;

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
