#include <stdio.h>
#include <stdint.h>
#include <bool.h>
#include "instructions.c"
#include "alu.c"


void update_alu_flag(CPU* cpu, int32_t result);
void ALU_tick(CPU* cpu, ALU* alu_unit);
void start_ALU(ALU* alu_unit, INSTRUCTION instruction, uint8_t rA, uint8_t rB, uint8_t rC);
void execute_ALU(CPU* cpu, INSTRUCTION instruction, uint8_t rA, uint8_t rB, uint8_t rC);
void update_alu_flag(CPU* cpu, int32_t result);





