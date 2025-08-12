/**
  ******************************************************************************
  * @file    drv_hall_cb.h
  * @author  chengbb
  * @version V1.0
  * @date    2025-01-10
  * @brief   hall回调头文件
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
#ifndef __DRV_HALL_CB_H__
#define __DRV_HALL_CB_H__

#ifdef __cplusplus
extern "C" {
#endif

#include "hal_data.h"

typedef struct
{
	void (*hall_capture_sign_clear_func)(void);
	void (*hall_capture_reset_func)(void);
	uint32_t (*hall_u_capture_val_func)(void);
	uint32_t (*hall_v_capture_val_func)(void);
	uint32_t (*hall_w_capture_val_func)(void);
	
	const bool  *u_sign;
	const bool  *v_sign;
	const bool  *w_sign;
}hall_capture_unit_t;
extern hall_capture_unit_t hall_capture_unit;

#ifdef __cplusplus
}
#endif

#endif
	
/**
  * @}
  */
/******************* (C) COPYRIGHT 2024 PengLi ******END OF FILE******************/
