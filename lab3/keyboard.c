#include <lcom/lcf.h>

#include "i8042.h"
#include "keyboard.h"

bool    keyboard_int_subscription_status = false;
int     hook_id                          = 0;
uint8_t scanCode[2]                      = { 0 };
bool    halfCode                         = false;
bool    doubleCode                       = false;

int(keyboard_subscribe_int)(uint8_t *bit_no) {
    if (keyboard_int_subscription_status) return 1;

    // Check input
    if (bit_no == NULL) return 1;

    // Init hook_id
    hook_id = 0;

    // Set bit number
    *bit_no = BIT(hook_id);

    // Subscribe to notifications
    int result = sys_irqsetpolicy(KBC_IRQ, IRQ_REENABLE | IRQ_EXCLUSIVE, &hook_id);
    if (result == 0) keyboard_int_subscription_status = true;
    return result;
}

int(keyboard_unsubscribe_int)() {
    if (keyboard_int_subscription_status) {
        int result = sys_irqrmpolicy(&hook_id);
        if (result == 0) keyboard_int_subscription_status = false;
        return result;
    } else return 1;
}

void(keyboard_ih)() {
    doubleCode = false;
    if (halfCode) {
        read_KBC_output(&scanCode[1]);
        halfCode   = false;
        doubleCode = true;
    } else {
        read_KBC_output(&scanCode[0]);
        if (scanCode[0] == DOUBLE_CODE_FIRST_BYTE) halfCode = true;
    }
}

void(keyboard_force_read)() { keyboard_ih(); }

int(enable_keyboard_interrupts)() {
    uint8_t commandByte;

    // Read command byte
    if (read_KBC_command_byte(&commandByte) != 0) return 1;

    // Enable keyboard interrupts
    commandByte = ENABLE_KEYBOARD_INT(commandByte);

    // Write command byte
    if (write_KBC_command_byte(commandByte) != 0) return 1;

    return 0;
}
