#ifndef REGISTER_FILE_H
#define REGISTER_FILE_H

#include <stdint.h>

typedef union{

    uint16_t u;
    int16_t s;
    _Float16 f;

} Register;




#endif
