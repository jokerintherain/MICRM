#ifndef CPU_H
#define CPU_H



#include <stdint.h>
#include "instructions.h"
#include "register_file.h"


typedef struct{
    //registers
    Register register_file_A[32];
    Register register_file_B[32];

    //cache
    Register data_cache[64];

    uint32_t stack_pointer;



    Register read_io_ports[16];
    Register write_io_ports[16];

    uint32_t program_counter;
    uint32_t instruction_register;

    uint16_t alu_flag_register;



} CPU;


#endif








