#include "falu.h"
#include "cpu.h"
#include <math.h>

// turn a number into raw half precision bits
static uint16_t float_bits(double value) {
    Register out;
    out.f = (_Float16)value;
    return out.u;
}

void FALU_tick(CPU *cpu, ALU *falu_unit) {

    if (!falu_unit->busy)
        return;

    falu_unit->remaining_cycles--;

    if (falu_unit->remaining_cycles == 0) {
        execute_FALU(cpu, falu_unit->instruction, falu_unit->rA, falu_unit->rB,
                     falu_unit->rC, falu_unit);

        falu_unit->busy = false;
        falu_unit->done = true;
    }
}

void start_FALU(ALU *falu_unit, INSTRUCTIONS instruction, uint8_t rA,
                uint8_t rB, uint8_t rC) {

    if (falu_unit->busy)
        return;
    // exit if instruction is scheduled already

    // configure alu unit
    falu_unit->busy = true;
    falu_unit->done = false;
    falu_unit->instruction = instruction;
    falu_unit->rA = rA;
    falu_unit->rB = rB;
    falu_unit->rC = rC;

    switch (instruction) {
    case FADD:
    case FSUB:
        falu_unit->remaining_cycles = 3;
        break;

    case FTI:
    case ITF:
    case FTUI:
    case UITF:
    case FRSH:
    case FLSH:
        falu_unit->remaining_cycles = 2;
        break;

    case FMUL:
    case FDIV:
        falu_unit->remaining_cycles = 10;
        break;

    default:
        falu_unit->remaining_cycles = 0;
        falu_unit->busy = false;
        falu_unit->done = true;
    }
}

void execute_FALU(CPU *cpu, INSTRUCTIONS instruction, uint8_t rA, uint8_t rB,
                  uint8_t rC, ALU *falu_unit) {
    double result;

    // if nothing gets written, rC keeps its old value
    falu_unit->result_buff = cpu->register_file_B[rC].u;

    switch (instruction) {

    case FADD:
        result = (_Float32)cpu->register_file_B[rA].f +
                 (_Float32)cpu->register_file_B[rB].f;
        falu_unit->result_buff = float_bits(result);
        update_falu_flag(cpu, result);
        break;

    case FSUB:
        result = (_Float32)cpu->register_file_B[rA].f -
                 (_Float32)cpu->register_file_B[rB].f;
        falu_unit->result_buff = float_bits(result);
        update_falu_flag(cpu, result);
        break;

    case FMUL:
        result = (_Float32)cpu->register_file_B[rA].f *
                 (_Float32)cpu->register_file_B[rB].f;
        falu_unit->result_buff = float_bits(result);
        update_falu_flag(cpu, result);
        break;

    case FDIV:
        if (cpu->register_file_B[rB].f == 0.0f &&
            cpu->register_file_B[rA].f != 0.0f &&
            isfinite(cpu->register_file_B[rA].f))
            cpu->alu_flag_register |= FALU_FLAG_DZ;
        else
            cpu->alu_flag_register &= ~FALU_FLAG_DZ;

        result = (double)cpu->register_file_B[rA].f /
                 (double)cpu->register_file_B[rB].f;
        falu_unit->result_buff = float_bits(result);
        update_falu_flag(cpu, result);
        break;

    case FRSH:
        result = (_Float32)cpu->register_file_B[rA].f / 2.0f;
        falu_unit->result_buff = float_bits(result);
        update_falu_flag(cpu, result);
        break;

    case FLSH:
        result = (_Float32)cpu->register_file_B[rA].f * 2.0f;
        falu_unit->result_buff = float_bits(result);
        update_falu_flag(cpu, result);
        break;

    case FTI:
        result = (double)cpu->register_file_B[rA].f;
        falu_unit->result_buff = (uint16_t)(int16_t)result;
        break;

    case ITF:
        result = (double)cpu->register_file_B[rA].s;
        falu_unit->result_buff = float_bits(result);
        break;

    case FTUI:
        result = (double)cpu->register_file_B[rA].f;

        if (!isfinite(result) || trunc(result) < 0 ||
            trunc(result) > UINT16_MAX) {

            cpu->alu_flag_register |= FALU_FLAG_IV;
            break;
        }

        cpu->alu_flag_register &= ~FALU_FLAG_IV;
        falu_unit->result_buff = (uint16_t)result;
        break;

    case UITF:
        result = (double)cpu->register_file_B[rA].u;
        falu_unit->result_buff = float_bits(result);
        break;

    default:
        break;
    }
}

void update_falu_flag(CPU *cpu, double result) {
    _Float32 conv_result = (_Float16)result;

    // zero flags
    if (conv_result == 0.0f)
        cpu->alu_flag_register |= FALU_FLAG_Z; // zero flag
    else
        cpu->alu_flag_register &= ~FALU_FLAG_Z; // set zero flag to 0

    // carry flags
    if (result > 0xFFFF)
        cpu->alu_flag_register |= FALU_FLAG_C; // carry flag set to 1
    else
        cpu->alu_flag_register &= ~FALU_FLAG_C; // carry flag  set to 0

    // check if its negative
    if (conv_result < 0.0f)
        cpu->alu_flag_register |= FALU_FLAG_NE; // negative flag
    else
        cpu->alu_flag_register &= ~FALU_FLAG_NE; // negative flag

    // floating overflow
    if (isfinite(result) && isinf(conv_result))
        cpu->alu_flag_register |= FALU_FLAG_OF;
    else
        cpu->alu_flag_register &= ~FALU_FLAG_OF;

    // floating underflow
    if (isfinite(result) && fabs(conv_result) < 0x1p-14 &&
        result != (double)conv_result)
        cpu->alu_flag_register |= FALU_FLAG_UF;
    else
        cpu->alu_flag_register &= ~FALU_FLAG_UF;

    // inexact floating-point
    if (isfinite(result) && result != (double)conv_result)
        cpu->alu_flag_register |= FALU_FLAG_NX;
    else
        cpu->alu_flag_register &= ~FALU_FLAG_NX;
}
