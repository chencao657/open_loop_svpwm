/**
  ******************************************************************************
  * @file    drv_adc_cb.c
  * @author  chengbb
  * @version V1.0
  * @date    2025-01-10
  * @brief   adc回调
  ******************************************************************************
  * @attention
  *
  * Redistribution and use in source and binary forms, with or without
  * modification, are permitted provided that the following conditions are met:
  *
  * - Redistributions of source code must retain the above copyright notice,
  * this list of conditions and the disclaimer below.
  *
  * Nations' name may not be used to endorse or promote products derived from
  * this software without specific prior written permission.
  *
  * DISCLAIMER: THIS SOFTWARE IS PROVIDED BY NATIONS "AS IS" AND ANY EXPRESS OR
  * IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE IMPLIED WARRANTIES OF
  * MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND NON-INFRINGEMENT ARE
  * DISCLAIMED. IN NO EVENT SHALL NATIONS BE LIABLE FOR ANY DIRECT, INDIRECT,
  * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
  * LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA,
  * OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF
  * LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING
  * NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE,
  * EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE.
  *
  * <h2><center>&copy; COPYRIGHT 2024 PengLi</center></h2>
  ******************************************************************************
  */
/** @addtogroup DRV
* @{
*/
#include "drv_adc_cb.h"
#include <stdio.h>
#include "m_foc.h"
#include "math_trigonometric.h"
#include "m_svpwm.h"
#include "m_tick.h"
#include "typedef_header.h"

adc_unit_t adc_unit;

static adc_channel_t adc0_channel[ADC0_CHANNEL_NUMBER] = \
{
	ADC_CHANNEL_1,ADC_CHANNEL_2,ADC_CHANNEL_3,ADC_CHANNEL_17, \
	ADC_CHANNEL_12,ADC_CHANNEL_13,ADC_CHANNEL_14,ADC_CHANNEL_15 \
};

static adc_channel_t adc1_channel[ADC1_CHANNEL_NUMBER] = \
{
	ADC_CHANNEL_8,ADC_CHANNEL_9,ADC_CHANNEL_18
};
	
	
/**
  ******************************************************************************
  * @brief  adc0组触发IO监测
  * @param  None.
  * @retval None.
  ******************************************************************************/
static void drv_adc0_io_trigger_monitor(void)
{
	static bool tg_adc_sign = false;
	
	tg_adc_sign = !tg_adc_sign;//IO翻转监测触发点
	if(tg_adc_sign)
	{		
		R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_15, BSP_IO_LEVEL_HIGH); //TEST3_IO 
	}
	else		
	{		
		R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_15, BSP_IO_LEVEL_LOW);  //TEST3_IO 
	}
}


/**
  ******************************************************************************
  * @brief  adc0组数据采样
  * @param  None.
  * @retval None.
  ******************************************************************************/
static void drv_adc0_sample(void)
{
	int i = 0;
	
	drv_adc0_io_trigger_monitor();
	
	for(i = 0; i < ADC0_CHANNEL_NUMBER; i++)
	{
		R_ADC_B_Read (&g_adc0_ctrl, adc0_channel[i], &adc_unit.adc0_original_value[i]);
	}
	
	adc_unit.u_current.instant_value   = adc_unit.adc0_original_value[0];
	adc_unit.v_current.instant_value   = adc_unit.adc0_original_value[1];
	adc_unit.w_current.instant_value   = adc_unit.adc0_original_value[2];
	adc_unit.bus_current.instant_value = adc_unit.adc0_original_value[3];
	adc_unit.bus_voltage.instant_value = adc_unit.adc0_original_value[4];
	adc_unit.u_bemf.instant_value      = adc_unit.adc0_original_value[5];
	adc_unit.v_bemf.instant_value      = adc_unit.adc0_original_value[6];
	adc_unit.w_bemf.instant_value      = adc_unit.adc0_original_value[7];
	
R_DAC_Write (&g_dac0_ctrl, adc_unit.u_current.instant_value);
R_DAC_Write (&g_dac1_ctrl, adc_unit.v_current.instant_value);
//	R_DAC_Write (&g_dac2_ctrl, adc_unit.w_current.instant_value);
//	R_DAC_Write (&g_dac3_ctrl, adc_unit.bus_current.instant_value);
	
	adc_unit.adc0_cb_sign = true;
}

/**
  ******************************************************************************
  * @brief  adc1组数据采样
  * @param  None.
  * @retval None.
  ******************************************************************************/
static void drv_adc1_sample(void)
{
	int i = 0;
	
	for(i = 0; i < ADC1_CHANNEL_NUMBER; i++)
	{
		R_ADC_B_Read (&g_adc0_ctrl, adc1_channel[i], &adc_unit.adc1_original_value[i]);
	}
	adc_unit.over_current_voltage.instant_value = adc_unit.adc1_original_value[0];
	adc_unit.ntc_voltage.instant_value 			= adc_unit.adc1_original_value[1];
	adc_unit.spd_voltage.instant_value 			= adc_unit.adc1_original_value[2];
	R_DAC_Write (&g_dac2_ctrl, adc_unit.spd_voltage.instant_value);
}

/**
  ******************************************************************************
  * @brief  adc1组数据滤波
  * @param  None.
  * @retval None.
  ******************************************************************************/
void drv_adc1_filter(void)
{
	//旋钮电压 8次平均滤波处理
    adc_unit.spd_voltage.sum_value += adc_unit.spd_voltage.instant_value;
    adc_unit.spd_voltage.number_value++;
    if(adc_unit.spd_voltage.number_value >= 16)
    {
        adc_unit.spd_voltage.average_value = (uint16_t)(adc_unit.spd_voltage.sum_value >> 4);
        adc_unit.spd_voltage.sum_value = 0;
		adc_unit.spd_voltage.number_value = 0;
		
		adc_unit.spd_voltage.filter_value = LPF_CALC(adc_unit.spd_voltage.average_value, \
														 adc_unit.spd_voltage.filter_value);
    } 
}

/**
  ******************************************************************************
  * @brief  can回调函数：fsp工具配置
  * @param  p_args：回调参数接口
  * @retval None.
  ******************************************************************************/
void adc0_1_irq_callback(adc_callback_args_t * p_args)
{
	/*组0：ADC0*/
	if(p_args->group_mask & ADC_GROUP_MASK_0)
	{
		if(p_args->event == ADC_EVENT_SCAN_COMPLETE)
		{
			#if 1 		
				m_foc_algorithm_execute();
				drv_adc0_sample();
				m_tick();
			#else  //三角函数角度值验证
				static uint16_t theta = 0;
				theta++;
				math_sin_cos_calculate(theta);
			#endif	
		}
	}
	/*组1：ADC1*/
	if(p_args->group_mask & ADC_GROUP_MASK_1)
	{
		if(p_args->event == ADC_EVENT_SCAN_COMPLETE)
		{
			drv_adc1_sample();
			drv_adc1_filter();
		}
	}
}


/**
  * @}
  */
/******************* (C) COPYRIGHT 2024 PengLi ******END OF FILE******************/
