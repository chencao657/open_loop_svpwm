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
#include "m_ctrl.h"
#include "m_parameter.h"
#include "m_tick.h"



m_motor_ctrl_t m_motor_ctrl = 
{
	.state_machine = EXECUTE_MOTOR_STOP,
	.offset_current_sign = false,
	.direction			 = CCW,
};

/**
  ******************************************************************************
  * @brief  相电流静态误差计算
  * @param  None.
  * @retval None.
  ******************************************************************************/
void m_motor_phase_current_offset_calculate(void)
{
	/*启动校正*/
	m_motor_ctrl.offset_current_sign = true;
	/*校正时间计时*/
	m_tick_unit.phase_current_offset_time = PHASE_CURRENT_OFFSET_TIME;
	/*等待偏移校正结束*/
	while(1)
	{
		if(m_motor_ctrl.offset_current_sign == false)
		{
			break;
		}
	}
}

/**
  ******************************************************************************
  * @brief  电机参数初始化
  * @param  None.
  * @retval None.
  ******************************************************************************/
void m_motor_init(void)
{
	m_motor_ctrl.m_spd.stabilize_cnt  = 0;
	m_motor_ctrl.m_spd.spd_val        = 0;
	m_motor_ctrl.m_spd.stabilize_sign = false;
	m_motor_ctrl.m_spd.set_spd_val    = 0;
	
	switch(m_motor_ctrl.direction)
	{
		case CCW:
			m_motor_ctrl.q15_start_iq = START_IQ;
		break;
		case CW:
			m_motor_ctrl.q15_start_iq = -START_IQ;
		break;
	}
	m_motor_ctrl.m_spd.speed_update_sign = false;
}

void m_motor_boost_charge(void)
{    
	m_motor_ctrl.state_machine = EXECUTE_MOTOR_BOOST_CHARGING;
	
	three_phase_duty_cycle_t three_phase_duty_cycle = {0};
	
	/*预充电时占空比设置为0% duty=period - period* y%*/
	three_phase_duty_cycle.duty[0] = (PWM_PERIOD_T_VALUE >> 1);
	three_phase_duty_cycle.duty[1] = (PWM_PERIOD_T_VALUE >> 1);
	three_phase_duty_cycle.duty[2] = (PWM_PERIOD_T_VALUE >> 1);
	R_GPT_THREE_PHASE_DutyCycleSet(&g_three_phase0_ctrl, &three_phase_duty_cycle);
}

/**
  ******************************************************************************
  * @brief  电机启动控制
  * @param  None.
  * @retval None.
  ******************************************************************************/
void m_motor_start(void)
{
    m_motor_ctrl.state_machine = EXECUTE_MOTOR_START;  //跳转到启动状态
    
	three_phase_duty_cycle_t three_phase_duty_cycle = {0};
	
	/*启动时占空比设置为0%*/
	three_phase_duty_cycle.duty[0] = (PWM_PERIOD_T_VALUE >> 1);
	three_phase_duty_cycle.duty[1] = (PWM_PERIOD_T_VALUE >> 1);
	three_phase_duty_cycle.duty[2] = (PWM_PERIOD_T_VALUE >> 1);
	R_GPT_THREE_PHASE_DutyCycleSet(&g_three_phase0_ctrl, &three_phase_duty_cycle);
}

/**
  ******************************************************************************
  * @brief  电机停机控制
  * @param  None.
  * @retval None.
  ******************************************************************************/
void m_motor_stop(void)
{
    m_motor_ctrl.state_machine = EXECUTE_MOTOR_STOP;
	
	/*停机时占空比设置为0%*/
	three_phase_duty_cycle_t three_phase_duty_cycle = {0};
	three_phase_duty_cycle.duty[0] = (PWM_PERIOD_T_VALUE >> 1);
	three_phase_duty_cycle.duty[1] = (PWM_PERIOD_T_VALUE >> 1);
	three_phase_duty_cycle.duty[2] = (PWM_PERIOD_T_VALUE >> 1);
	R_GPT_THREE_PHASE_DutyCycleSet(&g_three_phase0_ctrl, &three_phase_duty_cycle);
}

/**
  ******************************************************************************
  * @brief  电机执行控制
  * @param  None.
  * @retval None.
  ******************************************************************************/
void m_motor_execute_ctrl(void)
{
	if(m_motor_ctrl.state_machine == EXECUTE_MOTOR_STOP)
	{
		if(m_motor_ctrl.q16_spd_val > 0)
        {
            m_motor_start();
        }   
	}
    else if(m_motor_ctrl.state_machine != EXECUTE_MOTOR_STOP)
	{
		if(m_motor_ctrl.q16_spd_val == 0)
		{
			m_motor_stop();
		}
	}
}



