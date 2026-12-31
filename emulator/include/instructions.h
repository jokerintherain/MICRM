#ifndef INSTRUCTION_H
#define INSTRUCTION_H

typedef enum {
    ALU_Z,
    ALU_C,
    ALU_NE,
    ALU_V,
    ALU_DZ,


    FALU_Z,
    FALU_NE,
    FALU_OV,
    FALU_UF,
    FALU_DZ,
    FALU_IV,
    FALU_NX,
    FALU_C,



} BRH_COND;

typedef enum {
    ALU_FLAG_Z   = 0x0001,
    ALU_FLAG_C   = 0x0002,
    ALU_FLAG_NE  = 0x0004,
    ALU_FLAG_V   = 0x0008,
    ALU_FLAG_DZ = 0x0800,
    FALU_FLAG_Z  = 0x0010, // zero
    FALU_FLAG_NE = 0x0020, //negative
    FALU_FLAG_OF = 0x0040, // floating overlow
    FALU_FLAG_UF = 0x0080, //floating underflow
    FALU_FLAG_DZ = 0x0100, // divison by zero
    FALU_FLAG_IV = 0x0200, //invalid floating operation
    FALU_FLAG_NX = 0x0400, //inexact flaoting value
    FALU_FLAG_C = 0X1000

} FLAGS;


typedef enum{
    // alu instructions
    ADD,
    SUB,
    AND,
    OR,
    XOR,
    MUL,
    DIV,
    RSH,
    LSH,
    ADI,
    SBI,

    // FALU instructions
    FADD,
    FSUB,
    FMUL,
    FDIV,
    FLSH,
    FRSH,
    FADI,
    FSBI,
    // FALU conversion
    FTI,
    ITF,
    FTUI,
    UITF,

    // control instructions
    JMP,
    BRH,
    JMF,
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
#endif
