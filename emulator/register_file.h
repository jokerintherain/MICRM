#ifndef REGISTER_FILE_H
#define REGISTER_FILE_H

#include <stdint.h>

typedef union{
    uint32_t i; // instrucion type
    uint16_t u;
    int16_t s;
    _Float16 f;

} Register;




#endif
