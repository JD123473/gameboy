#include "../include/instruction_set.h"
#include "../include/register_control.h"
#include "../include/address_bus.h"
#include "utils.h"


#include <CUnit/CUnit.h>
#include <CUnit/Basic.h>
#include <CUnit/TestDB.h>
#include <stdint.h>

extern struct registers registers;
extern uint16_t address_bus[];

/* _ADD */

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

void test_ADD_3(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  registers.A = 30;
  uint16_t address = 0xfcde;
  address_bus[address] = 45;

  write_register(address_bus[address], REGISTER_HL);

  _ADD(read_address(address));

  CU_ASSERT(registers.A == 30 + 45);
}

/* _ADHL */

void test_ADD_HL_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  uint8_t H_val = 0b00000001;
  uint8_t L_val = 0b00101100;
  uint8_t B_val = 0b00110010;
  uint8_t C_val = 0b00111010;
  
  registers.H = H_val;
  registers.L = L_val;
  registers.B = B_val;
  registers.C = C_val;

  uint16_t result = read_register(REGISTER_HL) + (B_val << BYTE_OFFSET) + C_val;

  _ADD_HL(read_register(REGISTER_BC));

  CU_ASSERT(read_register(REGISTER_HL) == result);
}                                                         

void test_ADD_HL_1(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  uint8_t H_val = 0b11111001; 
  uint8_t L_val = 0b11111111; 
  uint8_t D_val = 0b00000110; 
  uint8_t E_val = 0b00000001; 


  registers.H = H_val;
  registers.L = L_val;
  registers.D = D_val;
  registers.E = E_val;

  uint16_t result = read_register(REGISTER_HL) + (D_val << BYTE_OFFSET) + E_val;

  _ADD_HL(read_register(REGISTER_DE));

  CU_ASSERT(read_register(REGISTER_HL) == result);
  CU_ASSERT(registers.F.H == 1);
  CU_ASSERT(registers.F.C == 1);
}


void test_ADD_HL_2(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  uint8_t H_val = 0b10000000; 
  uint8_t L_val = 0b00000000; 
  uint8_t B_val = 0b10000000; 
  uint8_t C_val = 0b00000000; 

  registers.H = H_val;
  registers.L = L_val;
  registers.B = B_val;
  registers.C = C_val;

  uint16_t result = read_register(REGISTER_HL) + (B_val << BYTE_OFFSET) + C_val;

  _ADD_HL(read_register(REGISTER_BC));

  CU_ASSERT(read_register(REGISTER_HL) == result);
  CU_ASSERT(registers.F.H == 0);
  CU_ASSERT(registers.F.C == 1);
}

void test_ADD_HL_3(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  uint8_t H_val = 0b00001000; 
  uint8_t L_val = 0b00000000; 
  uint8_t B_val = 0b00001000; 
  uint8_t C_val = 0b00000000; 

  registers.H = H_val;
  registers.L = L_val;
  registers.B = B_val;
  registers.C = C_val;

  uint16_t result = read_register(REGISTER_HL) + (B_val << BYTE_OFFSET) + C_val;

  _ADD_HL(read_register(REGISTER_BC));

  CU_ASSERT(read_register(REGISTER_HL) == result);
  CU_ASSERT(registers.F.H == 1);
  CU_ASSERT(registers.F.C == 0);
}

/* _ADC */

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

/* _SUB */

void test_SUB_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);
  
  registers.A = 15;
  registers.C = 2;
  write_flags(0xFF, C_MASK);
  _SUB(registers.C);

  CU_ASSERT(registers.A == 15 - 2);
}

void test_SUB_1(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);
  
  registers.A = 15;
  registers.C = 20;
  write_flags(0xFF, C_MASK);
  _SUB(registers.C);

  CU_ASSERT(registers.A == (uint8_t)(15 - 20));
}

void test_SUB_2(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);
  
  registers.A = 55;
  registers.E = 200;
  _SUB(registers.E);

  CU_ASSERT(registers.A == (uint8_t)(55 - 200));
  CU_ASSERT(registers.F.C == true);
  CU_ASSERT(registers.F.H == true);
}

void test_SUB_3(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);
  
  registers.A = 18;
  registers.B = 3;
  _SUB(registers.B);

  CU_ASSERT(registers.A == (uint8_t)(18 - 3));
  CU_ASSERT(registers.F.H == true);
  CU_ASSERT(registers.F.C == false);
}

/* _DEC_8 */

