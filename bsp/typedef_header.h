#ifndef __TYPEDEF_HEADER_H__
#define __TYPEDEF_HEADER_H__


#include "hal_data.h"

#define LPF_CALC(Xin, Yout) 	((Yout>>1)+(Yout>>2)+(Xin>>2))   	//Xn:in; Yn:out

typedef union
{
    uint32_t u32;
    struct
    {
        uint16_t low;
        uint16_t high;
    }words;
}union_u32;

typedef union
{
    int32_t s32;
    struct
    {
        int16_t low;
        int16_t high;
    }words;
}union_s32;




#endif
	