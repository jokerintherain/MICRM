#ifndef IO_H
#define IO_H
#include <stdbool.h>
#include <stdint.h>
#include "instructions.h"
#include "register_file.h"

typedef struct{
    bool busy;
    bool done;
    int remaining_cycles;

    uint8_t rD;
    uint8_t rS;


    Register write_ports[16];
    Register read_ports[16];
    INSTRUCTIONS instruction;

} IO;

#endif
