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

#ifndef __DRV_LED_H__
#define __DRV_LED_H__


#include "hal_data.h"

#define LED_ON         0       //LED亮
#define LED_OFF        1       //LED灭

#define LED1_CTRL_ON() 		R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_08, BSP_IO_LEVEL_LOW)
#define LED2_CTRL_ON() 		R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_09, BSP_IO_LEVEL_LOW)
#define LED3_CTRL_ON() 		R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_10, BSP_IO_LEVEL_LOW)
#define LED4_CTRL_ON() 		R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_11, BSP_IO_LEVEL_LOW)

#define LED1_CTRL_OFF() 	R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_08, BSP_IO_LEVEL_HIGH) 
#define LED2_CTRL_OFF() 	R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_09, BSP_IO_LEVEL_HIGH) 
#define LED3_CTRL_OFF() 	R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_10, BSP_IO_LEVEL_HIGH) 
#define LED4_CTRL_OFF() 	R_IOPORT_PinWrite(&g_ioport_ctrl, BSP_IO_PORT_13_PIN_11, BSP_IO_LEVEL_HIGH)

typedef enum
{
	LED1 = 0,
	LED2,
	LED3,
	LED4
}led_num_e;

void drv_led_init(void);
void drv_led_ctrl(led_num_e num, uint8_t status);



#endif