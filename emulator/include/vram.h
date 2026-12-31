#ifndef VRAM_H
#define VRAM_H
#define BUFFER_NUM 2
#define Y_PIXEL_NUM 240
#define X_PIXEL_NUM 320
#include <stdint.h>

typedef struct{
    uint8_t frame_A[2][Y_PIXEL_NUM][X_PIXEL_NUM];



} VRAM;


#endif
