#ifndef XBOX_H
#define XBOX_H

typedef enum {
    XBOX_A = 0,
    XBOX_B,
    XBOX_X,
    XBOX_Y,
    XBOX_LB,
    XBOX_RB,
    XBOX_BACK,
    XBOX_START,
    XBOX_GUIDE,
    XBOX_L3,
    XBOX_R3,
    XBOX_BUTTON_COUNT
} XboxButton;

typedef enum {
    XBOX_AXIS_LX,
    XBOX_AXIS_LY,
    XBOX_AXIS_RX,
    XBOX_AXIS_RY,
    XBOX_AXIS_LT,
    XBOX_AXIS_RT,
    // D-Pad (HAT)
    XBOX_AXIS_DPAD_X,
    XBOX_AXIS_DPAD_Y,
    XBOX_AXIS_COUNT
} XboxAxis;

typedef struct {
    int buttons[XBOX_BUTTON_COUNT];
    float axes[XBOX_AXIS_COUNT];
} XboxController;

#endif
