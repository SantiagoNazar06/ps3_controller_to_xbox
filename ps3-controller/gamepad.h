//Archivo que describe el controlador, no como se lee

//Evita incluir el archivo dos veces
#ifndef GAMEPAD_H
#define GAMEPAD_H

#define MAX_BUTTONS 32
#define MAX_AXES 8

typedef enum {
    PS3_X = 0,
    PS3_CIRCLE = 1,
    PS3_TRIANGLE = 2,
    PS3_SQUARE = 3,

    PS3_L1 = 4,
    PS3_R1 = 5,
    PS3_L2 = 6,
    PS3_R2 = 7,

    PS3_SELECT = 8,
    PS3_START = 9,
    PS3_PS = 10,

    PS3_L3 = 11,
    PS3_R3 = 12,

    PS3_UP = 13,
    PS3_DOWN = 14,
    PS3_LEFT = 15,
    PS3_RIGHT = 16,

    PS3_BUTTON_COUNT
} PS3Button;

typedef enum {
    PS3_AXIS_LX = 0,
    PS3_AXIS_LY = 1,
    PS3_AXIS_L2 = 2,
    PS3_AXIS_RX = 3,
    PS3_AXIS_RY = 4,

    PS3_AXIS_COUNT
} PS3Axis;

//Crea un tipo propio
typedef struct {
    int buttons[MAX_BUTTONS];
    float axes[MAX_AXES]; //Valores normalizados    
} Gamepad;

#endif

#define DEADZONE 0.15f

float apply_deadzone(float value);
float clamp(float value, float min, float max);

