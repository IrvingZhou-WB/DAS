
#include "main.h"
#include "acquire_sys.h"
#include "ads1256.h"
#include <stdio.h>
extern DMA_HandleTypeDef hdma_adc1;
extern ADC_HandleTypeDef hadc1;
extern ADC_HandleTypeDef hadc3;
#define VREFINT_CAL (*(uint16_t*)VREFINT_CAL_ADDR)
//this function do the init tasks, now it only gets the vref voltage
HAL_StatusTypeDef AcquireInit(process_t * process){
	HAL_StatusTypeDef status = HAL_OK;
	uint8_t i,j;
	// get the vref voltage 
	if(!process) {
		return HAL_ERROR;
	}
	for(i = 0; i < MAX_ROW; i++){
		for(j = 0; j < MAX_COL; j++){
			process->AdcData[i][j] = 0;
			//process->ADS1256_AdcData[i][j] = 0;
			process->Resistor[i][j] = 0;
			Sliding_Filter_Init(&process->sliding_filter_inst[i][j]);
		}
	}
	process->Count = 0;
	
//	ADC_ChannelConfTypeDef ChCofig;
//	ChCofig.Channel = ADC_CHANNEL_VREFINT;
//	ChCofig.Rank = ADC_REGULAR_RANK_1;
//	ChCofig.SamplingTime = ADC_SAMPLETIME_239CYCLES_5;
//	HAL_ADC_ConfigChannel(&hadc1,&ChCofig);
	while(HAL_ADCEx_Calibration_Start(&hadc3, ADC_SINGLE_ENDED)!=HAL_OK);
	HAL_Delay(1);
	HAL_ADC_Start (&hadc3);
	if(HAL_ADC_PollForConversion(&hadc3,10) == HAL_OK){
		process->CalValue = 3.f*(float)(VREFINT_CAL) / (float)HAL_ADC_GetValue(&hadc3);
	}

	return status;
}
static void adc_delay(int res){
	uint32_t i;
	if(0 == res){
		HAL_Delay(20);
	}
	else if (1 == res){
		HAL_Delay(5);
	}
	else if (2 == res){
		HAL_Delay(1);
	}
	else if (3 == res){
		for(i = 0;i<10000;i++){
			__NOP();
		};
	}
	else{
		for(i = 0;i<2000;i++){
			__NOP();
		};
	}
//HAL_Delay(10);
}

