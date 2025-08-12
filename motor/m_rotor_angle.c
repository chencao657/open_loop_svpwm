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
#include "m_rotor_angle.h"
#include <stdio.h>
#include "m_parameter.h"
#include "math_trigonometric.h"
#include "drv_hall_cb.h"
#include "m_foc.h"
#include "m_ctrl.h"
//#include "m_monitor.h"



static const uint16_t  ROTOR_ANGLE_TABLE_CCW[7]  = {0,EANGLE330,EANGLE210,EANGLE270,EANGLE90,EANGLE30,EANGLE150};
static const uint16_t  ROTOR_ANGLE_TABLE_CW[7]   = {0,EANGLE30,EANGLE270,EANGLE330,EANGLE150,EANGLE90,EANGLE210};
static const uint16_t  ROTOR_ANGLE_INIT_TABLE[7] = {0,EANGLE0,EANGLE240,EANGLE300,EANGLE120,EANGLE60,EANGLE180};

static union_u32 rotor_angle;
static union_u32 rotor_angle_inc;
static union_u32 monitor_rotor_angle;

typedef struct
{
	bsp_io_level_t u_val;
	bsp_io_level_t v_val;
	bsp_io_level_t w_val;
	
	uint8_t value;
	uint8_t value_last;
	bool update_sign;
	uint16_t update_cnt;
	uint8_t start_cnt;
	bool start_sign;
	uint32_t time;
	uint32_t time_last;
	
	uint32_t angle_60_time;
	uint32_t angle_60_time_filter1;
	uint32_t angle_60_time_filter2;	
	
	uint8_t hall_val_test_buf[6];
	uint8_t hall_val_test_index;
	uint16_t hall_phase_cnt;
}m_hall_unit_t;

m_hall_unit_t m_hall_unit;


/**
  ******************************************************************************
  * @brief  霍尔值获取：获取周期为50us
  * @param  None.
  * @retval None.
  ******************************************************************************/
void m_hall_value_get(void)
{
	uint8_t hall_u;
	uint8_t hall_v;
	uint8_t hall_w;
	
	/*hall_u*/
	R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_11_PIN_05, &m_hall_unit.u_val);//PB05
	/*hall_v*/
	R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_11_PIN_06, &m_hall_unit.v_val);//PB06
	/*hall_w*/
	R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_11_PIN_07, &m_hall_unit.w_val);//PB07
	hall_u = (uint8_t)m_hall_unit.u_val;
	hall_v = (uint8_t)m_hall_unit.v_val;
	hall_w = (uint8_t)m_hall_unit.w_val;
	
	m_hall_unit.value = (uint8_t)((hall_u << 2) | (hall_v << 1) | (hall_w << 0));
	if((m_hall_unit.value > 0) && (m_hall_unit.value < 7))
	{
        if(m_hall_unit.value != m_hall_unit.value_last)
        {
            m_hall_unit.value_last = m_hall_unit.value;
            m_hall_unit.update_sign = true;
			
			/*测试程序*/
			if((m_hall_unit.hall_val_test_index >= 0) && (m_hall_unit.hall_val_test_index <= 5))
			{
				m_hall_unit.hall_val_test_buf[m_hall_unit.hall_val_test_index++] =  m_hall_unit.value;
			}
        }
	}
	else
	{
		//ERROR LOGIC
		//m_monitor_unit.err_type.hall_error = 1;  //霍尔传感器检测异常
	}	
}

/**
  ******************************************************************************
  * @brief  转子位置角初始化
  * @param  None.
  * @retval None.
  ******************************************************************************/
void m_rotor_angle_init(void)
{
	m_hall_unit.time = 0;
	m_hall_unit.time_last = 0;
	m_hall_unit.start_sign = true;
	m_hall_unit.angle_60_time = 0;
	m_hall_unit.angle_60_time_filter1 = 0;
	m_hall_unit.angle_60_time_filter2 = 0;
	m_hall_unit.start_cnt = 0;
	
	hall_capture_unit.hall_capture_reset_func();
    m_hall_value_get();
	rotor_angle_inc.u32 = 0;
	

	rotor_angle.u32 = ROTOR_ANGLE_INIT_TABLE[m_hall_unit.value];

	m_hall_unit.hall_val_test_index = 0;
	m_hall_unit.hall_phase_cnt = 0;
}

/**
  ******************************************************************************
  * @brief  自定义除法函数，返回商
  * @param  dividend：被除数
  * @param  divisor：除数
  * @retval quotient：商
  ******************************************************************************/
uint32_t m_custom_divide(uint32_t dividend, uint32_t divisor) 
{
    uint32_t quotient = 0;
    while(dividend >= divisor) 
	{
        dividend -= divisor;
        quotient++;
    }
    return quotient;
}

/**
  ******************************************************************************
  * @brief  自定义取余函数，返回余数
  * @param  dividend：被除数
  * @param  divisor：除数
  * @retval dividend：余数
  ******************************************************************************/
uint32_t m_custom_remainder(uint32_t dividend, uint32_t divisor) 
{
    while (dividend >= divisor) 
	{
        dividend -= divisor;
    }
    return dividend;
}

/**
  ******************************************************************************
  * @brief  转子位置角计算：间隔50us进行一次计算
  * @param  None.
  * @retval 转子位置角 Q16
  ******************************************************************************/
