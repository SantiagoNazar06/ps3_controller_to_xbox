//Archivo que se encarga de crear y enviar eventos

#include <linux/uinput.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <stdio.h>

#include "xbox.h"

static int uinput_fd;

int uinput_init() {
    struct uinput_setup usetup;

    uinput_fd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
    if (uinput_fd < 0) {
        perror("No se pudo abrir uinput");
        return -1;
    }

    // Eventos soportados
    ioctl(uinput_fd, UI_SET_EVBIT, EV_KEY);
    ioctl(uinput_fd, UI_SET_EVBIT, EV_ABS);

    // Botones Xbox
    int buttons[] = {
        BTN_A, BTN_B, BTN_X, BTN_Y,
        BTN_TL, BTN_TR,
        BTN_SELECT, BTN_START,
        BTN_MODE,
        BTN_THUMBL, BTN_THUMBR
    };

    for (int i = 0; i < 11; i++)
        ioctl(uinput_fd, UI_SET_KEYBIT, buttons[i]);

    // Ejes
    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_X);
    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_Y);
    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_RX);
    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_RY);
    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_Z);
    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_RZ);

    memset(&usetup, 0, sizeof(usetup));
    usetup.id.bustype = BUS_USB;
    usetup.id.vendor  = 0x045e; // Microsoft
    usetup.id.product = 0x028e; // Xbox 360 Controller
    strcpy(usetup.name, "Virtual Xbox Controller");

    ioctl(uinput_fd, UI_DEV_SETUP, &usetup);
    ioctl(uinput_fd, UI_DEV_CREATE);

    sleep(1); // darle tiempo al kernel
    return 0;
}

void emit(int type, int code, int value) {
    struct input_event ev;
    ev.type = type;
    ev.code = code;
    ev.value = value;
    write(uinput_fd, &ev, sizeof(ev));
}

void uinput_update(XboxController *xbox) {
    // Botones
    emit(EV_KEY, BTN_A, xbox->buttons[XBOX_A]);
    emit(EV_KEY, BTN_B, xbox->buttons[XBOX_B]);
    emit(EV_KEY, BTN_X, xbox->buttons[XBOX_X]);
    emit(EV_KEY, BTN_Y, xbox->buttons[XBOX_Y]);

    emit(EV_KEY, BTN_TL, xbox->buttons[XBOX_LB]);
    emit(EV_KEY, BTN_TR, xbox->buttons[XBOX_RB]);

    emit(EV_KEY, BTN_SELECT, xbox->buttons[XBOX_BACK]);
    emit(EV_KEY, BTN_START, xbox->buttons[XBOX_START]);
    emit(EV_KEY, BTN_MODE, xbox->buttons[XBOX_GUIDE]);

    emit(EV_KEY, BTN_THUMBL, xbox->buttons[XBOX_L3]);
    emit(EV_KEY, BTN_THUMBR, xbox->buttons[XBOX_R3]);

    // Ejes (convertimos float → int)
    emit(EV_ABS, ABS_X,  xbox->axes[XBOX_AXIS_LX] * 32767);
    emit(EV_ABS, ABS_Y,  xbox->axes[XBOX_AXIS_LY] * 32767);
    emit(EV_ABS, ABS_RX, xbox->axes[XBOX_AXIS_RX] * 32767);
    emit(EV_ABS, ABS_RY, xbox->axes[XBOX_AXIS_RY] * 32767);

    emit(EV_ABS, ABS_Z,  xbox->axes[XBOX_AXIS_LT] * 255);
    emit(EV_ABS, ABS_RZ, xbox->axes[XBOX_AXIS_RT] * 255);

    emit(EV_SYN, SYN_REPORT, 0);
}

