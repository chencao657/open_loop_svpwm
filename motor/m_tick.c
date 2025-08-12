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
#include "m_tick.h"
#include <stdio.h>

m_tick_unit_t m_tick_unit;

/**
  ******************************************************************************
  * @brief  motor ctrl tick
  * @param  None.
  * @retval None.
  ******************************************************************************/
void m_tick(void)
{
	if(m_tick_unit.boot_charge_time != 0) 	m_tick_unit.boot_charge_time--;
	if(m_tick_unit.spd_time != 0) 			m_tick_unit.spd_time--;
	if(m_tick_unit.phase_current_offset_time != 0) 	m_tick_unit.phase_current_offset_time--;
//	if(m_tick_unit.spd_pid_cycle_time != 0)			m_tick_unit.spd_pid_cycle_time--;
	
}