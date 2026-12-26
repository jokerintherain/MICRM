#include <stdio.h>

#include "rom.h"






void start_ROM(ROM* rom_unit, uint32_t address){
    if(rom_unit->busy) return;
    if(address >= ROM_SIZE){
        printf("Bad ROM address: %u\n",(unsigned)address);
        return;

    }
    rom_unit->busy = true;
    rom_unit->done = false;
    rom_unit->address = address;
    rom_unit->remaining_cycles = 5;






}

void ROM_tick(ROM* rom_unit){
    if(!rom_unit->busy) return;


    rom_unit->remaining_cycles--;

    if(rom_unit->remaining_cycles == 0){
        execute_ROM(
            rom_unit
        );
        rom_unit->busy = false;
        rom_unit->done = true;


    }



}

void execute_ROM(ROM* rom_unit){

    rom_unit->data_output = rom_unit->instructions[rom_unit->address];



}
