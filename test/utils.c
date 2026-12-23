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
