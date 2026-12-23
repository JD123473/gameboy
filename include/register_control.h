#include <stdint.h>
#include <stdbool.h>

#define Z_MASK 0b10000000
#define N_MASK 0b01000000 
#define H_MASK 0b00100000 
#define C_MASK 0b00010000 
#define ALL_FLAGS_MASK 0b11110000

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
};

uint16_t read_register(uint16_t register_code);
void write_register(uint16_t register_val, uint16_t register_code, ...);

uint8_t read_flags(uint8_t flag_mask);
void write_flags(uint8_t val, uint8_t flag_mask);

