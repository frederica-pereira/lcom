#include <lcom/lcf.h>
#include <stdint.h>


uint32_t count_sys_inb = 0;


int(util_get_LSB)(uint16_t val, uint8_t *lsb) { //*implemented!
  if (lsb == NULL) return 1;
  *lsb = val & 0xFF;
  return 0;
}

int(util_get_MSB)(uint16_t val, uint8_t *msb) { //*implemented!
  if (msb == NULL) return 1;  
  *msb = val >> 8;

  return 0;
}

int (util_sys_inb) (int port, uint8_t *value) { //*implemented
  if (value == NULL) return 1;

  uint32_t value_32;
  if (sys_inb(port, &value_32) == OK) 
  {
    count_sys_inb++;
    *value = 0xFF & value_32; 
    return 0;
  }
  
  return 1;
}
