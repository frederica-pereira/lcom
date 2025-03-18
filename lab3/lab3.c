#include <lcom/lcf.h>
#include <lcom/lab3.h>
#include <stdbool.h>

#include "kbd.h"

extern uint8_t scancode;
extern uint32_t count;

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
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(kbd_test_scan)() {  //*implemented
  uint8_t irq_set;
  int ipc_status;
  message msg;

  if (kbd_subscribe_int(&irq_set) != 0) return 1;
  
  while(scancode != 0x81) {
    if ((driver_receive(ANY, &msg, &ipc_status)) != 0 ) { 
      printf("driver_receive failed with: %d");
      continue;
    }
    
    if (is_ipc_notify(ipc_status)) { /* received notification */
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE: /* hardware interrupt notification */				
        if (msg.m_notify.interrupts & irq_set) {
          kbc_ih();
          kbd_print_scancode(!(BIT(7)&scancode),1,&scancode);
        }
        break;
        
        default: break;
      }
    } 
    else {}
  }

  if (kbd_unsubscribe_int() != 0) return 1;
  kbd_print_no_sysinb(count);

  return 0;
}

int(kbd_test_poll)() { //TODO: semi-implemented
  while(scancode != 0x81) {
    int attemps = 10;
    while (attemps)
    { 
      kbc_ih();
      kbd_print_scancode(!(BIT(7)&scancode),1,&scancode);
      if (scancode) break;
      
      
      tickdelay(micros_to_ticks(20000));
      attemps--;
    }
  }

  kbd_reset();
  kbd_print_no_sysinb(count);

  return 1;
}

int(kbd_test_timed_scan)(uint8_t n) {
  /* To be completed by the students */
  printf("%s is not yet implemented!\n", __func__);

  return 1;
}
