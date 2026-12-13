#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/vector.h>

#define LED_PORT GPIOA
#define LED_PIN GPIO5

#define CPU_FREQUENCY 84000000 //84MHz (MAX IS 96K FOR F446RE)
#define SYSTICK_FREQUENCY 1000 //1kHz

volatile uint64_t ticks = 0; //volatile variable to storeinterrupt time
// 64 bit for long running counters, 32 bit microcontrollers cannot atomically handle 64 bit values requiring isolation from other interrupts



//clock setup
static void rcc_setup(void){
  rcc_clock_setup_pll(&rcc_hsi_configs[RCC_CLOCK_3V3_84MHZ]); //phase lock loop - dedicated hardware based on feedback loop taking one clock frequency and shifting it into another
}

static void gpio_setup(void){
  rcc_periph_clock_enable(RCC_GPIOA); //enable clock for GPIOA
  gpio_mode_setup(LED_PORT, GPIO_MODE_OUTPUT, GPIO_PUPD_NONE, LED_PIN); //set pin 5 of port A to output mode with no pull up or pull down
}

//interrupt setup
static void systick_setup(void){
  systick_set_frequency(SYSTICK_FREQUENCY, CPU_FREQUENCY); //set systick frequency to 1kHz with 84MHz clock
  systick_counter_enable(); //enable systick counter
  systick_interrupt_enable(); //enable systick interrupt
}

//interrupt handler for systick
void sys_tick_handler(void){
  ticks++; 
}

static uint64_t get_ticks(void){
  return ticks; //return the current value of the systick counter
}

int main(void) {
  rcc_setup();
  gpio_setup();
  systick_setup(); 

  uint64_t start_time = get_ticks();

  while(1) {
    if(get_ticks() - start_time >= 1000) { //check if 1 second has passed
      gpio_toggle(LED_PORT, LED_PIN); //toggle pin 5 of port A
      start_time = get_ticks(); //reset start time
    }

  }
  return 0;
}
