#include "../include/instruction_set.h"
#include "../include/register_control.h"
#include "utils.h"

#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <CUnit/TestDB.h>
#include <endian.h>
#include <stdint.h>

extern struct registers registers;

void test_ADD_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);
  

  registers.A = 15;
  registers.B = 2;
  _ADD(registers.B);

  CU_ASSERT(registers.A == 15 + 2);
}

void test_ADD_1(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  registers.A = 0b10001111;
  registers.D = 0b1;
  _ADD(registers.D);

  CU_ASSERT(registers.F.H == true);
}

void test_ADD_2(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  registers.A = 0;
  registers.E = 0;

  _ADD(registers.E);

  CU_ASSERT(registers.F.H == false);
}

void test_ADDHL_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  uint8_t H_val = 0b00000001;
  uint8_t L_val = 0b00101100;
  uint8_t E_val = 0b00110010;
  
  registers.H = H_val;
  registers.L = L_val;
  registers.E = E_val;

  uint16_t result = read_register(REGISTER_HL) + E_val;

  _ADDHL(registers.E);

  CU_ASSERT(read_register(REGISTER_HL) == result);
}                                                         

void test_ADC_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);
  

  registers.A = 15;
  registers.C = 2;
  _ADC(registers.C);

  CU_ASSERT(registers.A == 15 + 2);
}

void test_ADC_1(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);
  
  registers.A = 15;
  registers.C = 2;
  write_flags(0xFF, C_MASK);
  _ADC(registers.C);

  CU_ASSERT(registers.A == 15 + 2 + 1);
}

int main(){

  
  CU_initialize_registry();

  /* _ADD */
  CU_pSuite _ADD_test_suite = CU_add_suite("_ADD", NULL, NULL);

  CU_add_test(_ADD_test_suite, "A + B", test_ADD_0);
  CU_add_test(_ADD_test_suite, "H flag. Setting A to 0b10001111 and D to 0b1", test_ADD_1);
  CU_add_test(_ADD_test_suite, "H flag edge case. Setting A to 0 and E to 0", test_ADD_2);

  /* _ADDHL */

  CU_pSuite _ADDHL_test_suite = CU_add_suite("_ADDHL", NULL, NULL);

  CU_add_test(_ADDHL_test_suite, "HL + E", test_ADDHL_0);
  
  /* _ADDC */

  CU_pSuite _ADDC_test_suite = CU_add_suite("_ADDC", NULL, NULL);

  CU_add_test(_ADDC_test_suite, "A + C without carry flag", test_ADC_0);
  CU_add_test(_ADDC_test_suite, "A + C with carry flag", test_ADC_1);


  CU_basic_run_tests();
  CU_cleanup_registry();

  return 0;
}




