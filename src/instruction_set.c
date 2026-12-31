#include "../include/register_control.h"
#include "../include/instruction_set.h"
#include "../include/address_bus.h"
#include <stdint.h>


#ifdef DEBUG 

#include "../test/utils.h"
#include <stdio.h>

#endif


extern struct registers registers;

void instruction_selection(uint8_t opcode){

  uint8_t register_opcode = opcode & REGISTER_OPCODE_MASK;

  /*TODO: claramente faltan todas las demás xd */
  /* TODO: hay que hacer test de esta funcion */

  if(0){
    
  } else if(opcode < 0x86){
      /* add register value to accumulator */ 
    _ADD(read_register(register_opcode));
  } else if(opcode < 0x87){
    /* add contents of memory direction in HL to accumulator */ 
    _ADD(read_address(read_register(REGISTER_HL)));
  } else if (opcode < 0x88) {
    /* add accumulator to itself */ 
    _ADD(read_register(register_opcode));
  } else if (opcode < 0x8E){
    /* add register value to accumulator with carry flag */
    _ADC(register_opcode);
  } else if(opcode < 0x8F){
    /* add contents of memory direction in HL to accumulator with carry flag */
    _ADC(read_address(read_register(REGISTER_HL)));
  } else if(opcode < 0x90){
    /* add accumulator to itself with carry flag*/
    _ADC(read_register(register_opcode));
  }
}

