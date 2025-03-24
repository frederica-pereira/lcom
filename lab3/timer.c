#include <lcom/lcf.h>
#include <lcom/timer.h>
#include <stdint.h>
#include "i8254.h"


int timer_hook_id = 0;
int counter = 0;


int (timer_set_frequency)(uint8_t timer, uint32_t freq) { //*implemented!
  if (freq > TIMER_FREQ || freq < 19) return 1;

  uint8_t conf;
  if (timer_get_conf(timer, &conf)) return 1;
  
  int port;
  conf = (conf & 0x0F) | TIMER_LSB_MSB;
  
  switch (timer)
  {
  case 0:
    conf |= TIMER_SEL0;
    port = TIMER_0;
    break;
  
  case 1:
    conf |= TIMER_SEL1;
    port = TIMER_1;
    break;
  
  case 2:
    conf |= TIMER_SEL2;
    port = TIMER_2;
    break;

  default:
    return 1;
  }

  uint32_t iValue = TIMER_FREQ / freq;
  uint8_t lsb;
  uint8_t msb;
  util_get_MSB(iValue, &msb);
  util_get_LSB(iValue, &lsb);

  if (sys_outb(TIMER_CTRL, conf) != 0) return 1;
  if (sys_outb(port, lsb) != 0) return 1;
  if (sys_outb(port, msb) != 0) return 1;

  return 0;
}

int (timer_subscribe_int)(uint8_t *bit_no) { //*implemented!
  if (bit_no == NULL) return 1;
  *bit_no = BIT(timer_hook_id);

  return sys_irqsetpolicy(TIMER0_IRQ, IRQ_REENABLE, &timer_hook_id);
}

int (timer_unsubscribe_int)() { //*implemented!
  return sys_irqrmpolicy(&timer_hook_id);
}

void (timer_int_handler)() { //*implemented!
  counter++;
}

int (timer_get_conf)(uint8_t timer, uint8_t *st) { //*implemented!
  int port = TIMER_0 + timer;
  uint8_t RB_command = (BIT(7) | BIT(6) | BIT(5) | TIMER_RB_SEL(timer));

  if (!sys_outb(TIMER_CTRL,RB_command)) {return util_sys_inb(port,st);}

  return 1;
}

int (timer_display_conf)(uint8_t timer, uint8_t st, enum timer_status_field field) { //*implemented!
  union timer_status_field_val sparse;
  switch (field)
  {
  case tsf_all:
    sparse.byte = st;
    break;

  case tsf_initial:
    sparse.in_mode = (uint8_t)((st >> 4) & 3u);
    break;

  case tsf_mode:
    sparse.count_mode = (uint8_t)((st >> 1) & 7u);
    if (sparse.count_mode > 5)
    {
      sparse.count_mode -= 4;
    }
    
    break;

  case tsf_base:
    sparse.bcd = (bool)(st & 1u);
    break;
    
  default:
    return 1;
  }

  return timer_print_config(timer,field,sparse);
}
