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
#include "drv_dac.h"
#include <stdio.h>

/**
  ******************************************************************************
  * @brief  dac初始化
  * @param  None.
  * @retval None.
  ******************************************************************************/
void drv_dac_init(void)
{
	R_DAC_Open(&g_dac0_ctrl, &g_dac0_cfg);
	R_DAC_Open(&g_dac1_ctrl, &g_dac1_cfg);
	R_DAC_Open(&g_dac2_ctrl, &g_dac2_cfg);
	R_DAC_Open(&g_dac3_ctrl, &g_dac3_cfg);
	
	R_DAC_Start(&g_dac0_ctrl);
	R_DAC_Start(&g_dac1_ctrl);
	R_DAC_Start(&g_dac2_ctrl);
	R_DAC_Start(&g_dac3_ctrl);
}
