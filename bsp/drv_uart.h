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
#ifndef __DRV_UART_H__
#define __DRV_UART_H__

#include "hal_data.h"


//#define RS485_COM_SEND_ENABLE() R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_02, BSP_IO_LEVEL_HIGH) //RS485端口发送使能                
//#define RS485_COM_RECV_ENABLE() R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_02, BSP_IO_LEVEL_LOW)  //RS485端口接收使能      

typedef enum
{
	DEBUG_COM = 0,			//仿真调试端口
	HOST_COMPUTER_COM,      //上位机端口
//	RS485_COM,      		//RS485端口
}uart_com_e;


void drv_uart_init(void);
void drv_uart_send_data(uart_com_e com, uint8_t *data, uint32_t len);




#endif
