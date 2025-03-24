#include "keyboard.h"


int kbd_hook_id = 1;
uint8_t scancode = 0;


int (kbd_subscribe_int) (uint8_t *bit_no) { //*implemented!
  if (bit_no == NULL) return 1;
  *bit_no = BIT(kbd_hook_id);

  return sys_irqsetpolicy(KEYBOARD_IRQ, IRQ_REENABLE|IRQ_EXCLUSIVE, &kbd_hook_id);
}


int (kbd_unsubscribe_int) () { //*implemented!
  return sys_irqrmpolicy(&kbd_hook_id);
}


void (kbc_ih) () { //*implemented!
  uint8_t st;
  if (kbc_get_conf(&st) != 0) {
    printf("Error: Could not read scancode!\n");
    return;
  }

  if ((st >> 7) & 1 || (st >> 6) & 1) {
    printf("Error: Parity error! or Timeout error!\n");
    return;
  } 
  
  if (st&BIT(0))
  {
    if (util_sys_inb(KBC_OUT_BUF,&scancode) != 0) 
    {
      printf("Error: Could not read output!\n");
      return;
    }
  }
}
