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
#ifndef __DRV_UART_CB_H__
#define __DRV_UART_CB_H__

#include "hal_data.h"

typedef struct
{
	uint8_t can_sign;
	uint8_t rs485_sign;
	uint8_t pc_com_sign;
	uint8_t current_sign;
	uint8_t voltage_sign;
	uint8_t overflow_sign;
	uint8_t temperatur_sign;
	
	uint8_t rs485_recv_buf[64];
	uint32_t findex;
	
}factory_func_check_t;

extern factory_func_check_t factory_func_check;

void drv_factory_rs485_recv_test(void);




#endif
