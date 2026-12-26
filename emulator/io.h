#ifndef IO_H
#define IO_H
#include <stdbool.h>
#include <stdint.h>
#include "instructions.h"
#include "register_file.h"
#include "cpu.h"
typedef struct CPU CPU;
typedef struct{
    bool busy;
    bool done;
    int remaining_cycles;
    bool reg_file; //0 = A, 1 = B
    uint8_t rD;
    uint8_t rS;

    uint16_t read_IOST;
    uint16_t write_IOST;
    Register write_ports[16];
    Register read_ports[16];
    INSTRUCTIONS instruction;


    // result
    uint16_t result_buff;


} IO;
void IO_tick(CPU* cpu, IO* io_unit);
void start_IO(IO* io_unit, INSTRUCTIONS instruction, uint8_t rD, uint8_t rS, bool reg_file);
void execute_IO(CPU* cpu, IO* io_unit);

#endif
