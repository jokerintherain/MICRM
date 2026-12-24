#include <stdio.h>
#include <stdint.h>
#include "instructions.c"
typedef struct{
    //registers
    int16_t register_file_A[32];
    int16_t register_file_B[32];
    int32_t stack_pointer;

    int16_t data_cache[64];

    int16_t read_io_ports[16];
    int16_t write_io_ports[16];

    int32_t program_counter;
    int32_t instruction_register;

    int16_t alu_flag_register;

    INSTRUCTION cur_instruction;
    int32_t clock_cycles ;
    int8_t remaining_cycle;


} CPU;











