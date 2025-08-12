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
#include "drv_pwm.h"

#define PWM_PERIOD_VALUE	6000

/*
*********************************************************************************************************
*	函 数 名: pwm初始化
*	功能说明:
*	形    参: 
*********************************************************************************************************
*/

void drv_pwm_init(void)
{
	three_phase_duty_cycle_t three_phase_duty_cycle;
	R_GPT_THREE_PHASE_Open(&g_three_phase0_ctrl,&g_three_phase0_cfg);
	R_GPT_THREE_PHASE_Start(&g_three_phase0_ctrl);
	
	
	/*初始占空比设置为0% 三相上管关闭，三相下管导通*/
	three_phase_duty_cycle.duty[0] = (PWM_PERIOD_VALUE >> 1);
	three_phase_duty_cycle.duty[1] = (PWM_PERIOD_VALUE >> 1);
	three_phase_duty_cycle.duty[2] = (PWM_PERIOD_VALUE >> 1);
	three_phase_duty_cycle.duty_buffer[0] = 0;
	three_phase_duty_cycle.duty_buffer[1] = 0;
	three_phase_duty_cycle.duty_buffer[2] = 0;
	R_GPT_THREE_PHASE_DutyCycleSet(&g_three_phase0_ctrl,&three_phase_duty_cycle);
	
}