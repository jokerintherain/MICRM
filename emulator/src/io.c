#include "io.h"
#include "cpu.h"

void IO_tick(CPU* cpu, IO* io_unit){
    if(!io_unit->busy) return;

    io_unit->remaining_cycles--;
    if(io_unit->remaining_cycles == 0){
        execute_IO(cpu, io_unit);
        io_unit->busy = false;
        io_unit->done = true;
    }
}

void start_IO(IO* io_unit, INSTRUCTIONS instruction, uint8_t rD, uint8_t rS, bool reg_file){
    if(io_unit->busy) return;

    io_unit->busy = true;
    io_unit->done = false;
    io_unit->instruction = instruction;
    io_unit->rD = rD;
    io_unit->rS = rS;
    io_unit->reg_file = reg_file;   // false = A, true = B

    switch(instruction){
        case IN:
        case OUT:
            io_unit->remaining_cycles = 2;
            break;
        case IOST:
            io_unit->remaining_cycles = 3;
            break;
        default:
            io_unit->remaining_cycles = 0;
            io_unit->busy = false;
            io_unit->done = true;
            break;
    }
}

void execute_IO(CPU* cpu, IO* io_unit){
    uint8_t rD = io_unit->rD;
    uint8_t rS = io_unit->rS;
    Register* file = io_unit->reg_file ? cpu->register_file_B : cpu->register_file_A;

    // if nothing gets written, rD keeps its old value
    io_unit->result_buff = file[rD].u;

    switch(io_unit->instruction){
        case OUT:   // rD = port, rS = register
            if(rD >= 16) return;
            io_unit->write_ports[rD].u = file[rS].u;
        io_unit->write_IOST |= (1u << rD);    // output waiting
        break;

        case IN:    // rD = register, rS = port
            if(rS >= 16) return;
            io_unit->result_buff = io_unit->read_ports[rS].u;
        io_unit->read_IOST &= ~(1u << rS);    // input consumed
        break;

        case IOST:  // rS  0 = input status, otherwise output status
            io_unit->result_buff = (rS == 0) ? io_unit->read_IOST : io_unit->write_IOST;
            break;

        default:
            break;
    }
}
