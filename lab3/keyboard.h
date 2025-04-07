#ifndef _LCOM_KEYBOARD_H_
#define _LCOM_KEYBOARD_H_

#include "KBC.h"

int(keyboard_subscribe_int)(uint8_t *bit_no);

int(keyboard_unsubscribe_int)();

void(keyboard_ih)();

void(keyboard_force_read)();

int(enable_keyboard_interrupts)();

#endif
