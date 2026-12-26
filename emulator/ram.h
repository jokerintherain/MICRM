#ifndef RAM_H
#define RAM_H
#define RAM_SIZE (1u << 15)
#include <stdint.h>
#include <stdbool.h>


typedef struct{
    bool busy;
    bool done;


    int remaining_cycles;

    uint16_t data[RAM_SIZE];



    uint16_t address;
    uint16_t data_output;
    uint16_t data_input;


    bool is_write; // false means read



} RAM;
void execute_RAM(RAM* ram_unit);
void RAM_tick(RAM* ram_unit);
void start_RAM(RAM* ram_unit, uint32_t address, bool is_write, uint16_t data);
#endif
