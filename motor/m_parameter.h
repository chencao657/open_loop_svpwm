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

#ifndef __M_PARAMETER_H__
#define __M_PARAMETER_H__



#include "hal_data.h"



#define     EANGLE0     						0
#define     EANGLE30    						5461
#define     EANGLE60    						10922
#define     EANGLE90    						16384
#define     EANGLE120   						21845
#define     EANGLE150   						27306
#define     EANGLE180   						32768
#define     EANGLE210   						38229
#define     EANGLE240   						43690
#define     EANGLE270   						49151
#define     EANGLE300   						54613
#define     EANGLE330   						60074
#define     EANGLE360   						0

#define CW										0
#define CCW										1

#define LPF_Calc(Xin, Yout)						((Yout>>1)+(Yout>>2)+(Xin>>2))   	//Xn:in;

#define MOTOR_P									2		//电机极对数
#define MOTOR_MIN_SPEED							300		//电机最小转速
#define MOTOR_MAX_SPEED							2300	//电机最大转速
#define SPEED_HALL_TIME_CALCULATE(speed, p, us)	(uint32_t)(60000000.0f / ((float)speed * (float)us * 6.0f * (float)p))

#define MIN_SPEED_HALL_TIME_VALUE				SPEED_HALL_TIME_CALCULATE(MOTOR_MIN_SPEED, MOTOR_P, 1)
#define MAX_SPEED_HALL_TIME_VALUE				SPEED_HALL_TIME_CALCULATE(MOTOR_MAX_SPEED, MOTOR_P, 1)

#define MOTOR_HALL_STABILIZE_NUMBER				12				 //电机霍尔传感器稳定检测阈值

#define DANGEL_DIFF_CACULATE(us)					((uint32_t)(50.0f * 60.0f * 65536.0f / ((float)us * 360.0f)))
#define DANGEL_DIFF_VALUE							DANGEL_DIFF_CACULATE(1)	

#define HALL_VALUE_TIMEOUT_THRESHOLD_VALUE		(20 * 1000)	//霍尔值超时阈值  1000ms

#define PWM_PERIOD_T_VALUE   		(6000)  

#define BOOTSTRAP_BOOST_CHARGING_TIME			(200)

#define PHASE_CURRENT_OFFSET_TIME				(20 * 1000)      //1s

#define SPD_PID_CYCLE_TIME						(20 * 200)		 //200ms
#define	INC_SPD_RPM								100    			 //斜坡转速递增步进		
#define DEC_SPD_RPM								100 			 //斜坡减速递减步进
#define SET_IQ_MIN                      		20				 //最小Iq设定值
#define START_IQ                        		128   			 //启动运行阶段Iq

#define SQRT3DIV2  								56756  //sqrt3/2 * 65536 = 56755.84 ≈ 56756  //0.16格式
#define ONE_DIV_SQRT3							37837  //1/sqrt3 * 65536 ≈ 37837

#define DEAD_TIME 								240   		//2us  上升沿2us 下降沿2us
#define MIN_DUTY_VALUE							(DEAD_TIME)
#define MAX_DUTY_VALUE							((PWM_PERIOD_T_VALUE >> 1) - (DEAD_TIME + (DEAD_TIME >> 1)))

#define SPD_Q16_MIN_VALUE						512
#define SPD_Q16_MAX_VALUE						65535

#define M_MAX_VALUE								58982
#define M_MIN_VALUE								655


#endif


