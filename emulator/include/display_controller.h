#ifndef DISPLAY_CONTROLLER_H
#define DISPLAY_CONTROLLER_H
#include <stdint.h>
#include <stdbool.h>


typedef struct{
    bool frame; // 0 = frame_A, 1 = frame_B

    uint16_t x_counter;
    uint16_t y_counter;



} DISPLAY_CONTROLLER;