void test_DEC_8_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  registers.B = 5;
  _DEC_8(REGISTER_B); 

  CU_ASSERT(registers.B == 4);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == true);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == false);
}

void test_DEC_8_1(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  registers.C = 1;
  _DEC_8(REGISTER_C);

  CU_ASSERT(registers.C == 0);
  CU_ASSERT(registers.F.Z == true);
  CU_ASSERT(registers.F.N == true);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == false);
}

void test_DEC_8_2(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  registers.D = 0x10;
  _DEC_8(REGISTER_D);

  CU_ASSERT(registers.D == 0x0F);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == true);
  CU_ASSERT(registers.F.H == true);
  CU_ASSERT(registers.F.C == false);
}

void test_DEC_8_3(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);
  registers.F.C = true; 

  registers.E = 0x00;
  _DEC_8(REGISTER_E);

  CU_ASSERT(registers.E == 0xFF);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == true);
  CU_ASSERT(registers.F.H == true);
  CU_ASSERT(registers.F.C == true); 
}

/* _DEC_16 */

void test_DEC_16_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  write_register(0x1235, REGISTER_BC);
  _DEC_16(REGISTER_BC); 

  CU_ASSERT(read_register(REGISTER_BC) == 0x1234);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == false);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == false);
}

void test_DEC_16_1(){
  set_registers_to_zero();
  write_flags(ALL_FLAGS_MASK, ALL_FLAGS_MASK); 

  write_register(0x0, REGISTER_HL);
  _DEC_16(REGISTER_HL);

  CU_ASSERT(read_register(REGISTER_HL) == 0xFFFF);
  CU_ASSERT(registers.F.Z == true);
  CU_ASSERT(registers.F.N == true);
  CU_ASSERT(registers.F.H == true);
  CU_ASSERT(registers.F.C == true);
}

void test_DEC_16_2(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);
  registers.F.N = true;
  registers.F.C = true;

  write_register(0x100, REGISTER_DE);
  _DEC_16(REGISTER_DE);

  CU_ASSERT(read_register(REGISTER_DE) == 0x00FF);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == true);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == true);
}

/* _INC_8 */

void test_INC_8_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  registers.B = 5;
  _INC_8(REGISTER_B); 

  CU_ASSERT(registers.B == 6);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == false);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == false);
}

void test_INC_8_1(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);
  registers.F.C = true; 

  registers.D = 0x0F;
  _INC_8(REGISTER_D);

  CU_ASSERT(registers.D == 0x10);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == false);
  CU_ASSERT(registers.F.H == true);
  CU_ASSERT(registers.F.C == true);
}

void test_INC_8_2(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  registers.A = 0xFF;
  _INC_8(REGISTER_A);

  CU_ASSERT(registers.A == 0x00);
  CU_ASSERT(registers.F.Z == true);
  CU_ASSERT(registers.F.N == false);
  CU_ASSERT(registers.F.H == true);
  CU_ASSERT(registers.F.C == false);
}

void test_INC_8_3(){
  set_registers_to_zero();
  write_flags(ALL_FLAGS_MASK, ALL_FLAGS_MASK); // N y C arrancan en true

  registers.E = 0x00;
  _INC_8(REGISTER_E);

  CU_ASSERT(registers.E == 0x01);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == false);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == true);
}

/* _INC_16 */ 

void test_INC_16_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  write_register(0x1234, REGISTER_BC);
  _INC_16(REGISTER_BC); 

  CU_ASSERT(read_register(REGISTER_BC) == 0x1235);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == false);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == false);
}

void test_INC_16_1(){
  set_registers_to_zero();
  write_flags(ALL_FLAGS_MASK, ALL_FLAGS_MASK);

  write_register(0xFFFF, REGISTER_HL);
  _INC_16(REGISTER_HL);

  CU_ASSERT(read_register(REGISTER_HL) == 0x0000);
  CU_ASSERT(registers.F.Z == true);
  CU_ASSERT(registers.F.N == true);
  CU_ASSERT(registers.F.H == true);
  CU_ASSERT(registers.F.C == true);
}

void test_INC_16_2(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);
  registers.F.C = true;
  registers.F.N = true;

  write_register(0xFF, REGISTER_DE);
  _INC_16(REGISTER_DE);

  CU_ASSERT(read_register(REGISTER_DE) == 0x0100);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == true);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == true);
}

/* _RES */

