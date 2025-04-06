#include <lcom/lcf.h>

#include <stdint.h>

#ifdef LAB3
uint32_t inb_counter = 0;
#endif

int(util_get_LSB)(uint16_t val, uint8_t *lsb) {
    if (lsb == NULL) return 1;
    *lsb = val & 0xFF;
    return 0;
}

int(util_get_MSB)(uint16_t val, uint8_t *msb) {
    if (msb == NULL) return 1;
    *msb = (val >> 8) & 0xFF;
    return 0;
}

int(util_sys_inb)(int port, uint8_t *value) {
    // Check if value pointer not NULL
    if (value == NULL) return 1;

#ifdef LAB3
    inb_counter++;
#endif

    // 32bit word to store the in byte
    uint32_t in_word;

    // Perform kernal call
    if (sys_inb(port, &in_word)) return 1;

    // Store only last byte of in word
    *value = 0xFF & in_word;
    return 0;
}
