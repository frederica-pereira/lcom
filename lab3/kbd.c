#include "kbd.h"

#define KBC_ST_REG 0x64
#define KBC_CMD_REG 0x64
#define KBC_OUT_BUF 0x60
#define KBC_CMD_READ 0x60

int kbd_hook_id = 1;
uint8_t scancode;


int (kbd_get_conf)(uint8_t *st) { //*implemented!
  return (util_sys_inb(KBC_ST_REG,st) != 0);
}


void (kbc_ih)() {
  uint8_t st;
  kbd_get_conf(&st);
  if ((st >> 7) & 1 || (st >> 6) & 1) return;
  if (st&BIT(0))
  {
    util_sys_inb(KBC_OUT_BUF,&scancode);
  }
}


int (kbd_subscribe_int) (uint8_t *bit_no) { //*implemented!
  if (bit_no == NULL) return 1;
  *bit_no = BIT(kbd_hook_id);

  return sys_irqsetpolicy(KEYBOARD_IRQ, IRQ_REENABLE|IRQ_EXCLUSIVE, &kbd_hook_id);

}

int (kbd_unsubscribe_int) () { //*implemented!
  return sys_irqrmpolicy(&kbd_hook_id);
}


int (kbd_reset) () {
  uint8_t command;
  uint8_t st;

  kbd_get_conf(&st);
  if (st & BIT(1)) return 1;

  sys_outb(KBC_CMD_REG, 0x20);
  util_sys_inb(KBC_CMD_READ, &command);

  command = command | BIT(0);

  kbd_get_conf(&st);
  if (st & BIT(1)) return 1;
  sys_outb(KBC_CMD_REG, 0x60);

  kbd_get_conf(&st);
  if (st & BIT(1)) return 1;
  sys_outb(KBC_CMD_READ, command);

  return 0;
}

int (kbc_command_write) (uint8_t port, uint8_t command);
