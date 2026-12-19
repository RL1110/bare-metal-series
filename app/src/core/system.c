#include "core/system.h"
#include <libopencm3/stm32/rcc.h>
#include <libopencm3/stm32/gpio.h>
#include <libopencm3/cm3/systick.h>
#include <libopencm3/cm3/vector.h>

#define CPU_FREQUENCY 84000000 //84MHz (MAX IS 96K FOR F446RE)
#define SYSTICK_FREQUENCY 1000 //1kHz
volatile uint64_t ticks = 0; 

static uint64_t system_get_ticks(void){
  return ticks; //return the current value of the systick counter
}

void sys_tick_handler(void){
  ticks++; 
}

static void rcc_setup(void){
  rcc_clock_setup_pll(&rcc_hsi_configs[RCC_CLOCK_3V3_84MHZ]); //phase lock loop - dedicated hardware based on feedback loop taking one clock frequency and shifting it into another
}

static void systick_setup(void){
  systick_set_frequency(SYSTICK_FREQUENCY, CPU_FREQUENCY); //set systick frequency to 1kHz with 84MHz clock
  systick_counter_enable(); //enable systick counter
  systick_interrupt_enable(); //enable systick interrupt
}

void system_setup(void){
  rcc_setup();
  systick_setup(); 
}