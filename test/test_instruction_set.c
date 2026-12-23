#include "../include/instruction_set.h"
#include "../include/register_control.h"
#include "utils.h"
#include <stdio.h>

extern struct registers registers;

int main(){

  printf("TEST_INSTRUCTION_SET\n");
  

  printf("\nADD(C) \n");

  _ADD(registers.C);


  printf("\nTest H flag. Setting A to 0b10001111 and D to 0b1 \n");
  
  registers.A = 0b10001111;
  registers.D = 0b1;

  printf("\nADD(D)\n");

  _ADD(registers.D);

  printf("\nTest H flag edge case. Setting A to 0 and E to 0 \n");

  registers.A = 0;
  registers.E = 0;

  _ADD(registers.E);

  return 0;
}
