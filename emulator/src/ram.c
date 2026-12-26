#include <stdio.h>
#include "ram.h"





void start_RAM(RAM* ram_unit, uint32_t address, bool is_write, uint16_t data){

    if(ram_unit->busy) return;
    if(address >= RAM_SIZE){
        printf("Ram address is bad: %u\n",(unsigned)address);
        return;


    }
    ram_unit->busy = true;
    ram_unit->done = false;
    ram_unit->data_input = data;
    ram_unit->address = address;
    ram_unit->is_write = is_write;

    // reading and writing to ram takes same cycles
    ram_unit->remaining_cycles = 5;



}



void RAM_tick(RAM* ram_unit){
    if(!ram_unit->busy) return;


    ram_unit->remaining_cycles--;
    if(ram_unit->remaining_cycles == 0){

        execute_RAM(
            ram_unit
        );
        ram_unit->busy = false;
        ram_unit->done = true;

    }






}


void execute_RAM(RAM* ram_unit){

    //write request
    if(ram_unit->is_write){

        ram_unit->data[ram_unit->address] = ram_unit->data_input;


    }
    //read request
    else{
        ram_unit->data_output = ram_unit->data[ram_unit->address];


    }

}

