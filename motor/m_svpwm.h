/*
*********************************************************************************************************
*
*	模块名称 :
*	文件名称 : 
*	版    本 : V1.0
*	说    明 : 
*						
*	修改记录 :
*		版本号     日期        作者      
*		V1.0    2025-05-14  shisanxiang1
*
*********************************************************************************************************
*/
#ifndef __M__SVPWM_H__
#define __M__SVPWM_H__


#include "hal_data.h"


typedef struct
{
	uint16_t Angle;			  //Q16 0.16     Us对应的θ角度	
	uint16_t q16_m_value; 	  //Q16 0.16     系数M值
}m_us_unit_t;

typedef struct
{
	uint16_t sector;		//扇区编号
	
	uint16_t u_duty_value;	//电机U相占空比
    uint16_t v_duty_value;	//电机V相占空比
    uint16_t w_duty_value;	//电机W相占空比
	
	int16_t q15_ux; 		//Q15 1.15
	int16_t q15_uy; 		//Q15 1.15
	int16_t q15_uz; 		//Q15 1.15
	
	int16_t q15_ta;			//Q15 1.15
	int16_t q15_tb;			//Q15 1.15
	
	uint16_t q16_ta_out; 	//Q16 0.16
	uint16_t q16_tb_out; 	//Q16 0.16
	uint16_t q16_tc_out; 	//Q16 0.16
}m_svpwm_unit_t;

extern m_us_unit_t m_us_unit;
extern m_svpwm_unit_t m_svpwm_unit;

void m_us_sector_calculate(uint16_t theta);
void m_ux_uy_uz_calculate(void);
void m_ta_tb_tc_calculate(int16_t Sa, int16_t Sb, uint16_t us_m);
void m_svpwm_duty_calculate(uint16_t us_m);
void m_svpwm_generate(uint16_t us_m, uint16_t us_angle);
	


#endif
