#include <stdio.h>
#include <stdint.h>
#include "cache_controller.h"













void CACHE_tick(CACHE_CONTROLLER* c_controller, Register data, bool mem_ready){
    if(!c_controller->busy) return;

    execute_CACHE(
        c_controller,
        data,
        mem_ready
    );






}







void start_CACHE(CACHE_CONTROLLER* c_controller, uint32_t address, bool is_write, bool is_instruction, Register write_data){
    if(c_controller->busy) return;


    //config the cache controller
    c_controller->busy = true;
    c_controller->done = false;
    c_controller->address = address;
    c_controller->is_write = is_write;
    c_controller->is_instruction = is_instruction;
    c_controller->write_data = write_data; // will be ignored when reading


    c_controller->mem_read = false;
    c_controller->mem_write = false;
}



void execute_CACHE(CACHE_CONTROLLER* c_controller, Register data, bool mem_ready){
    uint32_t address = c_controller->address;
    uint8_t slot = address % 128;
    uint32_t tag = address / 128;


    if(!c_controller->is_instruction){
        //writing data to ram logic


        if(c_controller->is_write){




            if(!c_controller->mem_write){

                c_controller->mem_write = true;
            }
            else if(mem_ready){
                //ram is updated?
                // check if cache has the same address
                if(tag == c_controller->data_tags[slot] && c_controller->data_valid[slot]){
                    // if it does udpate cache as well?
                    c_controller->data_cache[slot] = c_controller->write_data;


                }

                c_controller->mem_write = false;
                c_controller->busy = false;
                c_controller->done = true;



            }






        }
        else{ // read request

            //hit
            if(tag == c_controller->data_tags[slot] && c_controller->data_valid[slot]){

                //copy data into the read register for cpu

                c_controller->read_data = c_controller->data_cache[slot];

                c_controller->busy = false;
                c_controller->done = true;


            }
            //miss
            else{
                //request from ram

                if(!c_controller->mem_read){
                    c_controller->mem_read = true;



                }
                else if(mem_ready){
                    c_controller->data_cache[slot] = data;
                    c_controller->data_tags[slot] = tag;
                    c_controller->data_valid[slot] = true;
                    //put it on the read buffer for cpu


                    c_controller->read_data = data;

                    c_controller->mem_read = false;
                    c_controller->busy = false;
                    c_controller->done = true;



                }



            }







        }









    }

    // instruction data
    else{

        // hit
        if(c_controller->instruction_tags[slot] == tag && c_controller->instruction_valid[slot]){
            c_controller->read_data = c_controller->instruction_cache[slot];
            c_controller->busy = false;
            c_controller->done = true;

        }

        //miss
        else{
            if(!c_controller->mem_read){
                c_controller->mem_read = true; //raise read flag
            }
            //when rom answered
            else if(mem_ready){
                //put it in cache

                c_controller->instruction_cache[slot] = data;
                c_controller->instruction_tags[slot] = tag;
                c_controller->instruction_valid[slot] = true;




                // expose the value for the cpu
                c_controller->read_data = data;
                c_controller->mem_read = false;
                c_controller->busy = false;
                c_controller->done = true;


            }



        }
















    }






}
