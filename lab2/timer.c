#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int(timer_set_frequency)(uint8_t timer, uint32_t freq) { return 1; }

int(timer_subscribe_int)(uint8_t *bit_no) { return 1; }

int(timer_unsubscribe_int)() { return 1; }

void(timer_int_handler)() {}

int(timer_get_conf)(uint8_t timer, uint8_t *st) { return 1; }

int(timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) { return 1; }
