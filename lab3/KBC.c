#include <lcom/lcf.h>

#include "KBC.h"
#include "i8042.h"

int(read_KBC_status)(uint8_t *status) {
    if (status == NULL) return -1;

    return util_sys_inb(KBC_STATUS_REGISTER, status);
}

int(read_KBC_output)(uint8_t *output) {
    if (output == NULL) return -1;

    uint8_t status;
    uint8_t tries = 10;

    while (tries) {
        tries--;

        if (read_KBC_status(&status) != 0) return -1;

        // Check if the output buffer is ready to be read
        if (OUTPUT_READY(status)) {
            if (util_sys_inb(KBC_OUTPUT_REGISTER, output) != 0) return -1; /* Read output */
            if (INVALID_PARITY(status)) return -1;                         /* Check parity status */
            if (INVALID_TIME_OUT(status)) return -1;                       /* Check time out */
            return 0;
        }

        tickdelay(micros_to_ticks(20000));
    }

    // Failed to read output
    return -1;
}
