#include <stdio.h>
#include "io.h"







void start_IO(IO* io_unit, INSTRUCTIONS instruction, uint8_t rD, uint8_t rS){
    if(io_unit->busy) return;

    io_unit->busy = true;
    io_unit->done = false;
    io_unit->instruction = instruction;
    io_unit->rD = rD;
    io_unit->rS = rS;



    switch(instruction){
        case IN:
        case OUT:
            io_unit->remaining_cycles = 2;
        case IOST:
            io_unit->remaining_cycles = 3;
    }




}
