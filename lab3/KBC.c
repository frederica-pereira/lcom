#include <lcom/lcf.h>

#include "KBC.h"
#include "i8042.h"

int(read_KBC_status)(uint8_t *status) {
    if (status == NULL) return 1;

    return util_sys_inb(KBC_STATUS_REGISTER, status);
}

int(read_KBC_output)(uint8_t *output) {
    if (output == NULL) return 1;

    uint8_t status;
    uint8_t tries = KBC_MAX_TRIES;

    while (tries) {
        tries--;

        if (read_KBC_status(&status) != 0) return 1;

        // Check if the output buffer is ready to be read
        if (OUTPUT_READY(status)) {
            if (util_sys_inb(KBC_OUTPUT_REGISTER, output) != 0) return 1; // Read output
            if (INVALID_PARITY(status)) return 1;                         // Check parity status
            if (INVALID_TIME_OUT(status)) return 1;                       // Check time out
            return 0;
        }

        KBC_WAIT();
    }

    // Failed to read output
    return 1;
}

int(write_KBC)(uint8_t port, uint8_t data) {
    uint8_t status;
    uint8_t tries = KBC_MAX_TRIES;

    // Wait until input buffer is empty
    while (tries) {
        if (read_KBC_status(&status) != 0) return 1;
        if (INPUT_READY(status)) {
            // Write data
            if (sys_outb(port, data) != 0) return 1;
            return 0;
        }
        KBC_WAIT();
        tries--;
    }

    return 1;
}

int(read_KBC_command_byte)(uint8_t *commandByte) {
    if (commandByte == NULL) return 1;

    // Write read command
    if (write_KBC(KBC_COMMAND_REGISTER, KBC_CMD_READ_CMD_BYTE) != 0) return 1;

    // Read responde
    if (read_KBC_output(commandByte) != 0) return 1;

    return 0;
}

int(write_KBC_command_byte)(uint8_t commandByte) {
    // Write write command
    if (write_KBC(KBC_COMMAND_REGISTER, KBC_CMD_WRITE_CMD_BYTE) != 0) return 1;

    // Write command byte
    if (write_KBC(KBC_ARGUMENT_REGISTER, commandByte) != 0) return 1;

    return 0;
}
