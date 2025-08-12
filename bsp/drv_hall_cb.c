/**
  ******************************************************************************
  * @file    drv_hall_cb.c
  * @author  chengbb
  * @version V1.0
  * @date    2025-01-10
  * @brief   hall回调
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
#include "drv_hall_cb.h"
#include <stdio.h>



typedef struct
{
	uint32_t u_capture_val;
	uint32_t v_capture_val;
	uint32_t w_capture_val;
	
	uint32_t u_th1_val;
	uint32_t u_th2_val;
	uint32_t v_th1_val;
	uint32_t v_th2_val;
	uint32_t w_th1_val;
	uint32_t w_th2_val;
	bool u_trg_sign;
	bool v_trg_sign;
	bool w_trg_sign;
	
	bool  u_sign;
	bool  v_sign;
	bool  w_sign;
}drv_hall_capture_t;
drv_hall_capture_t drv_hall_capture;

static void drv_hall_capture_sign_clear(void);
static void drv_hall_capture_reset(void);
static uint32_t drv_hall_u_capture_value(void);
static uint32_t drv_hall_v_capture_value(void);
static uint32_t drv_hall_w_capture_value(void);

hall_capture_unit_t hall_capture_unit = \
{
	.hall_capture_sign_clear_func = drv_hall_capture_sign_clear,
	.hall_capture_reset_func = drv_hall_capture_reset,
	.hall_u_capture_val_func = drv_hall_u_capture_value,
	.hall_v_capture_val_func = drv_hall_v_capture_value,
	.hall_w_capture_val_func = drv_hall_w_capture_value,
	.u_sign = &drv_hall_capture.u_sign,
	.v_sign = &drv_hall_capture.v_sign,
	.w_sign = &drv_hall_capture.w_sign,
};

/**
  ******************************************************************************
  * @brief  霍尔捕获标记清除
  * @param  None.
  * @retval None.
  ******************************************************************************/
static void drv_hall_capture_sign_clear(void)
{
	drv_hall_capture.u_sign = false;
	drv_hall_capture.v_sign = false;
	drv_hall_capture.w_sign = false;
}

/**
  ******************************************************************************
  * @brief  霍尔捕获参数复位
  * @param  None.
  * @retval None.
  ******************************************************************************/
static void drv_hall_capture_reset(void)
{
	memset(&drv_hall_capture, 0, sizeof(drv_hall_capture));
}

/**
  ******************************************************************************
  * @brief  霍尔u相捕获值获取
  * @param  None.
  * @retval None.
  ******************************************************************************/
static uint32_t drv_hall_u_capture_value(void)
{
	return drv_hall_capture.u_capture_val;
}

/**
  ******************************************************************************
  * @brief  霍尔v相捕获值获取
  * @param  None.
  * @retval None.
  ******************************************************************************/
static uint32_t drv_hall_v_capture_value(void)
{
	return drv_hall_capture.v_capture_val;
}

/**
  ******************************************************************************
  * @brief  霍尔w相捕获值获取
  * @param  None.
  * @retval None.
  ******************************************************************************/
static uint32_t drv_hall_w_capture_value(void)
{
	return drv_hall_capture.w_capture_val;
}

/**
  ******************************************************************************
  * @brief  gpt4回调函数 hall u相捕获：fsp工具配置
  * @param  p_args：回调参数接口
  * @retval None.
  ******************************************************************************/
void g_timer4_callback(timer_callback_args_t * p_args)
{
	/*hall u capture*/
	if(p_args->event == TIMER_EVENT_CAPTURE_B)
	{
	#if 0
		if(drv_hall_capture.u_trg_sign == false)
		{
			drv_hall_capture.u_th1_val = p_args->capture;
			drv_hall_capture.u_trg_sign = true;
			/*2个延都捕获到了值:180°电角度时间值，周期1us*/
			if(drv_hall_capture.u_th1_val != 0 && drv_hall_capture.u_th2_val != 0)
			{
				if(drv_hall_capture.u_th1_val >= drv_hall_capture.u_th2_val)
				{
					drv_hall_capture.u_capture_val = drv_hall_capture.u_th1_val - drv_hall_capture.u_th2_val;
				}
				else
				{
					drv_hall_capture.u_capture_val = 0xFFFFFFFF - drv_hall_capture.u_th2_val + drv_hall_capture.u_th1_val;
				}
//				drv_hall_capture.u_capture_val = drv_hall_capture.u_capture_val >> 2;
				drv_hall_capture.u_sign = true;
			}
		}
		else if(drv_hall_capture.u_trg_sign == true)
		{
			drv_hall_capture.u_th2_val = p_args->capture;
			drv_hall_capture.u_trg_sign = false;
			
			/*2个延都捕获到了值:180°电角度时间值，周期1us*/
			if(drv_hall_capture.u_th1_val != 0 && drv_hall_capture.u_th2_val != 0)
			{
				if(drv_hall_capture.u_th2_val >= drv_hall_capture.u_th1_val)
				{
					drv_hall_capture.u_capture_val = drv_hall_capture.u_th2_val - drv_hall_capture.u_th1_val;
				}
				else
				{
					drv_hall_capture.u_capture_val = 0xFFFFFFFF - drv_hall_capture.u_th1_val + drv_hall_capture.u_th2_val;
				}
//				drv_hall_capture.u_capture_val = drv_hall_capture.u_capture_val >> 2;
				drv_hall_capture.u_sign = true;
			}
		}
	#else
		drv_hall_capture.u_capture_val = p_args->capture;
		drv_hall_capture.u_sign = true;
	#endif	
		
		bsp_io_level_t hall_u;
		/*hall_u*/
		R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_11_PIN_05, &hall_u);//PB05
		R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_12, hall_u);//PD12:TEST1 IO
	}
}

