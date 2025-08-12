/*
*********************************************************************************************************
*
*	模块名称 :三角函数计算模块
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
#include "math_trigonometric.h"
#include <stdio.h>

//360°：Q15格式正弦表
static const int16_t sin_angle360_tab[128] = \
{
0,	    1608,   3212,   4808,   6393,   7962,   9512,   11039,
12539,  14010,  15446,  16846,  18204,  19519,  20787,  22005,
23170,  24279,  25329,  26319,  27245,  28105,  28898,  29621,
30273,  30852,  31356,  31785,  32137,  32412,  32609,  32728,
32767,  32728,  32609,  32412,  32137,  31785,  31356,  30852,
30273,  29621,  28898,  28105,  27245,  26319,  25329,  24279,
23170,  22005,  20787,  19519,  18204,  16846,  15446,  14010,
12539,  11039,  9512,   7962,   6393,   4808,   3212,   1608,
0,	    -1608,  -3212,  -4808,  -6393,  -7962,  -9512,  -11039,
-12539, -14010, -15446, -16846, -18204, -19519, -20787, -22005,
-23170, -24279, -25329, -26319, -27245, -28105, -28898, -29621,
-30273, -30852, -31356, -31785, -32137, -32412, -32609, -32728,
-32767, -32728, -32609, -32412, -32137, -31785, -31356, -30852,
-30273, -29621, -28898, -28105, -27245, -26319, -25329, -24279,
-23170, -22005, -20787, -19519, -18204, -16846, -15446, -14010,
-12539, -11039, -9512,  -7962,  -6393,  -4808,  -3212,  -1608
};


#define INDEX_DIFF_VALUE			(uint16_t)(65536 / (sizeof(sin_angle360_tab) / sizeof(int16_t)))
#define COS_INDEX_VALUE   			32    											//余弦索引偏移
#define SIN_COS_INDEX_MAX_VALUE		(sizeof(sin_angle360_tab) / sizeof(int16_t) - 1)//余弦索引最大值


typedef struct
{
	uint16_t x;
	uint16_t x1;
	uint16_t x2;
	int16_t y1;
	int16_t y2;

}math_linear_param_t;

math_unit_t math_unit;
 /*
 *********************************************************************************************************
 *	函 数 名: int16_t math_linear_interpolation(math_linear_param_t *l_p)
 *	功能说明:线性插值计算
 *	形    参: 
 *********************************************************************************************************
 */
int16_t math_linear_interpolation(math_linear_param_t *l_p)
{

	int16_t ret;
	ret = l_p->y1+(int16_t)(((uint16_t)(l_p->x - l_p->x1)*(int16_t)(l_p->y2-l_p->y1))/(uint16_t)(l_p->x2-l_p->x1));
	return ret;

}




/*
*********************************************************************************************************
*	函 数 名: 
*	功能说明:正弦值计算
*	形    参: 
*********************************************************************************************************
*/

void math_sin_cos_calculate(uint16_t theta)
{

//初始化计算结构体、索引值整数部分、余数部分
	uint16_t sin_index = 0;
	uint16_t cos_index = 0;
	uint16_t sin_index_remain = 0;
	math_linear_param_t math_linear_param = {0};

//计算索引值

	sin_index 		 = theta / INDEX_DIFF_VALUE;	//索引值整数
	sin_index_remain = theta % INDEX_DIFF_VALUE;	//索引值余数
	
	math_linear_param.x = theta;
	
//计算正余弦值，区分插值计算和直接取值
	if(sin_index_remain == 0)
	{
		math_unit.q15_sin = sin_angle360_tab[sin_index];
		
		cos_index = COS_INDEX_VALUE + sin_index;
		if(cos_index >SIN_COS_INDEX_MAX_VALUE)
		{
			cos_index = cos_index - (SIN_COS_INDEX_MAX_VALUE+1);
		
		}
		math_unit.q15_cos = sin_angle360_tab[cos_index];
	}
	else
	{
				/*sin值计算*/
		math_linear_param.y1 = sin_angle360_tab[sin_index];
		math_linear_param.x1 = sin_index * INDEX_DIFF_VALUE;
		
		cos_index = sin_index;  
		
		sin_index = sin_index + 1;
		if(sin_index > SIN_COS_INDEX_MAX_VALUE)
		{
			sin_index = sin_index - (SIN_COS_INDEX_MAX_VALUE + 1);
		}
		math_linear_param.y2 = sin_angle360_tab[sin_index];
		math_linear_param.x2 = sin_index * INDEX_DIFF_VALUE;
		
		/*线性插值法计算*/
		math_unit.q15_sin = math_linear_interpolation(&math_linear_param);
		
		
		/*cos值计算*/
		/*正弦和余弦相位差90°，索引偏差COS_INDEX_VALUE:32*/
		cos_index = cos_index + COS_INDEX_VALUE;
		if(cos_index > SIN_COS_INDEX_MAX_VALUE)
		{
			cos_index = cos_index - (SIN_COS_INDEX_MAX_VALUE + 1);
		}
		math_linear_param.y1 = sin_angle360_tab[cos_index];
		
		cos_index = cos_index + 1;
		if(cos_index > SIN_COS_INDEX_MAX_VALUE)
		{
			cos_index = cos_index - (SIN_COS_INDEX_MAX_VALUE + 1);
		}
		math_linear_param.y2 = sin_angle360_tab[cos_index];
		
		/*线性插值法计算*/
		math_unit.q15_cos = math_linear_interpolation(&math_linear_param);
	
	}
	#if 0
		R_DAC_Write (&g_dac0_ctrl, (uint16_t)(((float)math_unit.q15_cos / 32768.0f + 1.0f)/2.0f * 4095.0f));
		R_DAC_Write (&g_dac1_ctrl, (uint16_t)(((float)math_unit.q15_sin / 32768.0f + 1.0f)/2.0f * 4095.0f));
	#endif


}






