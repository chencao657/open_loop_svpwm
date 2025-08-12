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

#include "drv_pwm_cb.h"
#include <stdio.h>



//#define OVER_UNDER_IRQ_TEST_IO 

#ifdef OVER_UNDER_IRQ_TEST_IO
	static bool sign1;
	static bool sign2;
#endif
/**
  ******************************************************************************
  * @brief  pwm回调函数：fsp工具配置
  * @param  p_args：回调参数接口
  * @retval None.
  ******************************************************************************/
void timer_over_under_flow_callback(timer_callback_args_t * p_args)
{
	switch(p_args->event)
	{
		case TIMER_EVENT_CREST://三角波波峰中断
			#ifdef OVER_UNDER_IRQ_TEST_IO			
				sign1 = !sign1;
				if(sign1)
				{
					R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_12, BSP_IO_LEVEL_HIGH);//TEST1_IO
				}
				else
				{
					R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_12, BSP_IO_LEVEL_LOW);//TEST1_IO 
				}
			#endif	
		break;
		case TIMER_EVENT_TROUGH://三角波波谷中断 
			#ifdef OVER_UNDER_IRQ_TEST_IO	
				sign2 = !sign2;//IO翻转监测触发点
				if(sign2)
				{
					R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_13, BSP_IO_LEVEL_HIGH);//TEST2_IO 
				}
				else
				{
					R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_13, BSP_IO_LEVEL_LOW);//TEST2_IO 
				}
			#endif	
		break;
		default:
		break;
	}
}