void test_RES_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  registers.B = 0xFF;
  _RES(0, REGISTER_B);

  CU_ASSERT(registers.B == 0xFE);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == false);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == false);
}

void test_RES_1(){
  set_registers_to_zero();
  write_flags(ALL_FLAGS_MASK, ALL_FLAGS_MASK);

  registers.A = 0x80;
  _RES(7, REGISTER_A);

  CU_ASSERT(registers.A == 0x00);
  CU_ASSERT(registers.F.Z == true);
  CU_ASSERT(registers.F.N == true);
  CU_ASSERT(registers.F.H == true);
  CU_ASSERT(registers.F.C == true);
}

void test_RES_2(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  registers.C = 0x00;
  _RES(3, REGISTER_C);

  CU_ASSERT(registers.C == 0x00);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == false);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == false);
}

/* _RES_HL */

void test_RES_HL_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  uint16_t addr = 0xC000;
  write_to_address(addr, 0xFF);
  _RES_HL(4, addr);

  CU_ASSERT(read_address(addr) == 0xEF);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == false);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == false);
}

void test_RES_HL_1(){
  set_registers_to_zero();
  write_flags(ALL_FLAGS_MASK, ALL_FLAGS_MASK);

  uint16_t addr = 0xC100;
  write_to_address(addr, 0x01);
  _RES_HL(0, addr);

  CU_ASSERT(read_address(addr) == 0x00);
  CU_ASSERT(registers.F.Z == true);
  CU_ASSERT(registers.F.N == true);
  CU_ASSERT(registers.F.H == true);
  CU_ASSERT(registers.F.C == true);
}

/* _SET */

void test_SET_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  registers.B = 0x00;
  _SET(0, REGISTER_B);

  CU_ASSERT(registers.B == 0x01);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == false);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == false);
}

void test_SET_1(){
  set_registers_to_zero();
  write_flags(ALL_FLAGS_MASK, ALL_FLAGS_MASK);

  registers.A = 0x00;
  _SET(7, REGISTER_A);

  CU_ASSERT(registers.A == 0x80);
  CU_ASSERT(registers.F.Z == true);
  CU_ASSERT(registers.F.N == true);
  CU_ASSERT(registers.F.H == true);
  CU_ASSERT(registers.F.C == true);
}

void test_SET_2(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  registers.C = 0xFF;
  _SET(3, REGISTER_C);

  CU_ASSERT(registers.C == 0xFF);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == false);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == false);
}

/* SET_HL */

void test_SET_HL_0(){
  set_registers_to_zero();
  write_flags(0x0, ALL_FLAGS_MASK);

  uint16_t addr = 0xC000;
  write_to_address(addr, 0x00);
  _SET_HL(4, addr);

  CU_ASSERT(read_address(addr) == 0x10);
  CU_ASSERT(registers.F.Z == false);
  CU_ASSERT(registers.F.N == false);
  CU_ASSERT(registers.F.H == false);
  CU_ASSERT(registers.F.C == false);
}

