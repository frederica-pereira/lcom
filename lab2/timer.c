#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int(timer_set_frequency)(uint8_t timer, uint32_t freq) { return 1; }

int(timer_subscribe_int)(uint8_t *bit_no) { return 1; }

int(timer_unsubscribe_int)() { return 1; }

void(timer_int_handler)() {}

int(timer_get_conf)(uint8_t timer, uint8_t *st) {
    // Check if valid input
    if (timer < 0 || timer > 2 || st == NULL) return 1;

    // Construct Command to send to control port
    // Readback Command, want status and not count, select the correct timer
    uint8_t readBackCommand = TIMER_RB_CMD | TIMER_RB_COUNT_ | TIMER_RB_SEL(timer);

    // Send Timer the read-back command
    if (sys_outb(TIMER_CTRL, readBackCommand)) return 1;

    // Read status from the select timer
    if (util_sys_inb(TIMER_0 + timer, st)) return 1;
    return 0;
}

int(timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) { return 1; }
