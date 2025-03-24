#include "kbc.h"


int (kbc_get_conf)(uint8_t *st) { //*implemented!
  return (util_sys_inb(KBC_ST_REG,st) != 0);
}

int (kbc_reset) () { //*implemented!
  uint8_t command;

  kbc_command_write(KBC_CMD_REG, 0x20);
  util_sys_inb(KBC_CMD_READ, &command);

  command = command | BIT(0);

  kbc_command_write(KBC_CMD_REG, 0x60);
  kbc_command_write(KBC_CMD_READ, command);

  return 0;
}


int (kbc_command_write) (uint8_t port, uint8_t command) { //*implemented!
  uint8_t st;

  if (kbc_get_conf(&st) != 0)
  {
    printf("Error: Status not available!\n");
    return 1;
  }
  
  if (st & BIT(1)) {
    printf("Error: Buffer not full!\n");
    return 1;
  }

  if (sys_outb(port,command) != 0)
  {
    printf("Error: Could not write commandByte!\n");
    return 1;
  }

  return 0;
}
