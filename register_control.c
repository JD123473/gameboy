#include <stdint.h>
#include <stdbool.h>
#include <stdarg.h>


#ifdef DEBUG
#include <stdio.h>
#endif /* ifdef DEBUG */


#define REGISTER_A 0b1
#define REGISTER_B 0x2
#define REGISTER_C 0x3
#define REGISTER_D 0x4
#define REGISTER_E 0x5
#define REGISTER_F 0x6
#define REGISTER_H 0x8
#define REGISTER_L 0x12

#define REGISTER_AF 0x13
#define REGISTER_BC 0x14
#define REGISTER_DE 0x15
#define REGISTER_HL 0x16

#define MSB_REGISTER_MASK 0xFF00
#define LSB_REGISTER_MASK 0x00FF

#define REGISTERS_A_B_D_H_MASK MSB_REGISTER_MASK
#define REGISTERS_F_C_E_L_MASK LSB_REGISTER_MASK

#define REGISTER_LENGHT 0x8

#define Z_MASK 0b1000 
#define N_MASK 0b0100 
#define H_MASK 0b0010 
#define C_MASK 0b0001 
#define ALL_FLAGS_MASK 0b1111

typedef struct{
  bool Z; /* Zero flag */
  bool N; /* Substract flag */
  bool H; /* Half carry flag */
  bool C; /* Carry flag */
} flags_register;

typedef struct{
  uint8_t A; /* Accumulator */
  uint8_t B;
  uint8_t C;
  uint8_t D;
  uint8_t E;
  flags_register F;
  uint8_t H;
  uint8_t L;
  } registers_struct;

registers_struct registers = {1, 2, 3, 4, 5, true,  false, true, false, 6, 7};

uint8_t read_flags(uint8_t flag_mask){
  /*TODO: Revisar porque creo que no esta funcionando xd */
  uint8_t return_val = 0;

  return_val = registers.F.Z;
  return_val = (return_val < 1) | registers.F.N;
  return_val = (return_val < 1) | registers.F.H;
  return_val = (return_val < 1) | registers.F.C;

  return return_val & flag_mask;
}

void write_flags(uint8_t val, uint8_t flag_mask){
  registers.F.Z |= val | flag_mask;
  registers.F.N |= val | flag_mask;
  registers.F.H |= val | flag_mask;
  registers.F.C |= val | flag_mask;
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
      return_val = read_flags(ALL_FLAGS_MASK) << (REGISTER_LENGHT / 2);
            break;
    case REGISTER_H:
      return_val = registers.H;
      break;
    case REGISTER_L:
      return_val = registers.L;
      break;
    case REGISTER_AF:
      return_val = (registers.A << REGISTER_LENGHT) | (read_flags(ALL_FLAGS_MASK) << (REGISTER_LENGHT / 2));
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

int main(){


#ifdef DEBUG 
  printf("%b\n", read_register(REGISTER_AF));
  write_register(0xFFFF, REGISTER_AF, ALL_FLAGS_MASK);
  printf("%b\n", read_register(REGISTER_AF));

#endif


  return 0;
}
