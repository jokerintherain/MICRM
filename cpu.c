#include <stdio.h>
#include <stdint.h>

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
typedef struct{
    //registers
    int16_t register_file_A[32];
    int16_t register_file_B[32];
    int32_t stack_pointer;

    int16_t data_cache[64];

    int16_t read_io_ports[16];
    int16_t write_io_ports[16];



    int16_t alu_flag_register;




} CPU;



void update_alu_flag(CPU* cpu, int32_t result);

void ALU(CPU* cpu, INSTRUCTIONS instruction, char rA, char rB, char rC, int clock_cycles){
    int32_t result;


    switch(instruction):
        case ADD:
            result =  cpu->register_file_A[rA] + cpu->register_file_A[rB];
            cpu->register_file_A[rC] = (int16_t)result;
            update_alu_flag(CPU* cpu, reuslt);
            break;
        case SUB:
            result =  cpu->register_file_A[rA] - cpu->register_file_A[rB];
            cpu->register_file_A[rC] = (int16_t)result;
            update_alu_flag(CPU* cpu, reuslt);
            break;
        case MUL:
            result =  cpu->register_file_A[rA] * cpu->register_file_A[rB];
            cpu->register_file_A[rC] = (int16_t)result;
            update_alu_flag(CPU* cpu, reuslt);
            break;
        case DIV:
            result =  cpu->register_file_A[rA] / cpu->register_file_A[rB];
            cpu->register_file_A[rC] = (int16_t)result;
            update_alu_flag(CPU* cpu, reuslt);
            break;
        case AND:
            result =  cpu->register_file_A[rA] & cpu->register_file_A[rB];
            cpu->register_file_A[rC] = (int16_t)result;
            update_alu_flag(CPU* cpu, reuslt);
            break;
        case OR:
            result =  cpu->register_file_A[rA] | cpu->register_file_A[rB];
            cpu->register_file_A[rC] = (int16_t)result;
            update_alu_flag(CPU* cpu, reuslt);
            break;
        case XOR:
            result =  cpu->register_file_A[rA] ^ cpu->register_file_A[rB];
            cpu->register_file_A[rC] = (int16_t)result;
            update_alu_flag(CPU* cpu, reuslt);
            break;
        case RSH:
            result =  cpu->register_file_A[rA] >> 1;
            cpu->register_file_A[rC] = (int16_t)result;
            update_alu_flag(CPU* cpu, reuslt);
            break;
        case LSH:
            result =  cpu->register_file_A[rA] << 1;
            cpu->register_file_A[rC] = (int16_t)result;
            update_alu_flag(CPU* cpu, reuslt);
            break;
        default:
            break;




}
void update_alu_flag(CPU* cpu, int32_t result){
    int16_t conv_result = (int16_t)result;



    // zero flags
    if(conv_result == 0){
        cpu->alu_flag_register |= 0x0001;  //zero flag
        cpu->alu_flag_register &= ~0x002; // not zero flag

    }
    else{
        cpu-> alu_flag_register &= ~0x001; // set zero flag to 0
        cpu->alu_flag_register |= 0x0002; // set not zer to 1;



    }

   // carry flags
    if(result & 0x10000){
        cpu->alu_flag_register |= 0x0002; // carry flag
        cpu->alu_flag_register &= ~0x0004; // not carry falg


    }
    else{
        cpu->alu_flag_register &= ~0x0002;
        cpu->alu_flag_register |= 0x0004;

    }

    // check if its negative
    if(conv_result & 0x8000){
        cpu->alu_flag_register |= 0x0008; // negative flag
        cpu->alu_flag_register &= ~0x0008; // positive flag
    }
    else{
        cpu->alu_flag_register &= ~0x0008; // negative flag
        cpu->alu_flag_register |= 0x0008; // positive flag


    }






}
