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

#include "drv_led.h"
#include <stdio.h>



/**
  ******************************************************************************
  * @brief  led初始化
  * @param  None.
  * @retval None.
  ******************************************************************************/
void drv_led_init(void)
{
	LED1_CTRL_ON();
	LED2_CTRL_ON();
	LED3_CTRL_ON();
	LED4_CTRL_ON();
}

/**
  ******************************************************************************
  * @brief  led控制
  * @param  num：LED编号
  * @param  status：LED状态
  * @retval None.
  ******************************************************************************/
void drv_led_ctrl(led_num_e num, uint8_t status)
{
	switch(num)
	{
		case LED1:
			switch(status)
			{
				case LED_ON:
					LED1_CTRL_ON();
				break;
				case LED_OFF:
					LED1_CTRL_OFF();
				break;
			}
		break;
		case LED2:
			switch(status)
			{
				case LED_ON:
					LED2_CTRL_ON();
				break;
				case LED_OFF:
					LED2_CTRL_OFF();
				break;
			}
		break;
		case LED3:
			switch(status)
			{
				case LED_ON:
					LED3_CTRL_ON();
				break;
				case LED_OFF:
					LED3_CTRL_OFF();
				break;
			}
		break;
		case LED4:
			switch(status)
			{
				case LED_ON:
					LED4_CTRL_ON();
				break;
				case LED_OFF:
					LED4_CTRL_OFF();
				break;
			}
		break;
	}
}