static float AcquireRes(process_t * process,ADC_HandleTypeDef * adc,uint8_t i,uint8_t j){
	float result=0;
	uint8_t channel;
	uint32_t datares;
	uint32_t data_ref;
	uint32_t single_res_sum=0;
	uint8_t res;
	int8_t	index;
	uint32_t single_res[16];
//	res = 0;
//	channel = 0x08;
//	selectRes(res);
//	adc_delay(res);
//	HAL_ADC_Start (adc);
//		if( HAL_ADC_PollForConversion(adc,10) == HAL_OK){
//			datares = HAL_ADC_GetValue(adc);
//			//result = 1.212 * process->AdcData[i][j] / (process->CalValue);
//		}
////	HAL_ADC_Start_DMA (adc,single_res,16);
////	if(__HAL_DMA_GET_FLAG(&hdma_adc1,DMA_FLAG_TC1) == HAL_OK){
////			for(int i=0;i<16;i++){
////				single_res_sum += single_res[i];
////			}
////			datares = single_res_sum / 16;
////			single_res_sum = 0;
////			__HAL_DMA_CLEAR_FLAG(&hdma_adc1,DMA_FLAG_TC1);
////		}
//	//datares_1256 = ADS1256_GetAdc(channel);
//	//if(datares_1256 & 0x800000)	datares_1256 = 0;
//	
//	if(datares < 512){
//		res = 1;
//		selectRes(res);
//		adc_delay(res);
//		HAL_ADC_Start (adc);
//		if( HAL_ADC_PollForConversion(adc,10) == HAL_OK){
//			datares = HAL_ADC_GetValue(adc);
//			//result = 1.212 * process->AdcData[i][j] / (process->CalValue);
//		}
//		//datares_1256 = ADS1256_GetAdc(channel);
//		//if(datares_1256 & 0x800000)	datares_1256 = 0;
//	}
//	
//	if(datares < 512){
//		res = 2;
//		selectRes(res);
//		adc_delay(res);
//		HAL_ADC_Start (adc);
//		if( HAL_ADC_PollForConversion(adc,10) == HAL_OK){
//			datares = HAL_ADC_GetValue(adc);
//			//result = 1.212 * process->AdcData[i][j] / (process->CalValue);
//		}
//		//datares_1256 = ADS1256_GetAdc(channel);
//		//if(datares_1256 & 0x800000)	datares_1256 = 0;
//	}
//	
//	if(datares < 512){
//		res = 3;
//		selectRes(res);
//		adc_delay(res);
//		HAL_ADC_Start (adc);
//		if( HAL_ADC_PollForConversion(adc,10) == HAL_OK){
//			datares = HAL_ADC_GetValue(adc);
//			//result = 1.212 * process->AdcData[i][j] / (process->CalValue);
//		}
//		
////		HAL_ADC_Start (adc);
////		if(__HAL_DMA_GET_FLAG(&hdma_adc1,DMA_FLAG_TC1) == HAL_OK){
////			datares = HAL_ADC_GetValue(adc);
////			//result = 1.212 * process->AdcData[i][j] / (process->CalValue);
////		}
//		//datares_1256 = ADS1256_GetAdc(channel);
//	}
//	//
//	//resetAll();
////	process->AdcData[i][j] = datares;
////	result = 1.212 * datares / (process->CalValue);

//	//process->ADS1256_AdcData[i][j] = datares_1256;
//	//if (datares_1256 & 0x800000) datares_1256 |= 0xFF000000;
//	//result = (((0.596047 * (datares_1256 ^ 0x800000)) - 5000000) / 1000000);
//	
	while(HAL_ADCEx_Calibration_Start(&hadc3, ADC_SINGLE_ENDED)!=HAL_OK);
	HAL_Delay(1);
	HAL_ADC_Start (&hadc3);
	if(HAL_ADC_PollForConversion(&hadc3,10) == HAL_OK){
		process->CalValue = 3.f*(float)(VREFINT_CAL) / (float)HAL_ADC_GetValue(&hadc3);
	}
  // **核心：从低到高的自动量程循环**
    // 从最低挡位(res=3)开始尝试
	res = 3;
    for (index = 3; index >= 0; index--) {
        selectRes(res);
        adc_delay(res); // 使用分级延时
        HAL_ADC_Start(adc);
        if (HAL_ADC_PollForConversion(adc, 10) == HAL_OK) {
            datares = HAL_ADC_GetValue(adc);
        }
      
        // **正确的判断逻辑：检查是否饱和**
        // 如果读数小于3890 (约满量程的95%)，说明这个量程是合适的，可以跳出循环
        if (datares < 13405) {
            break;
        }
		else{
			res--;
		}
        // 如果循环到res=0时仍然饱和，说明电阻超出了最大量程
    }
	if(res>3) res = 0;
	
	result = process->CalValue * (float)datares / 16384.0f;
//	switch(res){
//		case 0:	result = 3.3 * datares / 16384.0f;	break;
//		case 1: result = 3.3 * datares / 16384.0f;	break;
//		case 2: result = 3.3 * datares / 16384.0f;	break;
//		case 3: result = 3.3 * datares / 16384.0f;	break;
//		default:result = 0;break;
//	}
	
	if(result > 3.0f){
		result = 2.97f;
	}
	switch(res){
		case 0:	result =  3.0f * 1000000.0f / ((3.0f - result) * 10.0f);break;
		case 1: result =  3.0f * 100000.0f / ((3.0f - result) * 10.0f);break;
		case 2: result =  3.0f * 20000.0f / ((3.0f - result) * 10.0f);break;
		case 3: result =  3.0f * 2000.0f / ((3.0f - result) * 10.0f);break;
		default:result = 0;break;
	}
	
	return result;
}

