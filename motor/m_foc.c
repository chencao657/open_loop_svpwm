#include "m_foc.h"
#include <stdio.h>
#include "m_parameter.h"
#include "math_trigonometric.h"
#include "m_svpwm.h"
#include "m_tick.h"
#include "m_rotor_angle.h"
#include "drv_adc_cb.h"
#include "m_ctrl.h"

m_foc_unit_t m_foc_unit;

#define M_US_CALCULATE_CYCLE		10   //Us模长计算周期

#define SLOPE_ADD_1_VALUE			100	 //斜坡加减速增量值1
#define SLOPE_ADD_2_VALUE			10	 //斜坡加减速增量值2

/**
  ******************************************************************************
  * @brief  Us模长计算
  * @param  None.
  * @retval None.
  ******************************************************************************/
void m_us_radius_calculate(void)
{
	uint16_t q16_adc_val = 0;
	
	/*ADC滤波值：右移4位转换为0.16格式数据*/
	q16_adc_val = (uint16_t)(adc_unit.spd_voltage.filter_value << 4);
	
	/*Q16格式ADC值限幅*/
	q16_adc_val = (q16_adc_val < SPD_Q16_MIN_VALUE)?0:q16_adc_val;
	q16_adc_val = (q16_adc_val > SPD_Q16_MAX_VALUE)?SPD_Q16_MAX_VALUE:q16_adc_val;
		
	m_motor_ctrl.q16_spd_val = q16_adc_val;
	
	if(!m_tick_unit.spd_time)
	{
		m_tick_unit.spd_time = M_US_CALCULATE_CYCLE;   //50us*10=500us
		if(m_motor_ctrl.q16_spd_val > m_us_unit.q16_m_value)
		{
			if((m_motor_ctrl.q16_spd_val - m_us_unit.q16_m_value) > SLOPE_ADD_1_VALUE)
			{
				m_us_unit.q16_m_value += SLOPE_ADD_1_VALUE;
			}
			else if((m_motor_ctrl.q16_spd_val - m_us_unit.q16_m_value) > SLOPE_ADD_2_VALUE)
			{
				m_us_unit.q16_m_value += SLOPE_ADD_2_VALUE;
			}
			else 
			{
				m_us_unit.q16_m_value = m_motor_ctrl.q16_spd_val;
			}
		}
		else
		{
			if((m_us_unit.q16_m_value - m_motor_ctrl.q16_spd_val) > SLOPE_ADD_1_VALUE)
			{
				m_us_unit.q16_m_value -= SLOPE_ADD_1_VALUE;
			}
			else if((m_us_unit.q16_m_value - m_motor_ctrl.q16_spd_val) > SLOPE_ADD_2_VALUE)
			{
				m_us_unit.q16_m_value -= SLOPE_ADD_2_VALUE;
			}
			else 
			{
				m_us_unit.q16_m_value = m_motor_ctrl.q16_spd_val;
			}
		}
	}
	/*Us半径最大限幅：0.9*/
	if(m_us_unit.q16_m_value > M_MAX_VALUE)
	{
		m_us_unit.q16_m_value = M_MAX_VALUE;
	}
	/*Us半径最小限幅：0.01*/
	if(m_us_unit.q16_m_value < M_MIN_VALUE)
	{
		m_us_unit.q16_m_value = M_MIN_VALUE;
	}
}

/**
  ******************************************************************************
  * @brief  电机FOC算法执行
  * @param  None.
  * @retval None.
  ******************************************************************************/
void m_foc_algorithm_execute(void)
{   
	switch(m_motor_ctrl.state_machine)
	{
		case EXECUTE_MOTOR_STOP:	//电机停止
		{
			m_motor_stop();
		}
		break;
		case EXECUTE_MOTOR_START:	//电机启动
		{
			m_tick_unit.boot_charge_time = BOOTSTRAP_BOOST_CHARGING_TIME;
			m_motor_boost_charge();
		}
		break;
		case EXECUTE_MOTOR_BOOST_CHARGING://等待充电
		{
			if(!m_tick_unit.boot_charge_time)
			{
				m_rotor_angle_init();
//				R_GPT_Reset(&g_timer3_ctrl);
				m_motor_ctrl.state_machine = EXECUTE_MOTOR_EXECUTE;
			}
		}
		break;
		case EXECUTE_MOTOR_EXECUTE:	//电机执行
		{
			m_foc_unit.rotor_engle = m_rotor_angle_calculate();
			switch(m_motor_ctrl.direction)
			{
				case CCW:
					m_foc_unit.q_engle = m_foc_unit.rotor_engle + EANGLE90;
				break;
				case CW:
					m_foc_unit.q_engle = m_foc_unit.rotor_engle - EANGLE90;
				break;
			}
			m_svpwm_generate(m_us_unit.q16_m_value, m_foc_unit.q_engle);
		}
		break;
	}
}