void _ADD(uint8_t immediate_value){

  /* add immediate value to accumulator */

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


void _ADD_HL(uint16_t immediate_val){
  
  /* add val to HL
    
    Z - 
    N 0 
    H H set if there is change from bit 11
    C C set if there is carry from bit 15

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


  uint16_t cond1 = register_val & 0xFFF;
  uint16_t cond2 = immediate_val & 0xFFF;

  #ifdef DEBUG
  printf("cond 1 = %x\n", cond1);
  printf("cond 2 = %x\n", cond2);
  printf("cond 1 + cond 2  = %x\n", cond1 + cond2);
  printf("cond 1 + cond 2 > 0xFFF  = %d\n", cond1 + cond2 > 0xFFF);
  #endif /* ifdef DEBUG */
  

  if((cond1 + cond2 > 0xFFF) && immediate_val){
    write_flags(0xFF, H_MASK);
  } else{
    write_flags(0x0, H_MASK);
  }


  register_val += immediate_val; 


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

void _SUB(uint8_t immediate_value){

  /* substract immediate value to accumulator 
    
    Z Z 
    N 1 
    H H set if theres borrow from bit 8
    C C set if theres a borrow 
  */

  #ifdef DEBUG 
  print_registers("Antes\n");
  #endif

  write_flags(0xFF, N_MASK);

  if((uint16_t)(registers.A - immediate_value) > UINT8_MAX){ /* if it wraps arround. We have to cast it so it is not truncated*/ 
    write_flags(0xFF, C_MASK);
  } else{
    write_flags(0x0, C_MASK);
  }

  uint8_t condition_1 = registers.A & LOWER_NIBBLE_MASK;
  uint8_t condition_2 = immediate_value & LOWER_NIBBLE_MASK;

  if(((uint16_t)(condition_1 - condition_2) > 0xFFF) && immediate_value){
    write_flags(0xFF, H_MASK);
  } else{
    write_flags(0x0, H_MASK);
  }

  registers.A -= immediate_value; 

  if (registers.A == 0) {
    write_flags(0xFF, Z_MASK);
  }

#ifdef DEBUG 
  print_registers("Después\n");
#endif
}

void _SBC(uint16_t immediate_val);
void _AND(uint16_t immediate_val);
void _OR(uint16_t immediate_val);
void _XOR(uint16_t immediate_val);
void _CP(uint16_t immediate_val);

void _INC_8(uint8_t register_code){

  /* increments value in 8 bit register
      Z Z 
      N 0 
      H H 
      C - 
  */

#ifdef DEBUG
  print_registers("Antes\n");
#endif

  uint16_t register_value = read_register(register_code);

  write_flags(0x00, N_MASK);

  write_register(register_value + 1, register_code);


  if((uint8_t)(register_value + 1) == 0){
    write_flags(0xFF, Z_MASK);
  } else {  
    write_flags(0x0, Z_MASK);
  }

  uint8_t condition_1 = register_value & LOWER_NIBBLE_MASK;
  uint8_t condition_2 = 1 & LOWER_NIBBLE_MASK;

  if((uint16_t)(condition_1 + condition_2) > 0b111){
    write_flags(0xFF, H_MASK);
  } else{
    write_flags(0x0, H_MASK);
  }



#ifdef DEBUG
  print_registers("Despues\n");
#endif
}

void _INC_16(uint8_t register_code){

  /* increments value in 16 bit register
      Z _ 
      N _ 
      H _ 
      C - 
  */
  
  #ifdef DEBUG
  print_registers("Antes\n");
  #endif

  uint16_t register_value = read_register(register_code);

  
  write_register(register_value + 1, register_code);
  

  #ifdef DEBUG
  print_registers("Despues\n");
  #endif
}

void _DEC_8(uint8_t register_code){



  /* decrements value in register
      if r is 8 bits:

      Z Z 
      N 1 
      H H 
      C - 

      else:
      all flags unchanged
  */

#ifdef DEBUG
  print_registers("Antes\n");
#endif


  write_flags(0xFF, N_MASK);

  uint8_t register_value = read_register(register_code);
  uint8_t new_value = register_value - 1;

  if (new_value == 0){
    write_flags(0xFF, Z_MASK);
  }


  uint8_t condition_1 = register_value & LOWER_NIBBLE_MASK;
  uint8_t condition_2 = 1 & LOWER_NIBBLE_MASK;

  if((uint16_t)(condition_1 - condition_2) > 0xFFF){
    write_flags(0xFF, H_MASK);
  } else{
    write_flags(0x0, H_MASK);
  }

  write_register(register_value - 1, register_code);


#ifdef DEBUG
  print_registers("Despues\n");
#endif
}

void _DEC_16(uint8_t register_code){

  /* decrements value in register

      Z _ 
      N _ 
      H _ 
      C - 

  */

#ifdef DEBUG
  print_registers("Antes\n");
#endif


  uint16_t register_value = read_register(register_code);

  write_register(register_value - 1, register_code);


#ifdef DEBUG
  print_registers("Despues\n");
#endif
}

void _CCF();
void _SCF();
void _RRA();
void _RLA();
void _RRCA();
void _RRLA();
void _CPL();
void _BIT();

void _RES(uint8_t bit_number, uint8_t register_code){

  /* reset bit in register

      Z _ 
      N _ 
      H _ 
      C - 

  */

#ifdef DEBUG
  print_registers("Antes\n");
#endif

  uint8_t register_value = read_register(register_code);

  uint8_t mask = 0b1 << bit_number;

  mask = ~mask;
  

  write_register(register_value & mask, register_code);


#ifdef DEBUG
  print_registers("Despues\n");
#endif
}

void _RES_HL(uint8_t bit_number, uint16_t memory_address){

  /* reset bit in register

      Z _ 
      N _ 
      H _ 
      C - 

  */

#ifdef DEBUG
  print_registers("Antes\n");
#endif

  uint8_t register_value = read_address(memory_address);

  uint8_t mask = 0b1 << bit_number;

  mask = ~mask;

  write_to_address(memory_address, register_value & mask);

#ifdef DEBUG
  print_registers("Despues\n");
#endif
}

void _SET(uint8_t bit_number, uint8_t register_code){

  /* set bit in register

      Z _ 
      N _ 
      H _ 
      C - 

  */

#ifdef DEBUG
  print_registers("Antes\n");
#endif

  uint8_t register_value = read_register(register_code);

  uint8_t mask = 0b1 << bit_number;
  
  write_register(register_value | mask, register_code);


#ifdef DEBUG
  print_registers("Despues\n");
#endif
}

void _SET_HL(uint8_t bit_number, uint16_t memory_address){

  /* set bit in register

      Z _ 
      N _ 
      H _ 
      C - 

  */

#ifdef DEBUG
  print_registers("Antes\n");
#endif

  uint8_t register_value = read_address(memory_address);

  uint8_t mask = 0b1 << bit_number;

  write_to_address(memory_address, register_value | mask);

#ifdef DEBUG
  print_registers("Despues\n");
#endif
}

void _SRL();
void _RR();
void _RL();
void _RRC();
void _RLC();
void _SRA();
void _SLA();
void _SWAP();

/* TODO: implementar resto de funciones */
