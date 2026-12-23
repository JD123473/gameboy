#include <stdint.h>

#define UPPER_NIBBLE_MASK 0xF0
#define LOWER_NIBBLE_MASK 0x0F
#define UPPER_BYTE_MASK 0xFF00
#define LOWER_BYTE_MASK 0x00FF

#define BYTE_OFFSET 8

void _ADD(uint8_t immediate_val);
void _ADDHL(uint16_t immediate_val);
void _ADC(uint8_t immediate_val);
