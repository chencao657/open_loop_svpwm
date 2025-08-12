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

#include "drv_key.h"
#include <stdio.h>
#include "drv_systick.h"

#define FILTER_KEEP_TIME   (10)

key_parameter_t key_st_sp_parameter;
key_parameter_t key_cw_ccw_parameter;


/**
  ******************************************************************************
  * @brief  key初始化:空函数
  * @param  None.
  * @retval None.
  ******************************************************************************/
void drv_key_init(void)
{
	
}

/**
  ******************************************************************************
  * @brief  按键扫描
  * @param  None.
  * @retval None.
  ******************************************************************************/
void drv_key_scan(void)
{
	uint8_t key_val = 0;
	bsp_io_level_t start_stop_value;
	bsp_io_level_t cw_ccw_value;
	//PC6 CW/CCW KEY      BSP_IO_PORT_12_PIN_06
	//PC7 START/STOP KEY  BSP_IO_PORT_12_PIN_07
	
	/*第1步：start/stop按键检测，判断是否按下*/
	R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_12_PIN_07, &start_stop_value);
	key_val = (uint8_t)start_stop_value;
	if((key_val == KEY_DOWN_VALUE ) && (key_st_sp_parameter.trigger == 0))
	{
		key_st_sp_parameter.trigger = 0x01;					//触发器状态更新为0x01
		key_st_sp_parameter.time = drv_systick_time_get();  //时间记录
	}
	/*第2步：进行按键软件消抖滤波*/
	if(key_st_sp_parameter.trigger == 0x01)
	{
		/*从按键按下开始计时10ms*/
		if(drv_systick_time_get() - key_st_sp_parameter.time > FILTER_KEEP_TIME)
		{
			/*10ms时间到：再次读取按键值是否是按下状态*/
			R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_12_PIN_07, &start_stop_value);
			key_val = (uint8_t)start_stop_value;
			if(key_val == KEY_DOWN_VALUE)
			{
				key_st_sp_parameter.down_sign = 1;		//按下状态：将按键按下标记设置为1
				
				printf("Start/Stop Key Down\r\n");	//信息打印
			}
			key_st_sp_parameter.trigger = 0x02;			//触发器状态更新为0x02
		}
	}
	
	/*第3步：按键是抬起状态：将触发器值更新为0，为下一次按键动作做准备*/
	if((key_st_sp_parameter.trigger == 0x02) && (key_val == KEY_UP_VALUE))
	{
		key_st_sp_parameter.trigger = 0;
	}
	
	/*第1步：cw/ccw按键检测，判断是否按下*/
	R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_12_PIN_06, &cw_ccw_value);
	key_val = (uint8_t)cw_ccw_value;
	if((key_val == KEY_DOWN_VALUE )&& (key_cw_ccw_parameter.trigger == 0))
	{
		key_cw_ccw_parameter.trigger = 0x01;					//触发器状态更新为0x01
		key_cw_ccw_parameter.time = drv_systick_time_get();		//时间记录
	}
	/*第2步：进行按键软件消抖滤波*/
	if(key_cw_ccw_parameter.trigger == 0x01)
	{
		/*从按键按下开始计时10ms*/
		if(drv_systick_time_get() - key_cw_ccw_parameter.time > FILTER_KEEP_TIME)
		{
			/*10ms时间到：再次读取按键值是否是按下状态*/
			R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_12_PIN_06, &cw_ccw_value);
			key_val = (uint8_t)cw_ccw_value;
			if(key_val == KEY_DOWN_VALUE)
			{
				key_cw_ccw_parameter.down_sign = 1;	//按下状态：将按键按下标记设置为1
				
				printf("CW/CCW Key Down\r\n");	//信息打印
			}
			key_cw_ccw_parameter.trigger = 0x02;	//触发器状态更新为0x02
		}
	}
	/*第3步：按键是抬起状态：将触发器值更新为0，为下一次按键动作做准备*/
	if((key_cw_ccw_parameter.trigger == 0x02) && (key_val == KEY_UP_VALUE))
	{
		key_cw_ccw_parameter.trigger = 0;
	}
}