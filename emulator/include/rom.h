#ifndef ROM_H
#define ROM_H
#define ROM_SIZE (1u << 20)
#include <stdint.h>
#include <stdbool.h>

typedef struct{
    bool busy;
    bool done;

    int remaining_cycles;

    uint16_t instructions[ROM_SIZE];


    uint32_t address;


    uint16_t data_output;



} ROM;


void start_ROM(ROM* rom_unit, uint32_t address);
void ROM_tick(ROM* rom_unit);
void execute_ROM(ROM* rom_unit);


#endif
