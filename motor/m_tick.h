/*
*********************************************************************************************************
*
*	模块名称 :中断计时模块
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
#ifndef __M_TICK_H__
#define __M_TICK_H__


#include "hal_data.h"

typedef struct
{
	volatile uint16_t boot_charge_time;
	volatile uint16_t spd_time;
	volatile uint16_t spd_pid_cycle_time;		//速度环执行周期时间
	volatile uint16_t phase_current_offset_time;	//相电流偏移采样时间
}m_tick_unit_t;

extern m_tick_unit_t m_tick_unit;

void m_tick(void);

#endif
