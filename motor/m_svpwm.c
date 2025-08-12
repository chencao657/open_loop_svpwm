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

#include "m_svpwm.h"
#include <stdio.h>
#include "m_parameter.h"
#include "math_trigonometric.h"



m_us_unit_t m_us_unit;
m_svpwm_unit_t m_svpwm_unit;

/**
  ******************************************************************************
  * @brief  获取Us角度对应的扇区
  * @param  theta:电压矢量和0°位置的角度。角度为0.16格式
  * @retval None.
  ******************************************************************************/
void m_us_sector_calculate(uint16_t theta)
{
		if 		((theta >= 0)         && (theta < EANGLE60))	m_svpwm_unit.sector = 1;
    else if ((theta >= EANGLE60)  && (theta < EANGLE120)) 	m_svpwm_unit.sector = 2;
    else if ((theta >= EANGLE120) && (theta < EANGLE180)) 	m_svpwm_unit.sector = 3;
    else if ((theta >= EANGLE180) && (theta < EANGLE240)) 	m_svpwm_unit.sector = 4;
    else if ((theta >= EANGLE240) && (theta < EANGLE300)) 	m_svpwm_unit.sector = 5;
    else 													m_svpwm_unit.sector = 6;


}

/**
  ******************************************************************************
  * @brief  获取x y z对应的值
  * @param  None.
  * @retval None.
  ******************************************************************************/
void m_ux_uy_uz_calculate(void)
{
	union_s32 value;
	
	/*x=sinθ*/
    m_svpwm_unit.q15_ux = math_unit.q15_sin;    
	
	/*√3/2cosθ*/
    value.s32 = SQRT3DIV2 * math_unit.q15_cos; //Q16 * Q15 = Q31
    
	/*y=1/2sinθ + √3/2cosθ*/
    m_svpwm_unit.q15_uy = (math_unit.q15_sin >> 1) + value.words.high;   //Q15
	/*z=1/2sinθ - √3/2cosθ*/
    m_svpwm_unit.q15_uz = (math_unit.q15_sin >> 1) - value.words.high;   //Q15




}

/**
  ******************************************************************************
  * @brief  计算第一矢量作用时间ta和第二矢量作用时间tb的值
  * @param  first_x_y_z:第一矢量作用时间对应的x y z中其中的一个值，做正负乘值
  * @param  second_x_y_z:第一矢量作用时间对应的x y z中其中的一个值，做正负乘值
  * @param  us_m:us M系数值
  * @retval None.
  ******************************************************************************/
void m_ta_tb_calculate(int16_t first_x_y_z, int16_t second_x_y_z, uint16_t us_m)
{
	union_u32 m_t_value;
	union_s32 ta;
	union_s32 tb;
	
	/*
		传参进来的first_x_y_z second_x_y_z值理论分析是都是>=0的
		因为定义传参值为Q15格式的，防止在0值附近计算出现负值
		需要做<0的处理
	*/
	if(first_x_y_z < 0)		first_x_y_z = 0;
	if(second_x_y_z < 0)	second_x_y_z = 0;
	
	/*计算M*T Q16*Q16=Q32*/
	m_t_value.u32 = us_m * PWM_PERIOD_T_VALUE;		//Q32
	
	/*计算ta Q16*Q15=Q31*/
	ta.s32 = m_t_value.words.high * first_x_y_z;	//Q31 
	m_svpwm_unit.q15_ta = ta.words.high;			//Q15
	
	/*计算tb Q16*Q15=Q31*/
	tb.s32 = m_t_value.words.high * second_x_y_z;	//Q31 
	m_svpwm_unit.q15_tb = tb.words.high;		 	//Q15




}
/**
  ******************************************************************************
  * @brief  计算taout tbout tcout
  * @param  None.
  * @retval None.
  ******************************************************************************/