/**
  ******************************************************************************
  * @brief  gpt5回调函数 hall v相 w相捕获：fsp工具配置
  * @param  p_args：回调参数接口
  * @retval None.
  ******************************************************************************/
void g_timer5_callback(timer_callback_args_t * p_args)
{
	/*hall v capture*/
	if(p_args->event == TIMER_EVENT_CAPTURE_A)
	{
	#if 0	
		if(drv_hall_capture.v_trg_sign == false)
		{
			drv_hall_capture.v_th1_val = p_args->capture;
			drv_hall_capture.v_trg_sign = true;
			/*2个延都捕获到了值:180°电角度时间值，周期1us*/
			if(drv_hall_capture.v_th1_val != 0 && drv_hall_capture.v_th2_val != 0)
			{
				if(drv_hall_capture.v_th1_val >= drv_hall_capture.v_th2_val)
				{
					drv_hall_capture.v_capture_val = drv_hall_capture.v_th1_val - drv_hall_capture.v_th2_val;
				}
				else
				{
					drv_hall_capture.v_capture_val = 0xFFFFFFFF - drv_hall_capture.v_th2_val + drv_hall_capture.v_th1_val;
				}
//				drv_hall_capture.v_capture_val = drv_hall_capture.v_capture_val >> 2;
				drv_hall_capture.v_sign = true;
			}
		}
		else if(drv_hall_capture.v_trg_sign == true)
		{
			drv_hall_capture.v_th2_val = p_args->capture;
			drv_hall_capture.v_trg_sign = false;
			
			/*2个延都捕获到了值:180°电角度时间值，周期1us*/
			if(drv_hall_capture.v_th1_val != 0 && drv_hall_capture.v_th2_val != 0)
			{
				if(drv_hall_capture.v_th2_val >= drv_hall_capture.v_th1_val)
				{
					drv_hall_capture.v_capture_val = drv_hall_capture.v_th2_val - drv_hall_capture.v_th1_val;
				}
				else
				{
					drv_hall_capture.v_capture_val = 0xFFFFFFFF - drv_hall_capture.v_th1_val + drv_hall_capture.v_th2_val;
				}
//				drv_hall_capture.v_capture_val = drv_hall_capture.v_capture_val >> 2;
				drv_hall_capture.v_sign = true;
			}
		}
	#else	
		drv_hall_capture.v_capture_val = p_args->capture;
		drv_hall_capture.v_sign = true;
	#endif
		bsp_io_level_t hall_v;
		/*hall_v*/
		R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_11_PIN_06, &hall_v);//PB06
		R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_13, hall_v);//PD13:TEST2 IO
	}
	/*hall w capture*/
	else if(p_args->event == TIMER_EVENT_CAPTURE_B)
	{
	#if 0		
		if(drv_hall_capture.w_trg_sign == false)
		{
			drv_hall_capture.w_th1_val = p_args->capture;
			drv_hall_capture.w_trg_sign = true;
			/*2个延都捕获到了值:180°电角度时间值，周期1us*/
			if(drv_hall_capture.w_th1_val != 0 && drv_hall_capture.w_th2_val != 0)
			{
				if(drv_hall_capture.w_th1_val >= drv_hall_capture.w_th2_val)
				{
					drv_hall_capture.w_capture_val = drv_hall_capture.w_th1_val - drv_hall_capture.w_th2_val;
				}
				else
				{
					drv_hall_capture.w_capture_val = 0xFFFFFFFF - drv_hall_capture.w_th2_val + drv_hall_capture.w_th1_val;
				}
				drv_hall_capture.w_sign = true;
//				drv_hall_capture.w_capture_val = drv_hall_capture.w_capture_val >> 2;
			}
		}
		else if(drv_hall_capture.w_trg_sign == true)
		{
			drv_hall_capture.w_th2_val = p_args->capture;
			drv_hall_capture.w_trg_sign = false;
			
			/*2个延都捕获到了值:180°电角度时间值，周期1us*/
			if(drv_hall_capture.w_th1_val != 0 && drv_hall_capture.w_th2_val != 0)
			{
				if(drv_hall_capture.w_th2_val >= drv_hall_capture.w_th1_val)
				{
					drv_hall_capture.w_capture_val = drv_hall_capture.w_th2_val - drv_hall_capture.w_th1_val;
				}
				else
				{
					drv_hall_capture.w_capture_val = 0xFFFFFFFF - drv_hall_capture.w_th1_val + drv_hall_capture.w_th2_val;
				}
//				drv_hall_capture.w_capture_val = drv_hall_capture.w_capture_val >> 2;
				drv_hall_capture.w_sign = true;
			}
		}
	#else	
		drv_hall_capture.w_capture_val = p_args->capture;
		drv_hall_capture.w_sign = true;
	#endif	
		bsp_io_level_t hall_w;
		/*hall_w*/
		R_IOPORT_PinRead(&g_ioport_ctrl, BSP_IO_PORT_11_PIN_06, &hall_w);//PB07
		R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_14, hall_w);//PD14:TEST3 IO
	}
}



/**
  * @}
  */
/******************* (C) COPYRIGHT 2024 PengLi ******END OF FILE******************/
