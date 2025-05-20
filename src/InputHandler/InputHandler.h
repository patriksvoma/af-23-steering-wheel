/*
    Module for handling user input (buttons and rotary encoder)

    Authors:
    Jakub Aldorf
    Patrik Švoma
*/

#ifndef INPUTHANDLER_H
#define INPUTHANDLER_H

#define BUTTON_HAZARDS 0
#define BUTTON_TIMER 1
#define BUTTON_LAP 2

#define BUTTON_REVERSE 3
#define BUTTON_NEUTRAL 4
#define BUTTON_FORWARD 5

#define BUTTON_TURN_LEFT 6
#define BUTTON_BRAKE_DECREASE 7

#define BUTTON_BRAKE_INCREASE 8
#define BUTTON_TURN_RIGHT 9

#define BUTTON_SPEED_HIGH 10
#define BUTTON_SPEED_MEDIUM 11
#define BUTTON_SPEED_LOW 12

#define BUTTON_MENU 13
#define BUTTON_BACK 14

#define BUTTON_ENCODER 15

#include <Arduino.h>

#include <Rotary.h>
#include <vector>
#include <functional>

// Various input types
enum InputEventType
{
    BUTTON_PRESS,
    BUTTON_RELEASE,
    ROTATE_CW,
    ROTATE_CCW
};

enum ButtonStateType
{
    BUTTON_UNPRESSED,
    BUTTON_PRESSED,
    BUTTON_HOLDING
};

// Input event structure
struct InputEvent
{
    InputEventType type;
    uint8_t inputId; // ID of input source | In later versions will be replaced with named enum
};

// Defition for event callback
typedef std::function<void(InputEvent)> InputEventCallback;

class InputHandler
{
public:
    void init();

    void registerCallback(InputEventCallback callback);
    bool isButtonPressed(uint8_t buttonId);
    ButtonStateType getButtonState(uint8_t buttonId);
    int getEncoderPosition();

    // Used by the interupt
    void handleEncoderRotation();
    void update();

private:
    struct ButtonState
    {
        ButtonStateType state = BUTTON_UNPRESSED;
        uint32_t pressTime = 0;
        bool isPressed = false;
    };

    // Internal state for each encoder
    struct EncoderState
    {
        int position;
        Rotary *rotary;
        EncoderState() : position(0), rotary(nullptr) {}
    };

    // Internal helper for handling button state changes
    void handleButtonChange(uint8_t buttonId, bool pressed);

    void readButtons();

    // List of states
    std::vector<ButtonState> buttons;
    EncoderState encoder;
    std::vector<InputEventCallback> callbacks;
};

#endif