void m_taout_tbout_tcout_calculate(void)
{
	uint16_t v1t = 0; 
	uint16_t v2t = 0;
	uint16_t ta_q15_to_q16 = 0;
	uint16_t tb_q15_to_q16 = 0;
	
	/*
		将Q15转换为Q16数据格式流程
		1.将Q15数据格式左移1位，将符号位移位到bit16。强制类型转换为uint32_t
		2.与0x0000FFFF相与，将高16位清零，低16位为Q16格式数据。
		3.强制类型转换uint16_t类型，数据为Q16格式
	*/
	ta_q15_to_q16 = (uint16_t)(((uint32_t)(m_svpwm_unit.q15_ta << 1)) & 0x0000FFFF); //Q16
	tb_q15_to_q16 = (uint16_t)(((uint32_t)(m_svpwm_unit.q15_tb << 1)) & 0x0000FFFF); //Q16
	
    v1t = ta_q15_to_q16 >> 1;   //ta/2
    v2t = tb_q15_to_q16 >> 1;   //tb/2

    m_svpwm_unit.q16_tc_out = ((PWM_PERIOD_T_VALUE >> 1) - v1t - v2t) >> 1;  //tcout:(T/2 - ta/2 - tb / 2) / 2
    m_svpwm_unit.q16_tb_out = m_svpwm_unit.q16_tc_out + v2t;  //tbout = tcout + tb/2
    m_svpwm_unit.q16_ta_out = m_svpwm_unit.q16_tb_out + v1t;  //taout = tbout + ta/2




}

/**
  ******************************************************************************
  * @brief  svpwm输出
  * @param  us_m:us M系数值
  * @retval None.
  ******************************************************************************/
