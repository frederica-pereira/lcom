#ifndef _KBC_H_
#define _KBC_H_

#include <minix/sysutil.h>
#include <lcom/lcf.h>

#define KBC_ST_REG 0x64
#define KBC_CMD_REG 0x64
#define KBC_OUT_BUF 0x60
#define KBC_CMD_READ 0x60

int (kbc_get_conf)(uint8_t *st);

int (kbc_reset) ();

int (kbc_command_write) (uint8_t port, uint8_t command);

#endif 
