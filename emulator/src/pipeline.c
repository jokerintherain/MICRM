#include <stdio.h>
#include "cpu.h"
#include "cache_controller.h"





void jump_to(CPU* cpu, uint32_t address){
    cpu->program_counter = address;


    //flush the fetch stage
    cpu->fetch_waiting = false;
    cpu->fetch_register.instruction_valid = false;
    cpu->fetch_second_half = false;



}


void cpu_tick(CPU* cpu){

    // 4 stage pipeline
    write_back_stage(cpu);
    execute_stage(cpu);
    decode_stage(cpu);
    fetch_stage(cpu);





    //tick each unit

    ALU_tick(cpu,&cpu->alu_unit);
    FALU_tick(cpu,&cpu->falu_unit);
    IO_tick(cpu,&cpu->io_unit);

    //if theres a read or write request from cache start
    if((cpu->c_controller.mem_read || cpu->c_controller.mem_write) && !cpu->mem_waiting){
        uint32_t address = cpu->c_controller.address;


        if(address < ROM_SIZE){
            start_ROM(
                &cpu->rom_unit,
                address
            );


        }
        else{
            start_RAM(
                &cpu->ram_unit,
                address - ROM_SIZE,
                cpu->c_controller.mem_write, // write flag
                cpu->c_controller.write_data.u
            );


        }

        cpu->mem_waiting = true;



    }


    ROM_tick(&cpu->rom_unit);
    RAM_tick(&cpu->ram_unit);
    Register mem_data = {0}; // initialize to zero
    bool mem_ready = 0;


    if(cpu->mem_waiting){
        if(cpu->c_controller.address < ROM_SIZE){

            // store the values coming from rom
            mem_data.u = cpu->rom_unit.data_output;
            mem_ready = cpu->rom_unit.done;


        }
        else{
            //store the values coming from ram
            mem_data.u = cpu->ram_unit.data_output;
            mem_ready = cpu->ram_unit.done;







            }
    //cahce is configured now tick
    }



    CACHE_tick(&cpu->c_controller,mem_data,mem_ready);
    if(mem_ready) cpu->mem_waiting = false; // set the flag to false










}



void fetch_stage(CPU* cpu){


    // do nothing, decode register hasnt taken the previous instruction
    if(cpu->fetch_register.instruction_valid) return;







    else{

        if(!cpu->fetch_waiting){
            //wait for cache to be done
            if(cpu->c_controller.busy) return;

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
                //special handling for JMP AND JMF

                if((instruction >> 26) == JMP){





                    // must do the update program counter and flush the fetch stage
                    uint32_t jump_address = instruction & 0x03FFFFFF;   // everything below the opcode

                    //upadte program counter
                    cpu->program_counter = jump_address;






                }
                else if((instruction >> 26) == BRH){

                    //branch predictor is initialized to 8
                    if(cpu->branch_counter >= 8){
                        // branch will be taken
                        uint32_t jump_address = (((instruction >> 21) & 0x1F) << 16) | (instruction & 0xFFFF);
                        cpu->fetch_register.predicted_taken = true;
                        cpu->program_counter = jump_address;
                    }
                    else{
                        //not taken
                        cpu->fetch_register.predicted_taken = false;
                    }
                }




            }












        }

    }


}





