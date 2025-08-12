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
#ifndef __DRV_KEY_H__
#define __DRV_KEY_H__




#include "hal_data.h"


#define KEY_DOWN_VALUE    0x00     //按键按下键值
#define KEY_UP_VALUE      0x01     //按键抬起键值

typedef enum
{
	START_STOP_KEY = 0,
	CW_CCW_KEY,
	KEY_MAX
}key_num_e;

typedef struct
{
	uint32_t time;        //时间记录
	uint8_t  trigger;	  //触发标记
	uint8_t  down_sign;   //按下标记
	uint32_t key_down_cnt;//按键按下计数
}key_parameter_t;

extern key_parameter_t key_st_sp_parameter;
extern key_parameter_t key_cw_ccw_parameter;

void drv_key_init(void);
void drv_key_scan(void);


#endif
