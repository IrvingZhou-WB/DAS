
#include "sliding_filter.h"


HAL_StatusTypeDef Sliding_Filter_Init(s_sliding_filter * self)
{
	if(!self){
		return HAL_ERROR;
	}
	self->adc_buffer_index = 0;
	self->adc_sum = 0;
	self->filter_cnt = 0;
	for (uint8_t i=0;i<N;i++){
		self->adc_buffer[i] = 0;
	}
	return HAL_OK;
}

// 在每次ADC转换完成的回调函数中调用
static void AddToFilter(s_sliding_filter * self,float new_adc_value)
{
    // 从总和中减去最旧的数据
    self->adc_sum -= self->adc_buffer[self->adc_buffer_index];

    // 将新数据存入缓冲区
    self->adc_buffer[self->adc_buffer_index] = new_adc_value;

    // 将新数据加到总和中
    self->adc_sum += new_adc_value;

    // 索引循环
    self->adc_buffer_index = (self->adc_buffer_index + 1) % N;
}

// 获取滤波后的值
float Sliding_Filter_GetFilteredADC(s_sliding_filter * self,float new_adc_value)
{
	if(self->filter_cnt < N){
		AddToFilter(self,new_adc_value);
		self->filter_cnt++;
		return self->adc_sum / self->filter_cnt;
	}
	AddToFilter(self,new_adc_value);
    return self->adc_sum / N;
}

