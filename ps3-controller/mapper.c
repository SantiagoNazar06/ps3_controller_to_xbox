#include "gamepad.h"
#include "xbox.h"

void map_ps3_to_xbox(Gamepad *ps3, XboxController *xbox) {
    // Botones
    xbox->buttons[XBOX_A]     = ps3->buttons[0]; // X
    xbox->buttons[XBOX_B]     = ps3->buttons[1]; // Circle
    xbox->buttons[XBOX_Y]     = ps3->buttons[2]; // Triangle
    xbox->buttons[XBOX_X]     = ps3->buttons[3]; // Square

    xbox->buttons[XBOX_LB]    = ps3->buttons[4]; // L1
    xbox->buttons[XBOX_RB]    = ps3->buttons[5]; // R1

    xbox->buttons[XBOX_BACK]  = ps3->buttons[8]; // Select
    xbox->buttons[XBOX_START] = ps3->buttons[9]; // Start
    xbox->buttons[XBOX_GUIDE] = ps3->buttons[10]; // PS

    xbox->buttons[XBOX_L3]    = ps3->buttons[11];
    xbox->buttons[XBOX_R3]    = ps3->buttons[12];

    // Ejes
    xbox->axes[XBOX_AXIS_LX] = clamp(ps3->axes[0], -1.0f, 1.0f);
    xbox->axes[XBOX_AXIS_LY] = clamp(ps3->axes[1], -1.0f, 1.0f);
    xbox->axes[XBOX_AXIS_RX] = ps3->axes[3];
    xbox->axes[XBOX_AXIS_RY] = ps3->axes[4];

    // Triggers
    xbox->axes[XBOX_AXIS_LT] = ps3->buttons[6] ? 1.0f : 0.0f;

    xbox->axes[XBOX_AXIS_RT] = ps3->buttons[7] ? 1.0f : 0.0f;

    int hat_x = 0;
    int hat_y = 0;

    if (ps3->buttons[PS3_UP])
        hat_y = -1;
    if (ps3->buttons[PS3_DOWN])
        hat_y = 1;
    if (ps3->buttons[PS3_LEFT])
        hat_x = -1;
    if (ps3->buttons[PS3_RIGHT])
        hat_x = 1;

    xbox->axes[XBOX_AXIS_DPAD_X] = hat_x;
    xbox->axes[XBOX_AXIS_DPAD_Y] = hat_y;
}

float clamp(float value, float min, float max) {
    if (value < min) return min;
    if (value > max) return max;
    return value;
}
