#include <lcom/lcf.h>
#include <stdint.h>

uint32_t count = 0;

int (util_sys_inb) (int port, uint8_t *value) { //*implemented
  if (value == NULL) return 1;

  uint32_t value_32;
  if (sys_inb(port, &value_32) == OK) 
  {
    count++;
    *value = 0xFF & value_32; 
    return 0;
  }
  
  return 1;
}
