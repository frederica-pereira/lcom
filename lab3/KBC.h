#ifndef _LCOM_KBC_H_
#define _LCOM_KBC_H_

int(read_KBC_status)(uint8_t *status);

int(read_KBC_output)(uint8_t *output);

int(read_KBC_command_byte)(uint8_t *commandByte);

int(write_KBC_command_byte)(uint8_t commandByte);

#endif