void test_SET_HL_1(){
  set_registers_to_zero();
  write_flags(ALL_FLAGS_MASK, ALL_FLAGS_MASK);

  uint16_t addr = 0xC100;
  write_to_address(addr, 0xFE);
  _SET_HL(0, addr);

  CU_ASSERT(read_address(addr) == 0xFF);
  CU_ASSERT(registers.F.Z == true);
  CU_ASSERT(registers.F.N == true);
  CU_ASSERT(registers.F.H == true);
  CU_ASSERT(registers.F.C == true);
}
int main(){

  
  CU_initialize_registry();

  /* _ADD */
  CU_pSuite _ADD_test_suite = CU_add_suite("_ADD", NULL, NULL);

  CU_add_test(_ADD_test_suite, "A + B", test_ADD_0);
  CU_add_test(_ADD_test_suite, "H flag. Setting A to 0b10001111 and D to 0b1", test_ADD_1);
  CU_add_test(_ADD_test_suite, "H flag edge case. Setting A to 0 and E to 0", test_ADD_2);
  CU_add_test(_ADD_test_suite, "A + (HL)", test_ADD_3);

  /* _ADD_HL */

  CU_pSuite _ADD_HL_test_suite = CU_add_suite("_ADD_HL", NULL, NULL);

  CU_add_test(_ADD_HL_test_suite, "HL + BC", test_ADD_HL_0);
  CU_add_test(_ADD_HL_test_suite, "C and H flag", test_ADD_HL_1);
  CU_add_test(_ADD_HL_test_suite, "just C flag", test_ADD_HL_2);
  CU_add_test(_ADD_HL_test_suite, "just H flag", test_ADD_HL_3);
  
  /* _ADC */

  CU_pSuite _ADC_test_suite = CU_add_suite("_ADC", NULL, NULL);

  CU_add_test(_ADC_test_suite, "A + C without carry flag", test_ADC_0);
  CU_add_test(_ADC_test_suite, "A + C with carry flag", test_ADC_1);

 /* _SUB */

  CU_pSuite _SUB_test_suite = CU_add_suite("_SUB", NULL, NULL);

  CU_add_test(_SUB_test_suite, "A - C", test_SUB_0);
  CU_add_test(_SUB_test_suite, "A - D with overflow", test_SUB_1);
  CU_add_test(_SUB_test_suite, "C flag", test_SUB_2);
  CU_add_test(_SUB_test_suite, "H flag", test_SUB_3);

  /* _DEC_8 */

  CU_pSuite _DEC_8_test_suite = CU_add_suite("_DEC_8", NULL, NULL);

  CU_add_test(_DEC_8_test_suite, "Normal decrement", test_DEC_8_0);
  CU_add_test(_DEC_8_test_suite, "Z flag", test_DEC_8_1);
  CU_add_test(_DEC_8_test_suite, "H flag", test_DEC_8_2);
  CU_add_test(_DEC_8_test_suite, "C flag unafected", test_DEC_8_3);

  /* _DEC_16 */

  CU_pSuite _DEC_16_test_suite = CU_add_suite("_DEC_16", NULL, NULL);

  CU_add_test(_DEC_16_test_suite, "Normal decrement", test_DEC_16_0);
  CU_add_test(_DEC_16_test_suite, "Wrap-around", test_DEC_16_1);
  CU_add_test(_DEC_16_test_suite, "Preserves N and C", test_DEC_16_2);

  /* _INC_8 */

  CU_pSuite _INC_8_test_suite = CU_add_suite("_INC_8", NULL, NULL);

  CU_add_test(_INC_8_test_suite, "8 bit increment", test_INC_8_0);
  CU_add_test(_INC_8_test_suite, "H flag and C preserved", test_INC_8_1);
  CU_add_test(_INC_8_test_suite, "Z and H flags on wrap-around ", test_INC_8_2);
  CU_add_test(_INC_8_test_suite, "Clears N and preserves C", test_INC_8_3);

  /* _INC_16 */

  CU_pSuite _INC_16_test_suite = CU_add_suite("_INC_16", NULL, NULL);

  CU_add_test(_INC_16_test_suite, "BC = BC + 1", test_INC_16_0);
  CU_add_test(_INC_16_test_suite, "Wrap around", test_INC_16_1);
  CU_add_test(_INC_16_test_suite, "Preserves flags", test_INC_16_2);

  /* _RES */

  CU_pSuite _RES_test_suite = CU_add_suite("_RES", NULL, NULL);

  CU_add_test(_RES_test_suite, "Reset bit 0", test_RES_0);
  CU_add_test(_RES_test_suite, "Reset bit 7 preserves flags", test_RES_1);
  CU_add_test(_RES_test_suite, "Reset already cleared bit", test_RES_2);

  /* _RES_HL */

  CU_pSuite _RES_HL_test_suite = CU_add_suite("_RES_HL", NULL, NULL);

  CU_add_test(_RES_HL_test_suite, "Reset bit in memory", test_RES_HL_0);
  CU_add_test(_RES_HL_test_suite, "Reset last set bit in memory preserves flags", test_RES_HL_1);

  /* _SET */

  CU_pSuite _SET_test_suite = CU_add_suite("_SET", NULL, NULL);

  CU_add_test(_SET_test_suite, "Set bit 0", test_SET_0);
  CU_add_test(_SET_test_suite, "Set bit 7 preserves flags", test_SET_1);
  CU_add_test(_SET_test_suite, "Set already set bit", test_SET_2);

  /* _SET_HL */

  CU_pSuite _SET_HL_test_suite = CU_add_suite("_SET_HL", NULL, NULL);

  CU_add_test(_SET_HL_test_suite, "Set bit in memory", test_SET_HL_0);
  CU_add_test(_SET_HL_test_suite, "Set bit 0 in memory preserves flags", test_SET_HL_1);

  CU_basic_run_tests();
  CU_cleanup_registry();

  return 0;
}



