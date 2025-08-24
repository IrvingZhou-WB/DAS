#ifndef __ACQUIRE_SYS_H__
#define __ACQUIRE_SYS_H__

#include "stm32g4xx_hal.h"
#include "sliding_filter.h"
#define MAX_ROW 6
#define MAX_COL 6
typedef struct{
	uint16_t AdcData [MAX_ROW][MAX_COL];
	float Resistor [MAX_ROW][MAX_COL];
	float CalValue;
	uint16_t Count;
	s_sliding_filter sliding_filter_inst[MAX_ROW][MAX_COL];
} process_t;

HAL_StatusTypeDef AcquireInit(process_t * process);

HAL_StatusTypeDef AcquireProcess(process_t * process);
void AcquirePrintInfo(process_t * process);
void AcquireSend(process_t * process);
#endif
