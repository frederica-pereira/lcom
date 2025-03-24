#ifndef _KEYBOARD_H_
#define _KEYBOARD_H_

#include <minix/sysutil.h>
#include <lcom/lcf.h>
#include "KBC.h"

int (kbd_subscribe_int) (uint8_t *bit_no);
  
int (kbd_unsubscribe_int) ();

void (kbc_ih)();

#endif