void m_svpwm_duty_calculate(uint16_t us_m)
{
		three_phase_duty_cycle_t three_phase_duty_cycle = {0};

    switch (m_svpwm_unit.sector)
    {
    case 1:
		/*
			ta=t1   -z
			tb=t2	x
		*/
		m_ta_tb_calculate(-m_svpwm_unit.q15_uz, m_svpwm_unit.q15_ux, us_m);
		m_taout_tbout_tcout_calculate();
        m_svpwm_unit.u_duty_value = m_svpwm_unit.q16_ta_out;
        m_svpwm_unit.v_duty_value = m_svpwm_unit.q16_tb_out;
        m_svpwm_unit.w_duty_value = m_svpwm_unit.q16_tc_out;
        break;
    case 2:
		/*
			ta=t3   z
			tb=t2	y
		*/
		m_ta_tb_calculate(m_svpwm_unit.q15_uz, m_svpwm_unit.q15_uy, us_m);
		m_taout_tbout_tcout_calculate();
        m_svpwm_unit.u_duty_value = m_svpwm_unit.q16_tb_out;
        m_svpwm_unit.v_duty_value = m_svpwm_unit.q16_ta_out;
        m_svpwm_unit.w_duty_value = m_svpwm_unit.q16_tc_out;
        break;
    case 3:
		/*
			ta=t3   x
			tb=t4	-y
		*/
		m_ta_tb_calculate(m_svpwm_unit.q15_ux, -m_svpwm_unit.q15_uy, us_m);
		m_taout_tbout_tcout_calculate();
        m_svpwm_unit.u_duty_value = m_svpwm_unit.q16_tc_out;
        m_svpwm_unit.v_duty_value = m_svpwm_unit.q16_ta_out;
        m_svpwm_unit.w_duty_value = m_svpwm_unit.q16_tb_out;
        break;
    case 4:
		/*
			ta=t5   -x
			tb=t4	z
		*/
		m_ta_tb_calculate(-m_svpwm_unit.q15_ux, m_svpwm_unit.q15_uz, us_m);
		m_taout_tbout_tcout_calculate();
        m_svpwm_unit.u_duty_value = m_svpwm_unit.q16_tc_out;
        m_svpwm_unit.v_duty_value = m_svpwm_unit.q16_tb_out;
        m_svpwm_unit.w_duty_value = m_svpwm_unit.q16_ta_out;
        break;
    case 5:
		/*
			ta=t5   -y
			tb=t6	-z
		*/
		m_ta_tb_calculate(-m_svpwm_unit.q15_uy, -m_svpwm_unit.q15_uz, us_m);
		m_taout_tbout_tcout_calculate();
        m_svpwm_unit.u_duty_value = m_svpwm_unit.q16_tb_out;
        m_svpwm_unit.v_duty_value = m_svpwm_unit.q16_tc_out;
        m_svpwm_unit.w_duty_value = m_svpwm_unit.q16_ta_out;
        break;
    case 6:
		/*
			ta=t1   y
			tb=t6	-x
		*/
		m_ta_tb_calculate(m_svpwm_unit.q15_uy, -m_svpwm_unit.q15_ux, us_m);
		m_taout_tbout_tcout_calculate();
        m_svpwm_unit.u_duty_value = m_svpwm_unit.q16_ta_out;
        m_svpwm_unit.v_duty_value = m_svpwm_unit.q16_tc_out;
        m_svpwm_unit.w_duty_value = m_svpwm_unit.q16_tb_out;
        break;
    default:
        break;
    }

    /*最小占空比限制*/
    m_svpwm_unit.u_duty_value = (m_svpwm_unit.u_duty_value < MIN_DUTY_VALUE) ? MIN_DUTY_VALUE : m_svpwm_unit.u_duty_value;
    m_svpwm_unit.v_duty_value = (m_svpwm_unit.v_duty_value < MIN_DUTY_VALUE) ? MIN_DUTY_VALUE : m_svpwm_unit.v_duty_value;
    m_svpwm_unit.w_duty_value = (m_svpwm_unit.w_duty_value < MIN_DUTY_VALUE) ? MIN_DUTY_VALUE : m_svpwm_unit.w_duty_value;
    /*最大占空比限制*/
    m_svpwm_unit.u_duty_value = (m_svpwm_unit.u_duty_value > MAX_DUTY_VALUE) ? MAX_DUTY_VALUE : m_svpwm_unit.u_duty_value;
    m_svpwm_unit.v_duty_value = (m_svpwm_unit.v_duty_value > MAX_DUTY_VALUE) ? MAX_DUTY_VALUE : m_svpwm_unit.v_duty_value;
    m_svpwm_unit.w_duty_value = (m_svpwm_unit.w_duty_value > MAX_DUTY_VALUE) ? MAX_DUTY_VALUE : m_svpwm_unit.w_duty_value;

    //最终占空比给定  duty=period - period* y%
    three_phase_duty_cycle.duty[0] = (PWM_PERIOD_T_VALUE >> 1) - m_svpwm_unit.u_duty_value;  // U相占空比
    three_phase_duty_cycle.duty[1] = (PWM_PERIOD_T_VALUE >> 1) - m_svpwm_unit.v_duty_value;  // V相占空比
    three_phase_duty_cycle.duty[2] = (PWM_PERIOD_T_VALUE >> 1) - m_svpwm_unit.w_duty_value;  // W相占空比
    R_GPT_THREE_PHASE_DutyCycleSet(&g_three_phase0_ctrl, &three_phase_duty_cycle);

#if 1	
//  R_DAC_Write (&g_dac0_ctrl, (uint16_t)((float)(m_us_unit.q15_ux + 32768) / 65535.0f * 4095.0f));
    R_DAC_Write(&g_dac0_ctrl, m_svpwm_unit.u_duty_value);
	R_DAC_Write(&g_dac1_ctrl, m_svpwm_unit.v_duty_value);
	R_DAC_Write(&g_dac2_ctrl, m_svpwm_unit.w_duty_value);
#endif




}

/**
  ******************************************************************************
  * @brief  Us输出
  * @param  us_m:us M系数值
  * @param  us_angle:电压合成矢量当前角度
  * @retval None.
  ******************************************************************************/
void m_svpwm_generate(uint16_t us_m, uint16_t us_angle)
{
	/*第1步：通过调用math_xx.c文件里面的三角函数计算API接口计算我们
	Us矢量与0度位置的夹角θ对应的正弦值和余弦值
	*/
    math_sin_cos_calculate(us_angle);  
	/*第2步：计算扇区的编号*/
    m_us_sector_calculate(us_angle);
	/*第3步：计算x y z通用表达式的值*/
    m_ux_uy_uz_calculate();
	/*第4步：生成SVPWM波形*/
    m_svpwm_duty_calculate(us_m);
}






