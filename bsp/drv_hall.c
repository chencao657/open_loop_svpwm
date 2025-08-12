#include "drv_hall.h"
#include <stdio.h>


/**
  ******************************************************************************
  * @brief  hall初始化
  * @param  None.
  * @retval None.
  ******************************************************************************/
void drv_hall_init(void)
{
	/*1us周期计数：不产生中断*/
	R_GPT_Open(&g_timer3_ctrl, &g_timer3_cfg);
	R_GPT_Start(&g_timer3_ctrl);
	
	/*hall u相输入捕获*/
	R_GPT_Open(&g_timer4_ctrl, &g_timer4_cfg);
	R_GPT_Enable(&g_timer4_ctrl);	//enable input capture function
	R_GPT_Start(&g_timer4_ctrl);
	/*hall v相 w相输入捕获*/
	R_GPT_Open(&g_timer5_ctrl, &g_timer5_cfg);
	R_GPT_Enable(&g_timer5_ctrl);	//enable input capture function
	R_GPT_Start(&g_timer5_ctrl);
}