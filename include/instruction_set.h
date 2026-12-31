#include <stdint.h>

#define UPPER_NIBBLE_MASK 0xF0
#define LOWER_NIBBLE_MASK 0x0F
#define UPPER_BYTE_MASK 0xFF00
#define LOWER_BYTE_MASK 0x00FF

#define BYTE_OFFSET 8

#define ELEVENTH_BIT_MASK 0x800

# define REGISTER_OPCODE_MASK 0b111


void _ADD(uint8_t immediate_val);
void _ADD_HL(uint16_t immediate_val);
void _ADC(uint8_t immediate_val);
void _SUB(uint8_t immediate_val);
void _DEC_8(uint8_t register_code);
void _DEC_16(uint8_t register_code);
void _INC_8(uint8_t register_code);
void _INC_16(uint8_t register_code);
void _RES(uint8_t bit_number, uint8_t register_code);
void _RES_HL(uint8_t bit_number, uint16_t memory_address);
void _SET(uint8_t bit_number, uint8_t register_code);
void _SET_HL(uint8_t bit_number, uint16_t memory_address);
