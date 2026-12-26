#ifndef CACHE_CONTROLLER_H
#define CACHE_CONTROLLER_H
#include <stdint.h>
#include <stdbool.h>
#include "register_file.h"


typedef struct{
    bool busy;
    bool done;


    //data cache

    Register data_cache[128];
    uint32_t data_tags[128];
    bool data_valid[128];



    //instruction cache
    Register instruction_cache[128];
    uint32_t instruction_tags[128];
    bool instruction_valid[128];


    uint32_t address; // scheduled address
    bool is_write; // false is read
    bool is_instruction;
    Register read_data; //read result



    // ram part

    Register write_data;
    bool mem_read;
    bool mem_write;







} CACHE_CONTROLLER;




void CACHE_tick(CACHE_CONTROLLER* c_controller, Register data, bool mem_ready);
void start_CACHE(CACHE_CONTROLLER* c_controller, uint32_t address, bool is_write, bool is_instruction, Register write_data);
void execute_CACHE(CACHE_CONTROLLER* c_controller, Register data, bool mem_ready);



#endif
