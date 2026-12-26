#ifndef CPU_H
#define CPU_H



#include <stdint.h>
#include <stdbool.h>
#include "instructions.h"
#include "register_file.h"
#include "pipeline.h"
#include "cache_controller.h"
#include "alu.h"
#include "falu.h"
#include "io.h"

typedef struct{
    //registers
    Register register_file_A[32];
    Register register_file_B[32];

    //cache








    uint32_t stack_pointer;




    uint32_t program_counter;


    uint16_t alu_flag_register;




    //pipeline reg
    FETCH_REGISTER fetch_register;
    DECODE_REGISTER decode_register;
    WRITE_BACK_REGISTER write_back_register;



    //pipeline logic
    bool fetch_second_half; //false is still getting upper word, true = lower
    bool fetch_waiting; // we already asked the cache
    uint16_t fetch_buff; // the first half




    bool execute_waiting; // op already started



    // modules

    ALU alu_unit;
    IO io_unit;
    CACHE_CONTROLLER c_controller;







} CPU;

void fetch_stage(CPU* cpu);

#endif








