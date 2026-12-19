#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/vector.h>
#include "core/system.h"

#define LED_PORT GPIOA
#define LED_PIN GPIO5

static void gpio_setup(void){
  rcc_periph_clock_enable(RCC_GPIOA); //enable clock for GPIOA
  gpio_mode_setup(LED_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_PIN); //set pin 5 of port A to output mode with no pull up or pull down
}

int main(void) {
  system_setup();
  gpio_setup();

  uint64_t start_time = system_get_ticks();

  while(1) {
    if(system_get_ticks() - start_time >= 1000) { //check if 1 second has passed
      gpio_toggle(LED_PORT, LED_PIN); //toggle pin 5 of port A
      start_time = system_get_ticks(); //reset start time
    }

  }
  return 0;
}