uint16_t m_rotor_angle_calculate(void)
{
	uint32_t temp;
	
	m_hall_value_get();
	/*m_hall_unit.update_sign=true:霍尔值有更新*/
	if(m_hall_unit.update_sign)
	{
		m_hall_unit.update_sign = false;
        m_hall_unit.update_cnt = 0;		
		
		switch(m_motor_ctrl.direction)
		{
			case CCW://逆时针
				/*获取霍尔沿跳变转子位置角*/
				rotor_angle.u32 = ROTOR_ANGLE_TABLE_CCW[m_hall_unit.value];
				monitor_rotor_angle.u32 = rotor_angle.u32; //转子位置角监测
			break;
			case CW: //顺时针
				/*获取霍尔沿跳变转子位置角*/
				rotor_angle.u32 = ROTOR_ANGLE_TABLE_CW[m_hall_unit.value];
				monitor_rotor_angle.u32 = rotor_angle.u32; //转子位置角监测
			break;
		}	
		
		/*检测到三相中任意一相沿跳变：捕捉到沿跳变时间*/
		if(*hall_capture_unit.u_sign || *hall_capture_unit.v_sign || *hall_capture_unit.w_sign)
		{
			if(*hall_capture_unit.u_sign)
			{
				m_hall_unit.time = hall_capture_unit.hall_u_capture_val_func();
			}
			else if(*hall_capture_unit.v_sign)
			{
				m_hall_unit.time = hall_capture_unit.hall_v_capture_val_func();
			}
			else if(*hall_capture_unit.w_sign)
			{
				m_hall_unit.time = hall_capture_unit.hall_w_capture_val_func();
			}
			hall_capture_unit.hall_capture_sign_clear_func();
		}
		/*60°电角度时间计算*/
		if(m_hall_unit.time > m_hall_unit.time_last)
		{
			temp = m_hall_unit.time - m_hall_unit.time_last;
		}
		else
		{
			temp = 0xFFFFFFFF - m_hall_unit.time_last + m_hall_unit.time;
		}
		m_hall_unit.time_last = m_hall_unit.time;    //更新上次时间
		m_hall_unit.time = temp;
		m_hall_unit.angle_60_time = m_hall_unit.time;
		
		if (m_hall_unit.angle_60_time != 0)
		{
			m_hall_unit.angle_60_time_filter1 = LPF_Calc(m_hall_unit.angle_60_time, \
													   m_hall_unit.angle_60_time_filter1);
			m_hall_unit.angle_60_time_filter2 = LPF_Calc(m_hall_unit.angle_60_time_filter1, \
													   m_hall_unit.angle_60_time_filter2);
		}

		m_hall_unit.time = m_hall_unit.angle_60_time_filter2; 	//<2300RPM对应60°电角度值
		
		if (m_hall_unit.time <= MAX_SPEED_HALL_TIME_VALUE) //2300RPM 最高转速对应60°电角度值	
		{				
			m_hall_unit.time = MAX_SPEED_HALL_TIME_VALUE;
		}
		
		/*电机转速计算*/
		{
			/*
				60°电角度时间*6个扇区=360°电角度时间
				360°电角度时间*MOTOR_P=电机旋转一个机械周期时间(转一圈)  单位为us
				60s*1000*1000=60000000
			*/
			m_motor_ctrl.m_spd.spd_val = 60000000 / (m_hall_unit.time * 6 * MOTOR_P);
			/*稳定检测霍尔传感器*/
			if(m_motor_ctrl.m_spd.stabilize_cnt++ >= MOTOR_HALL_STABILIZE_NUMBER)
			{
				m_motor_ctrl.m_spd.stabilize_cnt     = MOTOR_HALL_STABILIZE_NUMBER;
				m_motor_ctrl.m_spd.stabilize_sign    = true;	//速度计算达到稳定标记
				m_motor_ctrl.m_spd.speed_update_sign = true;    //转速更新标记
			}
		}
		/*计算角度增量*/
		rotor_angle_inc.u32 = DANGEL_DIFF_VALUE / m_hall_unit.time;  //Q16格式
	}
	else
	{
		if (m_hall_unit.update_cnt < HALL_VALUE_TIMEOUT_THRESHOLD_VALUE)						//65535 x 50us = 3.276750s
		{	
			m_hall_unit.update_cnt++;
			switch(m_motor_ctrl.direction)
			{
				case CCW://逆时针
					rotor_angle.u32 += rotor_angle_inc.u32;
				break;
				case CW: //顺时针
					rotor_angle.u32 -= rotor_angle_inc.u32;
				break;
			}	
		}
		else
		{
			//异常处理
			m_hall_unit.update_cnt = 0;
			//m_monitor_unit.err_type.rotor_stall = 1;  //堵转异常
		}
		
	}

//	R_DAC_Write(&g_dac1_ctrl, (uint16_t)((float)rotor_angle.words.low / 65536.0f * 4095.0f));
//	R_DAC_Write(&g_dac2_ctrl, (uint16_t)((float)monitor_rotor_angle.u32 / 65536.0f * 4095.0f));


	return (uint16_t)rotor_angle.words.low;   //最终计算的转子位置角

}

/**
  * @}
  */
/******************* (C) COPYRIGHT 2024 PengLi ******END OF FILE******************/