void decode_stage(CPU* cpu){


    // writeback register hasnt taken the prev value so stall
    if(cpu->decode_register.valid) return;
    if(!cpu->fetch_register.instruction_valid) return; // invalid instruction, do nothing


    uint32_t instruction = cpu->fetch_register.instruction;




    // for branch prediction

    cpu->decode_register.predicted_taken = cpu->fetch_register.predicted_taken;
    cpu->decode_register.address = cpu->fetch_register.address;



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
                start_IO(&cpu->io_unit, d_reg->opcode, d_reg->rC,d_reg->rA,d_reg->reg_file);
                break;
            case FADD:
            case FSUB:
            case FMUL:
            case FDIV:
            case FLSH:
            case FRSH:
            case FADI:
            case FSBI:
            case FTI:
            case ITF:
            case FTUI:
            case UITF:
                start_FALU(&cpu->falu_unit, d_reg->opcode, d_reg->rA, d_reg->rB, d_reg->rC);
                break;
            case JMP:
                break; // fetch already did the jump

            case BRH:{
                //rC is used to complete the rom address
                uint32_t jump_address = ((uint32_t)d_reg->rC << 16) | d_reg->immediate_value;
                uint8_t rA = d_reg->rA;
                uint16_t flag_register = cpu->alu_flag_register;
                bool taken = false;
                /*
                 * 0 = alu zero flag
                 * 1 = alu carry flag
                 * 2 = alu negative flag
                 * 3 = alu overflow
                 * 4 = alu division by zeor
                 * 5 = falu zero
                 * 6 = falu negative
                 * 7 = falu overflow
                 * 8 = falu underflow
                 * 9 = falu divison by zero
                 * 10 = falu invalid floating operation
                 * 11 = falu inexact floating
                 * 12 = falu carry */
                if(rA == ALU_Z && (flag_register & ALU_FLAG_Z)) taken = true;
                else if(rA == ALU_C && (flag_register & ALU_FLAG_C)) taken = true;
                else if(rA == ALU_NE && (flag_register & ALU_FLAG_NE)) taken = true;
                else if(rA == ALU_V && (flag_register & ALU_FLAG_V)) taken = true;
                else if(rA == ALU_DZ && (flag_register & ALU_FLAG_DZ)) taken = true;
                else if(rA == FALU_Z && (flag_register & FALU_FLAG_Z)) taken = true;
                else if(rA == FALU_NE && (flag_register & FALU_FLAG_NE)) taken = true;
                else if(rA == FALU_OV && (flag_register & FALU_FLAG_OF)) taken = true;
                else if(rA == FALU_UF && (flag_register & FALU_FLAG_UF)) taken = true;
                else if(rA == FALU_DZ && (flag_register & FALU_FLAG_DZ)) taken = true;
                else if(rA == FALU_IV && (flag_register & FALU_FLAG_IV)) taken = true;
                else if(rA == FALU_NX && (flag_register & FALU_FLAG_NX)) taken = true;
                else if(rA == FALU_C && (flag_register & FALU_FLAG_C)) taken = true;

                // update the 4 bit counter, stops at 0 and 15
                if(taken && cpu->branch_counter < 15) cpu->branch_counter++;
                else if(!taken && cpu->branch_counter > 0) cpu->branch_counter--;

                // wrong guess = flush and go to the right address
                if(taken != d_reg->predicted_taken){
                    if(taken) jump_to(cpu, jump_address);
                    else jump_to(cpu, d_reg->address + 2);
                }
                break;
            }
            // jump function
            case JMF:{
                uint32_t jump_address = (d_reg->rB << 24) | (d_reg->rC << 16) | d_reg->immediate_value;
                Register upper_address.u = (cpu->program_counter >> 16);
                Register lower_address.u = (cpu->program_counter);
                void start_CACHE(CACHE_CONTROLLER* c_controller, uint32_t address, bool is_write, bool is_instruction, Register write_data);

                // push address tp stack first
                start_CACHE(&cpu->cache_controller, cpu->stack_pointer,1,0,upper_address);
                start_CACHE(&cpu->cache_controller, cpu->stack_pointer,1,0,lower_address);


                //increment stack by 2
                cpu->stack_pointer += 2;


                //jump to address
                cpu->program_counter = jump_address;
                break;
            }
            case PSH:{
                uint16_t upper_address = (d_reg->rB << 24) | (d_reg->rC << 16);
                uint16_t lower_address = d_reg->immediate_value;
                void start_CACHE(CACHE_CONTROLLER* c_controller, uint32_t address, bool is_write, bool is_instruction, Register write_data);

                // push address tp stack first
                start_CACHE(&cpu->cache_controller, cpu->stack_pointer,1,0,upper_address);
                start_CACHE(&cpu->cache_controller, cpu->stack_pointer,1,0,lower_address);

                //increment stack by 2
                cpu->stack_pointer += 2;
                break;

            }
            case PSHI:{
                //register address is in rA
                Register data.u = cpu->register_file_A[d_reg->rA].u;


                //push to stack
                start_CACHE(&cpu->cache_controller, cpu->stack_pointer,1,0,data);

                //increment stack by 1
                cpu->stack_pointer++;

                break;

            }
            case PSHF:{
                Register data.f = cpu->register_file_B[d_reg->rA].f;

                //push to stack

                start_CACHE(&cpu->cache_controller, cpu->stack_pointer,1,0,data);


                //increment stack by 1
                cpu->stack_pointer++;

                break;
            }

            case PULI:{
                Register data;
                //send request to cache
                start_CACHE(&cpu->cache_controller, cpu->stack_pointer,0,0,data);
                data.u = cpu->cache_controller.read_result.u;

                //put into the register

                cpu->register_file_A[d_reg->rA].u = data.u;


                //decrement stack
                cpu->stack_pointer--;

                break;

            }
            case PULF:{
                Register data;
                //send request to cache
                start_CACHE(&cpu->cache_controller, cpu->stack_pointer,0,0,data);
                data.f = cpu->cache_controller.read_result.f;

                //put into the register

                cpu->register_file_B[d_reg->rA].f = data.f;




                //decrement stack
                cpu->stack_pointer--;

                break;

            }
            case RET:{
                Register data;
                uint16_t ret_upper_address;
                uint16_t ret_lower_address;

                //send request for cache lower address
                start_CACHE(&cpu->cache_controller, cpu->stack_pointer,0,0,data);
                ret_lower_address = cpu->cache_controller.read_data.u;

                //decremetn stack

                cpu->stack_pointer--;

                //send request for cache upper address
                start_CACHE(&cpu->cache_controller, cpu->stack_pointer,0,0,data);
                ret_upper_address = cpu->cache_controller.read_data.u;


                uint32_t address = (ret_upper_address << 16) | ret_lower_address;

                //decremetn stack again
                cpu->stack_pointer--;


                //update program counter
                cpu->program_counter = address;


                break;



            }


        }

        cpu->execute_waiting = true;


    }
    else{
        bool finished = false;
        bool has_result = true; // something for writeback?
        uint16_t result = 0;
        if(d_reg->opcode <= SBI){
            finished = cpu->alu_unit.done;
            result = cpu->alu_unit.result_buff;

            // divide by zero leaves the destination unchanged
            if(d_reg->opcode == DIV && cpu->register_file_A[d_reg->rB].u == 0)
                has_result = false;
        }
        else if(d_reg->opcode <= UITF){
            finished = cpu->falu_unit.done;
            result = cpu->falu_unit.result_buff;
        }
        else if(d_reg->opcode == IN || d_reg->opcode == OUT || d_reg->opcode == IOST){
            finished = cpu->io_unit.done;
            result = cpu->io_unit.result_buff;

            if(d_reg->opcode == OUT)
                has_result = false;
        }
        else{
            // not handled yet, skip it so the pipeline doesn't hang
            finished = true;
            has_result = false;
        }

        if(finished){
            if(has_result){
                cpu->write_back_register.valid = true;
                cpu->write_back_register.rD = d_reg->rC; // destination
                cpu->write_back_register.reg_file = d_reg->reg_file;
                cpu->write_back_register.result = result;
            }

            d_reg->valid = false;          // decode can send the next one
            cpu->execute_waiting = false;
        }
    }


}




void write_back_stage(CPU* cpu){
    // hasnt finished
    if(!cpu->write_back_register.valid) return;


    WRITE_BACK_REGISTER* wb_reg = &cpu->write_back_register;

    // reg file A
    if(!wb_reg->reg_file){
        cpu->register_file_A[wb_reg->rD].u = wb_reg->result;




    }
    else{

        cpu->register_file_B[wb_reg->rD].u = wb_reg->result;

    }


    //empty the write back reg
    wb_reg->valid = false;
    wb_reg->rD = 0;
    wb_reg->result = 0;
    wb_reg->reg_file = 0;

}

