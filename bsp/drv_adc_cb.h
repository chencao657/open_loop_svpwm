/**
  ******************************************************************************
  * @file    drv_adc_cb.c
  * @author  chengbb
  * @version V1.0
  * @date    2025-01-10
  * @brief   adc回调头文件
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
#ifndef __DRV_ADC_CB_H__
#define __DRV_ADC_CB_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "hal_data.h"


#define ADC0_CHANNEL_NUMBER			8	
#define ADC1_CHANNEL_NUMBER			3

typedef struct
{
    uint16_t instant_value;		//瞬时值
    uint16_t average_value;		//平均值
    uint32_t sum_value;			//累加和值
    uint16_t number_value;		//计数值
    uint16_t filter_value;		//滤波值
}adcx_ch_type;

typedef struct
{
    adcx_ch_type u_current;		//U相相电流
	adcx_ch_type v_current;		//V相相电流
	adcx_ch_type w_current;		//W相相电流
	adcx_ch_type bus_current;	//母线电流
	adcx_ch_type bus_voltage;	//母线电压
	adcx_ch_type u_bemf;		//U相反电动势
	adcx_ch_type v_bemf;		//V相反电动势
	adcx_ch_type w_bemf;		//W相反电动势
	
	adcx_ch_type over_current_voltage;	//过流保护电位器值
	adcx_ch_type ntc_voltage;			//热敏电阻电压值
	adcx_ch_type spd_voltage;			//调速电位器值
	
    uint16_t index;
    uint16_t u_current_offset;
    uint16_t v_current_offset;
    uint16_t w_current_offset;
	
	uint16_t adc0_original_value[ADC0_CHANNEL_NUMBER];	//ADC0 原始数据采集
	uint16_t adc1_original_value[ADC1_CHANNEL_NUMBER];	//ADC1 原始数据采集
	
	bool adc0_cb_sign;
	bool adc1_cb_sign;
}adc_unit_t;
extern adc_unit_t adc_unit;

#ifdef __cplusplus
}
#endif

#endif
	
/**
  * @}
  */
/******************* (C) COPYRIGHT 2024 PengLi ******END OF FILE******************/
