#include <lcom/lcf.h>

#include <stdint.h>

int(util_get_LSB)(uint16_t val, uint8_t *lsb) { return 1; }

int(util_get_MSB)(uint16_t val, uint8_t *msb) { return 1; }

int(util_sys_inb)(int port, uint8_t *value) {
    // Check if value pointer not NULL
    if (value == NULL) return 1;

    // 32bit word to store the in byte
    uint32_t in_word;

    // Perform kernal call
    if (sys_inb(port, &in_word)) return 1;

    // Store only last byte of in word
    *value = 0xFF & in_word;
    return 0;
}
