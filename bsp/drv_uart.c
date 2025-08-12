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

#include "drv_uart.h"
#include <stdio.h>
//#include "drv_systick.h"

/**
  ******************************************************************************
  * @brief  uart初始化
  * @param  None.
  * @retval None.
  ******************************************************************************/
void drv_uart_init(void)
{
	fsp_err_t ret_err = FSP_SUCCESS;
	ret_err = R_SCI_B_UART_Open(&g_uart0_ctrl, &g_uart0_cfg);   //debug uart  	115200
	assert(FSP_SUCCESS == ret_err);
	
	ret_err = R_SCI_B_UART_Open(&g_uart1_ctrl, &g_uart1_cfg); 	//pc uart		115200
	assert(FSP_SUCCESS == ret_err);
	
//	ret_err = R_SCI_B_UART_Open(&g_uart3_ctrl, &g_uart3_cfg);	//rs485			115200
//	assert(FSP_SUCCESS == ret_err);
	
//	RS485_COM_RECV_ENABLE();	//接收使能
}

/**
  ******************************************************************************
  * @brief  UART阻塞方式发送不定长数据
  * @param  com :端口号
  * @param  data:发送数据指针
  * @param  len :发送数据长度
  * @retval None.
  ******************************************************************************/
void drv_uart_send_data(uart_com_e com, uint8_t *data, uint32_t len)
{	
	switch(com)
	{
		case DEBUG_COM:
			R_SCI_B_UART_Write(&g_uart0_ctrl, data, len);
			FSP_HARDWARE_REGISTER_WAIT(g_uart0_ctrl.p_reg->CSR_b.TEND, 1U);
		break;
		case HOST_COMPUTER_COM:
			R_SCI_B_UART_Write(&g_uart1_ctrl, data, len);
			FSP_HARDWARE_REGISTER_WAIT(g_uart1_ctrl.p_reg->CSR_b.TEND, 1U);
		break;
//		case RS485_COM:
//			RS485_COM_SEND_ENABLE();     //发送使能
//			R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
//			R_SCI_B_UART_Write(&g_uart3_ctrl, data, len);
//			FSP_HARDWARE_REGISTER_WAIT(g_uart3_ctrl.p_reg->CSR_b.TEND, 1U);
//			R_BSP_SoftwareDelay(1, BSP_DELAY_UNITS_MILLISECONDS);
//			RS485_COM_RECV_ENABLE();	 //接收使能
		break;
	}
}

int fputc(int ch, FILE *f)
{
	(void)f;
	R_SCI_B_UART_Write(&g_uart0_ctrl, (uint8_t *)&ch, 1);
	FSP_HARDWARE_REGISTER_WAIT(g_uart0_ctrl.p_reg->CSR_b.TEND, 1U);
	return ch;
}