#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>

#define LED_PORT GPIOA
#define LED_PIN GPIO5

//clock setup
static void rcc_setup(void){
  rcc_clock_setup_pll(&rcc_hsi_configs[RCC_CLOCK_3V3_84MHZ]); //phase lock loop - dedicated hardware based on feedback loop taking one clock frequency and shifting it into another
}

static void gpio_setup(void){
  rcc_periph_clock_enable(RCC_GPIOA); //enable clock for GPIOA
  gpio_mode_setup(LED_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_PIN); //set pin 5 of port A to output mode with no pull up or pull down
}

static void delay_cycles(uint32_t cycles){ 
  for (uint32_t i = 0; i < cycles; i++) {
    __asm__("nop"); //no operation - assembly instruction that does nothing, used to waste time for delay
  }
}

int main(void) {
  rcc_setup();
  gpio_setup();

  while(1) {
    gpio_toggle(LED_PORT, LED_PIN); //toggle pin 5 of port A
    delay_cycles(84000000/8); //delay loop will take clock cycles
  }

  return 0;
}
