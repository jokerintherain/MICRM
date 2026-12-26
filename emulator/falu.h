#ifndef FALU_H
#define FALU_H


#include <stdint.h>
#include <stdbool.h>
#include "instructions.h"
#include "cpu.h"


typedef struct{
    bool busy;
    bool done;

    uint8_t remaining_cycles;

    uint8_t rA;
    uint8_t rB;
    uint8_t rC;

    uint16_t result_buff;
    INSTRUCTIONS instruction;


} FALU;
