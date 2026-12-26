#ifndef ALU_H
#define ALU_H




#include <stdint.h>
#include <stdbool.h>
#include "instructions.h"
typedef struct CPU cpu;


typedef struct{
    bool busy;
    bool done;

    uint8_t remaining_cycles;

    uint8_t rA;
    uint8_t rB;
    uint8_t rC;

    uint16_t result_buff;

    INSTRUCTIONS instruction;


} ALU;







void ALU_tick(CPU* cpu, ALU* alu_unit);

void start_ALU(ALU* alu_unit, INSTRUCTIONS instruction,
               uint8_t rA, uint8_t rB, uint8_t rC);

void execute_ALU(CPU* cpu, INSTRUCTIONS instruction,
                 uint8_t rA, uint8_t rB, uint8_t rC);

void update_alu_flag(CPU* cpu, uint32_t result);



#endif
