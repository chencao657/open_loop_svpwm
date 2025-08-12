/*
*********************************************************************************************************
*
*	模块名称 :三角函数计算模块
*	文件名称 : 
*	版    本 : V1.0
*	说    明 : 
*						
*	修改记录 :
*		版本号     日期        作者      
*		V1.0    2025-05-14  shisanxiang1
*
**********************************
***********************************************************************
*/
#ifndef __MATH_TRIGON_H__
#define __MATH_TRIGON_H__

#include "hal_data.h"
#include "typedef_header.h"


typedef struct 
{
	int16_t q15_sin;
	int16_t q15_cos;

}math_unit_t;


extern math_unit_t math_unit;
void math_sin_cos_calculate(uint16_t theta);

#endif
