#include <libopencm3/stm32/rcc.h>

//clock setup
static void rcc_setup(void){
  rcc_clock_setup_pll() //phase lock loop - dedicated hardware based on feedback loop taking one clock frequency and shifting it into another
}

int main(void) {

  while(1) {

  }

  return 0;
}
