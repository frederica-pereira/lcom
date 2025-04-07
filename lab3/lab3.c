#include <lcom/lab3.h>
#include <lcom/lcf.h>

#include <stdbool.h>
#include <stdint.h>

#include "i8042.h"
#include "keyboard.h"
#include "util.h"

extern uint32_t inb_counter;

extern uint8_t scanCode[2];
extern bool    halfCode;
extern bool    doubleCode;

int main(int argc, char *argv[]) {
    // sets the language of LCF messages (can be either EN-US or PT-PT)
    lcf_set_language("EN-US");

    // enables to log function invocations that are being "wrapped" by LCF
    // [comment this out if you don't want/need it]
    lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");

    // enables to save the output of printf function calls on a file
    // [comment this out if you don't want/need it]
    lcf_log_output("/home/lcom/labs/lab3/output.txt");

    // handles control over to LCF
    // [LCF handles command line arguments and invokes the right function]
    if (lcf_start(argc, argv)) return 1;

    // LCF clean up tasks
    // [must be the last statement before return]
    lcf_cleanup();

    return 0;
}

int(kbd_test_scan)() {
    // Subscribe to the interrupts and store identifier bit mask
    uint8_t keyboard_bit_no;
    if (keyboard_subscribe_int(&keyboard_bit_no) != 0) return 1;

    // Start interrupt loop
    int     result;
    int     ipc_status;
    message msg;
    while (scanCode[0] != BREAK_ESC_CODE) {
        // Receive message
        if ((result = driver_receive(ANY, &msg, &ipc_status)) != 0) {
            // Print error
            printf("driver_receive failed with: %d", result);
            continue;
        }

        if (is_ipc_notify(ipc_status))                           // Check if it a notification and not a message
            if (_ENDPOINT_P(msg.m_source) == HARDWARE)           // Check if it is from hardware
                if (msg.m_notify.interrupts & keyboard_bit_no) { // Check if it the right interrupt
                    keyboard_ih();
                    if (halfCode) continue;
                    if (doubleCode) kbd_print_scancode(IS_MAKE(scanCode[1]), 2, scanCode);
                    else kbd_print_scancode(IS_MAKE(scanCode[0]), 1, scanCode);
                }
    }

    // Unsubscribe from interrupts
    if (keyboard_unsubscribe_int() != 0) return 1;

    // Print number of sys_inb calls
    if (kbd_print_no_sysinb(inb_counter) != 0) return 1;

    return 0;
}

int(kbd_test_poll)() {
    uint8_t keyboardStatus;

    while (scanCode[0] != BREAK_ESC_CODE) {
        // Read keyboard status
        if (read_KBC_status(&keyboardStatus) != 0) return 1;

        // Wait if no output is ready to be read
        if (!OUTPUT_READY(keyboardStatus)) {
            KBC_WAIT();
            continue;
        }

        // Read byte code and print it
        keyboard_force_read();
        if (halfCode) continue;
        if (doubleCode) kbd_print_scancode(IS_MAKE(scanCode[1]), 2, scanCode);
        else kbd_print_scancode(IS_MAKE(scanCode[0]), 1, scanCode);
    }

    // Re-enable keyboard interrupts
    if (enable_keyboard_interrupts() != 0) return 1;

    // Print number of sys_inb calls
    if (kbd_print_no_sysinb(inb_counter) != 0) return 1;

    return 0;
}

int(kbd_test_timed_scan)(uint8_t n) {
    /* To be completed by the students */
    printf("%s is not yet implemented!\n", __func__);

    return 1;
}
