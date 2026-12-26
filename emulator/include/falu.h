#ifndef FALU_H
#define FALU_H


#include <stdint.h>
#include <stdbool.h>
#include "instructions.h"
typedef struct CPU CPU;


typedef struct{
    bool busy;
    bool done;

    uint8_t remaining_cycles;

    uint8_t rA;
    uint8_t rB;
    uint8_t rC;

    uint16_t result_buff;
    INSTRUCTIONS instruction;


} FALU;




void FALU_tick(CPU* cpu, FALU* falu_unit);
void start_FALU(FALU* falu_unit, INSTRUCTIONS instruction, uint8_t rA, uint8_t rB, uint8_t rC);
void execute_FALU(CPU* cpu, INSTRUCTIONS instruction, uint8_t rA, uint8_t rB, uint8_t rC, FALU* falu_unit);
void update_falu_flag(CPU* cpu, double result);


#endif
