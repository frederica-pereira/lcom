#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#include <lcom/lcf.h>

// Miscellaneous
#define KBC_IRQ       1
#define KBC_MAX_TRIES 10
#define KBC_WAIT()    tickdelay(micros_to_ticks(20000))

// Addresses
#define KBC_STATUS_REGISTER   0x64
#define KBC_OUTPUT_REGISTER   0x60
#define KBC_COMMAND_REGISTER  0x64
#define KBC_ARGUMENT_REGISTER 0x60

// Commands
#define KBC_CMD_READ_CMD_BYTE  0x20
#define KBC_CMD_WRITE_CMD_BYTE 0x60

// Functions
#define IS_MAKE(scanCode)                (!(scanCode & BIT(7)))
#define INPUT_READY(status)              (!(status & BIT(1)))
#define OUTPUT_READY(status)             (status & BIT(0))
#define INVALID_PARITY(status)           (status & BIT(7))
#define INVALID_TIME_OUT(status)         (status & BIT(6))
#define ENABLE_KEYBOARD_INT(commandByte) (commandByte | BIT(0))

// Characters codes
#define BREAK_ESC_CODE         0x81
#define DOUBLE_CODE_FIRST_BYTE 0xe0

#endif