HAL_StatusTypeDef AcquireProcess(process_t * process){
	HAL_StatusTypeDef status = HAL_OK;
	float temp;
	uint8_t i,j;
	if(!process) {
		status = HAL_ERROR;
	}
	for(i = 0; i < MAX_ROW; i++){
		setRowPin(i);
		for(j = 0; j < MAX_COL; j++){
			setColPin(j);
			//adc_delay();
//			HAL_ADC_Start (&hadc1);
//			if(HAL_ADC_PollForConversion(&hadc1,10) == HAL_OK){
//				process->AdcData[i][j] = HAL_ADC_GetValue(&hadc1);
//			}
//			HAL_ADC_Start (&hadc3);
//			if(HAL_ADC_PollForConversion(&hadc3,10) == HAL_OK){
//				process->CalValue = 3.0f * (uint32_t)0x676 / HAL_ADC_GetValue(&hadc3);
//			}
			temp = AcquireRes(process,&hadc1,i,j);
			process->Resistor[i][j] = Sliding_Filter_GetFilteredADC(&process->sliding_filter_inst[i][j],temp);
		}
	}
	process->Count++;
	return status;
}

void AcquirePrintInfo(process_t * process){
	uint8_t i,j;
	printf("CalValue is %d\n",process->CalValue);
	printf("CntValue is %d\n",process->Count);
	for(i = 0; i < MAX_ROW; i++){
		for(j = 0; j < MAX_COL; j++){
			printf("DataValue %d %d is %d\n",i,j,process->AdcData[i][j]);
		}
	}
}

static void processData(process_t * process,unsigned char *SerialData ){
	uint16_t sum=0;uint8_t i,j;
	SerialData[0] = 0xFF;
	SerialData[1] = 0x66;
	SerialData[2] = (process->Count & 0xFF00) >> 8;
	SerialData[3] = process->Count & 0x00FF;
	for(int i=4;i<(4 + MAX_ROW * MAX_COL * 2);i=i+2){
		int j = (i - 4) / 12 ;
		int z = (i - j * 12) /2 - 2;
		SerialData[i] 	= (process->AdcData[j][z] & 0xFF00) >> 8;
		SerialData[i+1] =  process->AdcData[j][z] & 0x00FF;
	}
	for(i = 0; i < MAX_ROW; i++){
		for(j = 0; j < MAX_COL; j++){
			sum+=process->AdcData[i][j];
		}
	}
	sum = sum + ((process->Count) & 0x00FF) + ( ((process->Count) & 0xFF00) >> 8);
	SerialData[(4 + MAX_ROW * MAX_COL * 2)] 	= (sum & 0xFF00) >> 8;
	SerialData[(4 + MAX_ROW * MAX_COL * 2) + 1] = sum & 0x00FF;
}
static int cnt=0;
void AcquireSend(process_t * process){
	uint8_t i,j;
	//unsigned char SerialData[6 + MAX_ROW * MAX_COL * 2];
	//processData(process,SerialData);
	for(i = 0; i < MAX_ROW; i++){
		for(j = 0; j < MAX_COL; j++){
			
			//printf("DataValue %d %d is %f\n",i,j,(process->Resistor[i][j]));
			if(i==MAX_ROW-1 && j==MAX_COL-1){
				printf("%f,\n",(process->Resistor[i][j]));
			}
			else{
				printf("%f,",(process->Resistor[i][j]));
			}
		}
	}
	//HAL_UART_Transmit(&huart1, SerialData, (6 + MAX_ROW * MAX_COL * 2) , 10);
}


	