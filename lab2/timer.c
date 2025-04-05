#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int hook_id = 0;

int timerCounter = 0;

int(timer_set_frequency)(uint8_t timer, uint32_t freq) {
    // Check if valid input
    // Timer must be one of 0, 1 or 2
    // Frequency must be between the max and the min
    // Min is 19 because a lower frequency would require a greater than 16bit counter
    if (timer < 0 || timer > 2 || freq > TIMER_FREQ || freq < 19) return 1;

    // Read current timer status
    uint8_t timerStatus;
    timer_get_conf(timer, &timerStatus);

    // Construct Command to send to control port
    // Timer in bits 6 and 7 (SC0 and SC1), write order
    // And maintain the rest of the timer configuration
    uint8_t controlWord = (timer << 6) | TIMER_LSB_MSB | (timerStatus & 0x0F);

    // Send the write command
    if (sys_outb(TIMER_CTRL, controlWord)) return 1;

    // Calculate counter initial value
    uint16_t value = TIMER_FREQ / freq;
    uint8_t  lsb, msb;
    if (util_get_LSB(value, &lsb)) return 1;
    if (util_get_MSB(value, &msb)) return 1;

    // Write bytes in order, lsb then msb
    if (sys_outb(TIMER_0 + timer, lsb)) return 1;
    if (sys_outb(TIMER_0 + timer, msb)) return 1;

    return 0;
}

int(timer_subscribe_int)(uint8_t *bit_no) {
    // Check input
    if (bit_no == NULL) return 1;

    // Init hook_id
    hook_id = 0;

    // Set bit number
    *bit_no = BIT(hook_id);

    // Subscribe to notifications
    return sys_irqsetpolicy(TIMER0_IRQ, IRQ_REENABLE, &hook_id) != 0;
}

int(timer_unsubscribe_int)() {
    // Remove subscription using the previously set hook_id
    return sys_irqrmpolicy(&hook_id);
}

void(timer_int_handler)() { timerCounter++; }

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

int(timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) {
    union timer_status_field_val value;
    enum timer_init              initialisationMode;
    uint8_t                      countMode;
    bool                         inBCD;

    // Initialisation mode, bits 4 and 5 (RW0 and RW1)
    initialisationMode = (st >> 4) & 0x3;

    // Count mode, bits 1, 2 and 3 (M0, M1 and M2)
    countMode = (st >> 1) & 0x7;
    // In mode 2 and 3, bit M3 should be ignored
    if (countMode > 5) countMode -= 4;

    // Counting base, bit 0 (BCD)
    inBCD = st & 0x1;

    // Select desired value
    switch (field) {
    case tsf_all    : value.byte = st; break;
    case tsf_initial: value.in_mode = initialisationMode; break;
    case tsf_mode   : value.count_mode = countMode; break;
    case tsf_base   : value.bcd = inBCD; break;
    default         : return 1;
    }

    // Print config
    if (timer_print_config(timer, field, value)) return 1;
    return 0;
}
