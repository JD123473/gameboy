#include "../include/address_bus.h"
#include <stdint.h>

uint16_t address_bus[BUS_SIZE];

uint16_t read_address(uint16_t address){
  return address_bus[address];
}

void write_to_address(uint16_t address, uint16_t value){
  address_bus[address] = value;
}

