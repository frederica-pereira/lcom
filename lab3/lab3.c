#include <lcom/lcf.h>
#include <lcom/lab3.h>
#include <stdbool.h>
#include <stdint.h>
#include "keyboard.h"
#include "kbc.c"
#include "timer.c"

extern uint8_t scancode;
extern uint32_t count_sys_inb;
extern int counter;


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
  printf("Sup b \n");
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
          
          kbd_print_scancode(!(BIT(7)&scancode), scancode==0xE0 ? 2 : 1, &scancode);
        }
        break;
        
        default: break;
      }
    } 
    else {}
  }

  if (kbd_unsubscribe_int() != 0) return 1;
  kbd_print_no_sysinb(count_sys_inb);

  return 0;
}

int(kbd_test_poll)() { //*implemented!
  uint8_t prev_scancode = scancode;

  while(scancode != 0x81) {
    int attemps = 1;
    while (attemps)
    { 
      kbc_ih();
      if (scancode == 0x00 || scancode==prev_scancode)
      {
        continue;
      }
      
      kbd_print_scancode(!(BIT(7)&scancode), scancode==0xE0 ? 2 : 1, &scancode);
      
      
      tickdelay(micros_to_ticks(20000));
      attemps--;
      prev_scancode = scancode;
    }
  }

  kbc_reset();
  kbd_print_no_sysinb(count_sys_inb);

  return 1;
}

int(kbd_test_timed_scan)(uint8_t n) { //*implemented!
  uint8_t irq_set;
  uint8_t irq_set_timer;
  int ipc_status;
  message msg;

  int time = n;

  if (timer_subscribe_int(&irq_set_timer) != 0) return 1;
  if (kbd_subscribe_int(&irq_set) != 0) return 1;

  while(scancode != 0x81 && time > 0) {
    if ((driver_receive(ANY, &msg, &ipc_status)) != 0 ) { 
      printf("driver_receive failed with: %d");
      continue;
    }
    
    if (is_ipc_notify(ipc_status)) { /* received notification */
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE: /* hardware interrupt notification */
        if (msg.m_notify.interrupts & irq_set) {
          kbc_ih();
          kbd_print_scancode(!(BIT(7)&scancode), scancode==0xE0 ? 2 : 1, &scancode);
          time = n;
        }
        break;
        
        if (msg.m_notify.interrupts & irq_set_timer) {
          timer_int_handler();
          if (counter%60==0) {
            time--;
          }
        }
        break;

        default: break;
      }
    } 
    else {}
  }

  if (timer_unsubscribe_int() != 0) return 1;
  if (kbd_unsubscribe_int() != 0) return 1;
  kbd_print_no_sysinb(count_sys_inb);

  return 0;
}
