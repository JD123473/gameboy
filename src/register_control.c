#include <stdarg.h>
#include "../include/register_control.h"


#define REGISTER_A 1
#define REGISTER_B 2
#define REGISTER_C 3
#define REGISTER_D 4
#define REGISTER_E 5
#define REGISTER_F 6
#define REGISTER_H 8
#define REGISTER_L 12

#define REGISTER_AF 13
#define REGISTER_BC 14
#define REGISTER_DE 15
#define REGISTER_HL 16

#define MSB_REGISTER_MASK 0xFF00
#define LSB_REGISTER_MASK 0x00FF

#define REGISTERS_A_B_D_H_MASK MSB_REGISTER_MASK
#define REGISTERS_F_C_E_L_MASK LSB_REGISTER_MASK

#define REGISTER_LENGHT 8

struct registers registers = {1, 2, 3, 4, 5, {false,  false, false, false}, 6, 7};

uint8_t read_flags(uint8_t flag_mask){
  uint8_t return_val = 0;

  return_val = registers.F.Z << 4;
  return_val = (return_val << 1) | (registers.F.N << 4);
  return_val = (return_val << 1) | (registers.F.H << 4);
  return_val = (return_val << 1) | (registers.F.C << 4);

  return return_val & flag_mask;
}

void write_flags(uint8_t val, uint8_t flag_mask){
  if(flag_mask & Z_MASK){
    registers.F.Z = val & Z_MASK;
  }
  if(flag_mask & N_MASK){
    registers.F.N = val & N_MASK;
  }
  if(flag_mask & H_MASK){
    registers.F.H = val & H_MASK;
  }
  if(flag_mask & C_MASK){
    registers.F.C = val & C_MASK;
  }
}

uint16_t read_register(uint16_t register_code){
  
  uint16_t return_val;

  switch (register_code) {
    case REGISTER_A:
      return_val = registers.A;
      break;
    case REGISTER_B:
      return_val = registers.B;
      break;
    case REGISTER_C:
      return_val = registers.B;
      break;
    case REGISTER_D:
      return_val = registers.D;
      break;
    case REGISTER_E:
      return_val = registers.E;
      break;
    case REGISTER_F:
      return_val = read_flags(ALL_FLAGS_MASK);
            break;
    case REGISTER_H:
      return_val = registers.H;
      break;
    case REGISTER_L:
      return_val = registers.L;
      break;
    case REGISTER_AF:
      return_val = (registers.A << REGISTER_LENGHT) | read_flags(ALL_FLAGS_MASK);
      break;                       
    case REGISTER_BC:              
      return_val = (registers.B << REGISTER_LENGHT) | registers.C;
      break;                      
    case REGISTER_DE:             
      return_val = (registers.D << REGISTER_LENGHT) | registers.E;
      break;                       
  case REGISTER_HL:                
      return_val = (registers.H << REGISTER_LENGHT) | registers.L;
      break;
}
  return return_val;
}

void write_register(uint16_t register_val, uint16_t register_code, ...){

  switch (register_code) {
    case REGISTER_A:
      registers.A = register_val;
      break;
    case REGISTER_B:
      registers.B = register_val;
      break;
    case REGISTER_C:
      registers.C = register_val;
      break;
    case REGISTER_D:
      registers.D = register_val;
      break;
    case REGISTER_E:
      registers.E = register_val;
      break;
    case REGISTER_F:{ /* hay que poner {} para limitar el scope y que va_list no salga como duplicada */
      va_list args; 
      va_start(args, register_code);
      write_flags(register_val, va_arg(args, int)); /* se tiene que usar int */
      va_end(args);
      break;
    }
    case REGISTER_H:
      registers.H = register_val;
      break;
    case REGISTER_L:
      registers.L = register_val;
      break;
    case REGISTER_AF:{ 
      registers.A = register_val >> REGISTER_LENGHT;

      va_list args; 
      va_start(args, register_code);
      write_flags(register_val & LSB_REGISTER_MASK, va_arg(args, int));
      va_end(args);

      break;
    }
    case REGISTER_BC:
      registers.B = register_val >> REGISTER_LENGHT;
      registers.C = register_val & LSB_REGISTER_MASK;
      break;
    case REGISTER_DE:
      registers.D = register_val >> REGISTER_LENGHT;
      registers.E = register_val & LSB_REGISTER_MASK;
      break;
    case REGISTER_HL:
      registers.H = register_val >> REGISTER_LENGHT;
      registers.L = register_val & LSB_REGISTER_MASK;
      break;
  }
}

