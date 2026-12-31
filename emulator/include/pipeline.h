#ifndef PIPELINE_H
#define PIPELINE_H
#include <stdint.h>
#include <stdbool.h>
typedef struct{
    bool instruction_valid;
    uint32_t address;
    uint32_t instruction;
    bool predicted_taken;

} FETCH_REGISTER;

typedef struct{
    bool valid;
    uint8_t rA;
    uint8_t rB;
    uint8_t rC;
    uint16_t immediate_value;
    uint8_t opcode;


    //for branch prediction
    bool predicted_taken;
    uint32_t address;


    bool reg_file; // false is A, b is true (fALU)


} DECODE_REGISTER;


typedef struct{
    bool valid;
    uint8_t rD;
    uint16_t result;
    bool reg_file; // false is A, b is true (FALI)


} WRITE_BACK_REGISTER;

#endif
