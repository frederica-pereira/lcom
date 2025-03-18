#ifndef _KBD_H_
#define _KBD_H_

#include <lcom/lcf.h>

int (kbd_get_conf)(uint8_t *st);

void (kbc_ih)();

int (kbd_subscribe_int) (uint8_t *bit_no);
  
int (kbd_unsubscribe_int) ();

int (kbd_reset) ();

int (kbc_command_write) (uint8_t port, uint8_t command);

#endif 
