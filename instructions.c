#include <stdio.h>



typedef enum{
    ADD,
    SUB,
    AND,
    OR,
    XOR,
    MUL,
    DIV,

    FADD,
    FSUB,
    FMUL,
    FDIV,
    FLSH,
    FRSH,


    FTI,
    ITF,
    FTUI,
    UITF,

    JMP,
    BRH,
    PSH,
    PSHI, // push integer
    PSHF, //push float
    PULI, //pull integer
    PULF, // pull float
    RET,
    HLT,


    IN, //read port
    OUT, // write to port
    IOST, //read port bus status




    INS, //increment stack_pointer
    DES, //decrement stack_pointer







} INSTRUCTIONS;
