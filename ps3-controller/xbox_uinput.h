#ifndef XBOX_UINPUT_H
#define XBOX_UINPUT_H

#include "xbox.h"

int uinput_init();
void uinput_update(XboxController *xbox);
void uinput_destroy();


#endif
