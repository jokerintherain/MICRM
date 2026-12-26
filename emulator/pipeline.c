#include <stdio.h>
#include "cpu.h"
#include "cache_controller.h"



void fetch_stage(CPU* cpu){


    // do nothing, decode register hasnt taken the previous instruction
    if(cpu->fetch_register.instruction_valid) return;







    else{

        if(!cpu->fetch_waiting){
            uint32_t instruction_address = cpu->program_counter;

            if(cpu->fetch_second_half)
                instruction_address++; // points to the lower part

                start_CACHE(
                    &cpu->c_controller,
                    instruction_address,
                    0, // no write
                    1, //instruction type
                    (Register){0} // value ignored
                );

            cpu->fetch_waiting = true;

        }

        else if(cpu->c_controller.done){
            // not waiting
            cpu->fetch_waiting = false;
            if(!cpu->fetch_second_half){
                // we have the first upper word of the instruction

                cpu->fetch_buff = cpu->c_controller.read_data.u; //unsigned cuz fetch buff is uin16_t
                cpu->fetch_second_half = true;



            }



            // we have the full instruction
            else{
                uint32_t instruction = (uint32_t)cpu->fetch_buff << 16 | cpu->c_controller.read_data.u;


                // config the fetch register
                cpu->fetch_register.instruction_valid = true;
                cpu->fetch_register.address = cpu->program_counter;
                cpu->fetch_register.instruction = instruction;


                //advance program counter

                cpu->program_counter += 2; // each instruction is 32bits, must advance by 2 because rom is 16bit each address


                cpu->fetch_second_half = false;





            }












        }

    }


}





void decode_stage(CPU* cpu){


    // writeback register hasnt taken the prev value so stall
    if(cpu->decode_register.valid) return;
    if(!cpu->fetch_register.instruction_valid) return; // invalid instruction, do nothing


    uint32_t instruction = cpu->fetch_register.instruction;

    cpu->decode_register.opcode = (instruction >> 26) & 0X3F;
    cpu->decode_register.rC = (instruction >> 21) & 0x1F;  // destination
    cpu->decode_register.rA = (instruction >> 16) & 0x1F;  // source
    cpu->decode_register.rB = (instruction >> 11) & 0x1F;  // source, shares immediate bits
    cpu->decode_register.immediate_value = instruction & 0xFFFF;

    cpu->decode_register.valid = true;
    cpu->fetch_register.instruction_valid = false;

    cpu->decode_register.reg_file = (cpu->decode_register.opcode >= FADD && cpu->decode_register.opcode <= UITF);




}



void execute_stage(CPU* cpu){
    // writeback stage hasnt finished
    if(cpu->write_back_register.valid) return;
    if(!cpu->decode_register.valid) return; //invalid instruction, do nothing


    DECODE_REGISTER* d_reg = &cpu->decode_register;
    if(!cpu->execute_waiting){
        switch(d_reg->opcode){
            case ADD:
            case SUB:
            case AND:
            case OR:
            case XOR:
            case MUL:
            case DIV:
            case RSH:
            case LSH:
            case ADI:
            case SBI:
                start_ALU(&cpu->alu_unit, d_reg->opcode,d_reg->rA,d_reg->rB,d_reg->rC);
                break;
            case IN:
            case OUT:
            case IOST:
                start_IO(io, instruction, rD, rS, reg_file)
                break;










        }




    }














}


