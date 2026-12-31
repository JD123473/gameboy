#include <stdint.h>
#include <stdbool.h>

#define Z_MASK 0b10000000
#define N_MASK 0b01000000 
#define H_MASK 0b00100000 
#define C_MASK 0b00010000 
#define ALL_FLAGS_MASK 0b11110000

#define REGISTER_A 7
#define REGISTER_B 0
#define REGISTER_C 1
#define REGISTER_D 2
#define REGISTER_E 3
#define REGISTER_F 6
#define REGISTER_H 4
#define REGISTER_L 5

#define REGISTER_AF 13
#define REGISTER_BC 14
#define REGISTER_DE 15
#define REGISTER_HL 16
#define REGISTER_PC 17
#define REGISTER_SP 18

#define MSB_REGISTER_MASK 0xFF00
#define LSB_REGISTER_MASK 0x00FF

#define REGISTERS_A_B_D_H_MASK MSB_REGISTER_MASK
#define REGISTERS_F_C_E_L_MASK LSB_REGISTER_MASK

#define REGISTER_LENGHT 8

 struct flags_register{
  bool Z; /* Zero flag */
  bool N; /* Substract flag */
  bool H; /* Half carry flag */
  bool C; /* Carry flag */
};

struct registers{
  uint8_t A; /* Accumulator */
  uint8_t B;
  uint8_t C;
  uint8_t D;
  uint8_t E;
  struct flags_register F;
  uint8_t H;
  uint8_t L;
  uint16_t PC;
  uint16_t SP;
};

uint16_t read_register(uint16_t register_code);
void write_register(uint16_t register_val, uint16_t register_code, ...);

uint8_t read_flags(uint8_t flag_mask);
void write_flags(uint8_t val, uint8_t flag_mask);

bool is_16_bits_register(uint8_t register_code);
bool is_8_bits_register(uint8_t register_code);
