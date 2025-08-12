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
#ifndef __DRV_SYSTICK_H__
#define __DRV_SYSTICK_H__


#include "hal_data.h"

void drv_systick_init(void);
uint32_t drv_systick_time_get(void);
void drv_delay_ms(uint32_t time);




#endif
	