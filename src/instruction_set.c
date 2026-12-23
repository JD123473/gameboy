#include "../include/register_control.h"
#include <stdint.h>


#ifdef DEBUG 

#include "../test/utils.h"
#include <stdio.h>

#endif

#define UPPER_NIBBLE_MASK 0xF0
#define LOWER_NIBBLE_MASK 0x0F

extern struct registers registers;


void _ADD(uint8_t register_to_add){

  /* add register value to accumulator */

  #ifdef DEBUG 
  print_registers("Antes\n");
  #endif

  write_flags(0x0, N_MASK);


  if(registers.A > UINT8_MAX - register_to_add){
    write_flags(0xFF, C_MASK);
  } else{
    write_flags(0x0, C_MASK);
  }


  if((((registers.A & LOWER_NIBBLE_MASK) + register_to_add) & LOWER_NIBBLE_MASK) == 0 && (register_to_add != 0)){
    write_flags(0xFF, H_MASK);
  } else{
    write_flags(0x0, H_MASK);
  }


  registers.A += register_to_add; 

  if (registers.A == 0) {
    write_flags(0xFF, Z_MASK);
  }

#ifdef DEBUG 
  print_registers("Después\n");
#endif


}



