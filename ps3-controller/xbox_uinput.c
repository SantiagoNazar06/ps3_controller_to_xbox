#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>
#include <linux/uinput.h>
#include "xbox.h"
#include <linux/input.h>
#include <sys/time.h>

static int uinput_fd = -1;

int axis_to_uinput(float value) {
    return (int)(value * 32767);
}

int uinput_init() {
    uinput_fd = open("/dev/uinput", O_WRONLY | O_NONBLOCK);
    if (uinput_fd < 0) {
        perror("No se pudo abrir /dev/uinput");
        return -1;
    }

    ioctl(uinput_fd, UI_SET_EVBIT, EV_KEY);
    ioctl(uinput_fd, UI_SET_EVBIT, EV_ABS);

    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_SOUTH);
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_EAST);
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_NORTH);
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_WEST);

    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_X);
    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_Y);
    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_Z);  // LT
    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_RZ); // RT

    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_TL);     // LB
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_TR);     // RB
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_SELECT); // Back
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_START);  // Start
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_THUMBL); // L3
    ioctl(uinput_fd, UI_SET_KEYBIT, BTN_THUMBR); // R3

    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_HAT0X);
    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_HAT0Y);

    struct uinput_user_dev uidev = {0};

    snprintf(uidev.name, UINPUT_MAX_NAME_SIZE, "Virtual Xbox Controller");
    uidev.id.bustype = BUS_USB;
    uidev.id.vendor = 0x045e;
    uidev.id.product = 0x028e;
    uidev.id.version = 1;

    // Stick izquierdo
    uidev.absmin[ABS_X] = -32768;
    uidev.absmax[ABS_X] = 32767;

    uidev.absmin[ABS_Y] = -32768;
    uidev.absmax[ABS_Y] = 32767;

    // Trigger izquierdo (LT)
    uidev.absmin[ABS_Z] = 0;
    uidev.absmax[ABS_Z] = 32767;

    // Trigger derecho (RT)
    uidev.absmin[ABS_RZ] = 0;
    uidev.absmax[ABS_RZ] = 32767;

    //Flechitas
    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_HAT0X);
    ioctl(uinput_fd, UI_SET_ABSBIT, ABS_HAT0Y);

    uidev.absmin[ABS_HAT0X] = -1;
    uidev.absmax[ABS_HAT0X] = 1;

    uidev.absmin[ABS_HAT0Y] = -1;
    uidev.absmax[ABS_HAT0Y] = 1;

    write(uinput_fd, &uidev, sizeof(uidev));
    ioctl(uinput_fd, UI_DEV_CREATE);

    struct input_event ev;
    memset(&ev, 0, sizeof(ev));
    gettimeofday(&ev.time, NULL);

    // Inicializar triggers en 0
    ev.type = EV_ABS;

    ev.code = ABS_Z;
    ev.value = 0;
    write(uinput_fd, &ev, sizeof(ev));

    ev.code = ABS_RZ;
    ev.value = 0;
    write(uinput_fd, &ev, sizeof(ev));

    // Sync
    ev.type = EV_SYN;
    ev.code = SYN_REPORT;
    ev.value = 0;
    write(uinput_fd, &ev, sizeof(ev));

    sleep(1);
    return 0;
}

void send_button(int code, int value) {
    struct input_event ev = {0};
    gettimeofday(&ev.time, NULL);
    ev.type = EV_KEY;
    ev.code = code;
    ev.value = value;
    write(uinput_fd, &ev, sizeof(ev));
}


void uinput_update(XboxController *xbox) {

    // --- BOTONES ---
    send_button(BTN_SOUTH,  xbox->buttons[XBOX_A]);
    send_button(BTN_EAST,   xbox->buttons[XBOX_B]);
    send_button(BTN_WEST,   xbox->buttons[XBOX_X]);
    send_button(BTN_NORTH,  xbox->buttons[XBOX_Y]);

    send_button(BTN_TL,     xbox->buttons[XBOX_LB]);
    send_button(BTN_TR,     xbox->buttons[XBOX_RB]);
    send_button(BTN_SELECT, xbox->buttons[XBOX_BACK]);
    send_button(BTN_START,  xbox->buttons[XBOX_START]);
    send_button(BTN_THUMBL, xbox->buttons[XBOX_L3]);
    send_button(BTN_THUMBR, xbox->buttons[XBOX_R3]);

    // --- EJES ---
    struct input_event ev = {0};
    gettimeofday(&ev.time, NULL);

    ev.type = EV_ABS;
    ev.code = ABS_X;
    ev.value = axis_to_uinput(xbox->axes[XBOX_AXIS_LX]);
    write(uinput_fd, &ev, sizeof(ev));

    ev.code = ABS_Y;
    ev.value = axis_to_uinput(xbox->axes[XBOX_AXIS_LY]);
    write(uinput_fd, &ev, sizeof(ev));

    ev.code = ABS_Z;
    ev.value = axis_to_uinput(xbox->axes[XBOX_AXIS_LT]);
    write(uinput_fd, &ev, sizeof(ev));

    ev.code = ABS_RZ;
    ev.value = axis_to_uinput(xbox->axes[XBOX_AXIS_RT]);
    write(uinput_fd, &ev, sizeof(ev));

    // ---- D-PAD HORIZONTAL ----
    ev.type = EV_ABS;
    ev.code = ABS_HAT0X;
    ev.value = xbox->axes[XBOX_AXIS_DPAD_X];
    write(uinput_fd, &ev, sizeof(ev));

    // ---- D-PAD VERTICAL ----
    ev.code = ABS_HAT0Y;
    ev.value = xbox->axes[XBOX_AXIS_DPAD_Y];
    write(uinput_fd, &ev, sizeof(ev));

    // --- SYNC ---
    ev.type = EV_SYN;
    ev.code = SYN_REPORT;
    ev.value = 0;
    write(uinput_fd, &ev, sizeof(ev));
}


void uinput_destroy() {
    if (uinput_fd >= 0) {
        ioctl(uinput_fd, UI_DEV_DESTROY);
        close(uinput_fd);
        uinput_fd = -1;
    }
}
