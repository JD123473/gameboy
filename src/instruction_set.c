#include "../include/register_control.h"
#include "../include/instruction_set.h"
#include <stdint.h>


#ifdef DEBUG 

#include "../test/utils.h"
#include <stdio.h>

#endif

extern struct registers registers;


void _ADD(uint8_t immediate_value){

  /* add register value to accumulator */

  #ifdef DEBUG 
  print_registers("Antes\n");
  #endif

  write_flags(0x0, N_MASK);


  if(registers.A > UINT8_MAX - immediate_value){
    write_flags(0xFF, C_MASK);
  } else{
    write_flags(0x0, C_MASK);
  }


  if((((registers.A & LOWER_NIBBLE_MASK) + immediate_value) & LOWER_NIBBLE_MASK) == 0 && (immediate_value != 0)){
    write_flags(0xFF, H_MASK);
  } else{
    write_flags(0x0, H_MASK);
  }


  registers.A += immediate_value; 

  if (registers.A == 0) {
    write_flags(0xFF, Z_MASK);
  }

#ifdef DEBUG 
  print_registers("Después\n");
#endif


}

void _ADDHL(uint16_t immediate_val){
/*
  TODO: las flags acá no hacen sentido, de momento esto es lo mejor:
  https://stackoverflow.com/questions/57958631/game-boy-half-carry-flag-and-16-bit-instructions-especially-opcode-0xe8
 */
  
  /* add val to HL
    
    Z - 
    N 0 
    H H 
    C C

   */

  #ifdef DEBUG 
  print_registers("Antes\n");
  #endif

  uint16_t register_val = read_register(REGISTER_HL);


  write_flags(0x0, N_MASK);


  if(register_val > UINT16_MAX - immediate_val){
    write_flags(0xFF, C_MASK);
  } else{
    write_flags(0x0, C_MASK);
  }


  // if((((register_val & LOWER_NIBBLE_MASK) + immediate_val) & LOWER_NIBBLE_MASK) == 0 && (immediate_val != 0)){
  //   write_flags(0xFF, H_MASK);
  // } else{
  //   write_flags(0x0, H_MASK);
  // }


  register_val += immediate_val; 

  if (register_val == 0) {
    write_flags(0xFF, Z_MASK);
  }

  registers.H = register_val >> BYTE_OFFSET ;
  registers.L = register_val & LOWER_BYTE_MASK;


#ifdef DEBUG 
  print_registers("Después\n");
#endif


}



void _ADC(uint8_t immediate_val){
  
  /* add val to accumulator with current carry flag 
    
    Z Z 
    N 0 
    H H 
    C C

   */

  #ifdef DEBUG 
  print_registers("Antes\n");
  #endif

  uint8_t register_val = read_register(REGISTER_A);


  write_flags(0x0, N_MASK);

  immediate_val += registers.F.C;


  if(register_val > UINT8_MAX - immediate_val){
    write_flags(0xFF, C_MASK);
  } else{
    write_flags(0x0, C_MASK);
  }


   if((((register_val & LOWER_NIBBLE_MASK) + immediate_val) & LOWER_NIBBLE_MASK) == 0 && (immediate_val != 0)){
     write_flags(0xFF, H_MASK);
   } else{
     write_flags(0x0, H_MASK);
   }


  register_val += immediate_val; 

  if (register_val == 0) {
    write_flags(0xFF, Z_MASK);
  }

  registers.A = register_val;

#ifdef DEBUG 
  print_registers("Después\n");
#endif


}
