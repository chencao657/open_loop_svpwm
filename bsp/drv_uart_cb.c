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

#include "drv_uart_cb.h"
#include <stdio.h>
#include "drv_uart.h"

/**
  ******************************************************************************
  * @brief  uart回调函数：fsp工具配置
  * @param  p_args：回调参数接口
  * @retval None.
  ******************************************************************************/
void uart0_callback(uart_callback_args_t * p_args)
{
	uint8_t data = 0;
	
	switch (p_args->event)
	{
		case UART_EVENT_RX_CHAR:  //rx data 
			data = (uint8_t)p_args->data;
//			drv_factory_cmd_analyse(data);
			drv_uart_send_data(DEBUG_COM, &data, 1);
		break;
		
		case UART_EVENT_TX_COMPLETE://tx end
		break;
		
		default:
		break;
	}
}

/**
  ******************************************************************************
  * @brief  uart回调函数：fsp工具配置
  * @param  p_args：回调参数接口
  * @retval None.
  ******************************************************************************/
void uart1_callback(uart_callback_args_t * p_args)
{
	uint8_t data = 0;
	
	switch (p_args->event)
	{
		case UART_EVENT_RX_CHAR:  //rx data 
			data = (uint8_t)p_args->data;
			drv_uart_send_data(HOST_COMPUTER_COM, &data, 1);
		break;
		
		case UART_EVENT_TX_COMPLETE://tx end
		break;
		
		default:
		break;
	}
}