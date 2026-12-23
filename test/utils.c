#include <stdio.h>
#include "../include/register_control.h" 

extern struct registers registers;

void print_registers(char *msg){

  printf("%s register A = %u, register B = %u, register C = %u, register D = %u, register E = %u, register H = %u, register L = %u, register F.Z = %u, register F.N = %u, register F.H = %u, register F.C = %u\n", 
         msg,
         registers.A,
         registers.B,
         registers.C,
         registers.D,
         registers.E,
         registers.H,
         registers.L,
         registers.F.Z,
         registers.F.N,
         registers.F.H,
         registers.F.C
         );

}

void set_registers_to(uint8_t val){
  registers.A = val;
  registers.B = val;
  registers.C = val;
  registers.D = val;
  registers.E = val;
  registers.H = val;
  registers.L = val;
}
void set_registers_to_zero(){
  registers.A = 0;
  registers.B = 0;
  registers.C = 0;
  registers.D = 0;
  registers.E = 0;
  registers.H = 0;
  registers.L = 0;

}
