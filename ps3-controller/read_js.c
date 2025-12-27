// Importaciones
#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <linux/joystick.h>

#include "gamepad.h"
#include "xbox.h"
#include "mapper.h"
#include "xbox_uinput.h"


int uinput_init();
void uinput_update(XboxController *xbox);


// Transforma -32767 → -1.0, 0 → 0.0, 32767 → 1.0
float normalize_axis(int value) {
    return value / 32767.0f;
}

float apply_deadzone(float value) {
    if (value > -DEADZONE && value < DEADZONE)
        return 0.0f;
    return value;
}

int main() {

    if (uinput_init() < 0)
    {
        return 1;
    }

    int fd;
    struct js_event e;

    Gamepad pad = {0};          // Estado lógico PS3
    XboxController xbox = {0};  // Estado lógico Xbox

    int uinput_init();


    fd = open("/dev/input/js0", O_RDONLY);
    if (fd < 0) {
        perror("No se pudo abrir el joystick");
        return 1;
    }

    printf("Leyendo eventos del joystick...\n");

    uinput_init();

    int xbox_fd = uinput_init();
;
    if (xbox_fd < 0)
    {
        return 1;
    }

    while (1) {
        if (read(fd, &e, sizeof(e)) == sizeof(e)) {

            // Ignora eventos de inicialización
            e.type &= ~JS_EVENT_INIT;

            if ((e.type & JS_EVENT_BUTTON) && e.number < MAX_BUTTONS) {
                pad.buttons[e.number] = e.value;
            }

            if ((e.type & JS_EVENT_AXIS) && e.number < MAX_AXES) {
                float norm = normalize_axis(e.value);
                pad.axes[e.number] = apply_deadzone(norm);
            }

            // Mapeo PS3 → Xbox
            map_ps3_to_xbox(&pad, &xbox);
            
            
            //uinput_update(&xbox);
            uinput_update(&xbox);


            // Debug
            printf("Xbox A: %d | LX: %.2f | LY: %.2f\n",
                   xbox.buttons[XBOX_A],
                   xbox.axes[XBOX_AXIS_LX],
                   xbox.axes[XBOX_AXIS_LY]);
        }
    }

    uinput_destroy();
    close(fd);
    return 0;
}
