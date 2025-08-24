#ifndef __SLIDING_FILTER__H__
#define __SLIDING_FILTER__H__

#include "stm32g4xx_hal.h"

#define N 20 // 滤波深度，可以取8, 16, 32等，数值越大越平滑，但响应越慢
typedef struct s_sliding_filter
{
	float adc_buffer[N];
	uint8_t adc_buffer_index;
	float adc_sum ;
	uint8_t filter_cnt;
}	s_sliding_filter;

HAL_StatusTypeDef Sliding_Filter_Init(s_sliding_filter * self);

// 在每次ADC转换完成的回调函数中调用
static void AddToFilter(s_sliding_filter * self,float new_adc_value);

// 获取滤波后的值
float Sliding_Filter_GetFilteredADC(s_sliding_filter * self,float new_adc_value);

#endif
