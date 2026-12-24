#include <stdio.h>
#include <stdint.h>
#include <bool.h>
#include "instructions.c"


typedef struct{
    bool busy;
    bool done;

    uint8_t remaining_cycles;

    uint8_t rA;
    uint8_t rB;
    uint8_t rC;


    INSTRUCTION instruction;


} ALU;

ALU alu_unit;


void ALU_tick(CPU* cpu, ALU* alu_unit){

    if(!alu_unit->busy) return;

    alu_unit->remaining_cycles--;



    if(alu_unit->remaining_cycles == 0){
        execute_ALU(
            cpu,
            alu_unit->instruction,
            alu_unit->rA,
            alu_unit->rB,
            alu_unit->rC
        );






    }



}







void start_ALU(ALU* alu_unit, INSTRUCTION instruction, uint8_t rA, uint8_t rB, uint8_t rC){


    if(alu_unit->busy) return;
    //exit if instruction is scheduled already



    //configure alu unit
    alu_unit->busy = true;
    alu_unit-> done = false;
    alu_unit->instruction = instruction;
    alu_unit->rA = rA;
    alu_unit->rB = rB;
    alu_unit->rC = rC;




    switch(instruction){
        case ADD:
        case SUB:
            alu_unit->remaining_cycles = 3;
            break;
        case OR:
        case AND:
        case XOR:
        case RSH:
        case LSH:
            alu_unit->remaining_cycles = 2;
            break;
        case MUL:
        case DIV:
            alu_unit->remaining_cycles = 10;
            break;

        default:
            alu_unit->remaining_cycles = 0;
            alu_unit->busy = false;
            alu_unit->done = true;

    }

}
void execute_ALU(CPU* cpu, INSTRUCTION instruction, uint8_t rA, uint8_t rB, uint8_t rC){
    int32_t result;


    switch(instruction){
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

















void update_alu_flag(CPU* cpu, int32_t result);




void ALU_tick(CPU* cpu){




}



void start_ALU(CPU* cpu, INSTRUCTION instruction){
    cpu->current
    switch(instruction){
        case ADD:
        case SUB:
            cpu->remaining_cycle = 2;
            break;
        case OR:
        case AND:
        case XOR:
        case RSH:
        case LSH:
            cpu->remaining_cycle = 1;
            break;
        case MUL:
        case DIV:
            cpu-> remaining_cycle = 10;

    }


}
void ALU(CPU* cpu, INSTRUCTIONS instruction, char rA, char rB, char rC, int clock_cycles){
    int32_t result;


    switch(instruction){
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
