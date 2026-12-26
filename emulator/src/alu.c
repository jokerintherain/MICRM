#include "alu.h"
#include "cpu.h"





void ALU_tick(CPU* cpu, ALU* alu_unit){

    if(!alu_unit->busy) return;

    alu_unit->remaining_cycles--;



    if(alu_unit->remaining_cycles == 0){
        execute_ALU(
            cpu,
            alu_unit->instruction,
            alu_unit->rA,
            alu_unit->rB,
            alu_unit->rC,
            alu_unit
        );


        alu_unit->busy = false;
        alu_unit->done = true;



    }



}







void start_ALU(ALU* alu_unit, INSTRUCTIONS instruction, uint8_t rA, uint8_t rB, uint8_t rC){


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
void execute_ALU(CPU* cpu, INSTRUCTIONS instruction, uint8_t rA, uint8_t rB, uint8_t rC, ALU* alu_unit){
    uint32_t result;


    switch(instruction){
        case ADD:
            result =  cpu->register_file_A[rA].u + cpu->register_file_A[rB].u;
            alu_unit->result_buff = (uint16_t)result;
            update_alu_flag(cpu, result);
            break;
        case SUB:
            result =  cpu->register_file_A[rA].u - cpu->register_file_A[rB].u;
            alu_unit->result_buff = (uint16_t)result;
            update_alu_flag(cpu, result);
            break;
        case MUL:
            result =  (uint32_t)cpu->register_file_A[rA].u * cpu->register_file_A[rB].u;
            alu_unit->result_buff = (uint16_t)result;
            update_alu_flag(cpu, result);
            break;
        case DIV:
            if(cpu->register_file_A[rB].u == 0){
                cpu->alu_flag_register |= ALU_FLAG_DZ;
                return;

            }

            cpu->alu_flag_register &= ~ALU_FLAG_DZ;
            result =  cpu->register_file_A[rA].u / cpu->register_file_A[rB].u;
            alu_unit->result_buff = (uint16_t)result;
            update_alu_flag(cpu, result);
            break;
        case AND:
            result =  cpu->register_file_A[rA].u & cpu->register_file_A[rB].u;
            alu_unit->result_buff = (uint16_t)result;
            update_alu_flag(cpu, result);
            break;
        case OR:
            result =  cpu->register_file_A[rA].u | cpu->register_file_A[rB].u;
            alu_unit->result_buff = (uint16_t)result;
            update_alu_flag(cpu, result);
            break;
        case XOR:
            result =  cpu->register_file_A[rA].u ^ cpu->register_file_A[rB].u;
            alu_unit->result_buff = (uint16_t)result;
            update_alu_flag(cpu, result);
            break;
        case RSH:{



            bool carry = cpu->register_file_A[rA].u & 0x0001;

            result =  cpu->register_file_A[rA].u >> 1;
            alu_unit->result_buff = (uint16_t)result;
            update_alu_flag(cpu, result);
            if(carry)
                cpu->alu_flag_register |= ALU_FLAG_C;
            else
                cpu->alu_flag_register &= ~ALU_FLAG_C;
            break;
        }
        case LSH:
            result =  cpu->register_file_A[rA].u << 1;
            alu_unit->result_buff = (uint16_t)result;
            update_alu_flag(cpu, result);
            break;
        default:
            break;

    }


}
void update_alu_flag(CPU* cpu, uint32_t result){
    uint16_t conv_result = (uint16_t)result;



    // zero flags
    if(conv_result == 0)
        cpu->alu_flag_register |= ALU_FLAG_Z;  //zero flag

    else
        cpu-> alu_flag_register &= ~ALU_FLAG_Z; // set zero flag to 0



    // carry flags
    if(result > 0xFFFF)
        cpu->alu_flag_register |= ALU_FLAG_C; // carry flag set to 1

    else
        cpu->alu_flag_register &= ~ALU_FLAG_C; // carry flag  set to 0



    // check if its negative
    if(conv_result & 0x8000)
        cpu->alu_flag_register |= ALU_FLAG_NE; // negative flag

    else
        cpu->alu_flag_register &= ~ALU_FLAG_NE; // negative flag





}





