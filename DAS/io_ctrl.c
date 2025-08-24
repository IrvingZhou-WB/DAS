
#include "io_ctrl.h"
//#include "shell.h"
/**
  * @brief  Set the resistor array
  * @param  row: row to be detected
  * @param  col: col to be detected
  * @retval the current state of the selection, -1 when error
  */
  static void adc_delay(void){
	uint16_t i;
	for(i = 0;i<5000;i++){
		__NOP();
	};
}
  static void setRowReset(){
//	HAL_GPIO_WritePin(ROW0_GPIO_Port,ROW0_Pin,GPIO_PIN_SET); 
//	HAL_GPIO_WritePin(ROW1_GPIO_Port,ROW1_Pin,GPIO_PIN_SET); 
//	HAL_GPIO_WritePin(ROW2_GPIO_Port,ROW2_Pin,GPIO_PIN_SET);
  }
  
void setRowPin(uint8_t rrow){
	setRowReset();
		switch(rrow){
			case 0:
				HAL_GPIO_WritePin(ROW0_GPIO_Port,ROW0_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(ROW1_GPIO_Port,ROW1_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(ROW2_GPIO_Port,ROW2_Pin,GPIO_PIN_RESET);	
			break;
			case 1:
				HAL_GPIO_WritePin(ROW0_GPIO_Port,ROW0_Pin,GPIO_PIN_SET); 
				HAL_GPIO_WritePin(ROW1_GPIO_Port,ROW1_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(ROW2_GPIO_Port,ROW2_Pin,GPIO_PIN_RESET);	
			break;
			case 2:
				HAL_GPIO_WritePin(ROW0_GPIO_Port,ROW0_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(ROW1_GPIO_Port,ROW1_Pin,GPIO_PIN_SET); 
				HAL_GPIO_WritePin(ROW2_GPIO_Port,ROW2_Pin,GPIO_PIN_RESET);	
			break;
			case 3:
				HAL_GPIO_WritePin(ROW0_GPIO_Port,ROW0_Pin,GPIO_PIN_SET); 
				HAL_GPIO_WritePin(ROW1_GPIO_Port,ROW1_Pin,GPIO_PIN_SET); 
				HAL_GPIO_WritePin(ROW2_GPIO_Port,ROW2_Pin,GPIO_PIN_RESET);	
			break;
			case 4:
				HAL_GPIO_WritePin(ROW0_GPIO_Port,ROW0_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(ROW1_GPIO_Port,ROW1_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(ROW2_GPIO_Port,ROW2_Pin,GPIO_PIN_SET);	
			break;
			case 5:
				HAL_GPIO_WritePin(ROW0_GPIO_Port,ROW0_Pin,GPIO_PIN_SET); 
				HAL_GPIO_WritePin(ROW1_GPIO_Port,ROW1_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(ROW2_GPIO_Port,ROW2_Pin,GPIO_PIN_SET);	
			break;
			default: break;
		}	 
}

static void setColReset(){
//	HAL_GPIO_WritePin(COL0_GPIO_Port,COL0_Pin,GPIO_PIN_SET); 
//	HAL_GPIO_WritePin(COL1_GPIO_Port,COL1_Pin,GPIO_PIN_SET); 
//	HAL_GPIO_WritePin(COL2_GPIO_Port,COL2_Pin,GPIO_PIN_SET);
  }

void setColPin(uint8_t ccol){
	setColReset();
		switch(ccol){
			case 0:	
				HAL_GPIO_WritePin(COL0_GPIO_Port,COL0_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(COL1_GPIO_Port,COL1_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(COL2_GPIO_Port,COL2_Pin,GPIO_PIN_RESET);	
			break;
			case 1:		
				HAL_GPIO_WritePin(COL0_GPIO_Port,COL0_Pin,GPIO_PIN_SET); 
				HAL_GPIO_WritePin(COL1_GPIO_Port,COL1_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(COL2_GPIO_Port,COL2_Pin,GPIO_PIN_RESET);	
			break;
			case 2:
				HAL_GPIO_WritePin(COL0_GPIO_Port,COL0_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(COL1_GPIO_Port,COL1_Pin,GPIO_PIN_SET); 
				HAL_GPIO_WritePin(COL2_GPIO_Port,COL2_Pin,GPIO_PIN_RESET);	
			break;
			case 3:
				HAL_GPIO_WritePin(COL0_GPIO_Port,COL0_Pin,GPIO_PIN_SET); 
				HAL_GPIO_WritePin(COL1_GPIO_Port,COL1_Pin,GPIO_PIN_SET); 
				HAL_GPIO_WritePin(COL2_GPIO_Port,COL2_Pin,GPIO_PIN_RESET);	
			break;
			case 4:
				HAL_GPIO_WritePin(COL0_GPIO_Port,COL0_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(COL1_GPIO_Port,COL1_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(COL2_GPIO_Port,COL2_Pin,GPIO_PIN_SET);	
			break;
			case 5:
				HAL_GPIO_WritePin(COL0_GPIO_Port,COL0_Pin,GPIO_PIN_SET); 
				HAL_GPIO_WritePin(COL1_GPIO_Port,COL1_Pin,GPIO_PIN_RESET); 
				HAL_GPIO_WritePin(COL2_GPIO_Port,COL2_Pin,GPIO_PIN_SET);	
			break;
			default: break;
		}	 
}

uint8_t setRowAndCol(uint8_t row, uint8_t col){
		if( (row < ROW_MAX) && (col < COL_MAX) ){
			setRowReset();
			setColReset();
				switch(row){
					case 0:	setRowPin(0); break;
					case 1:	setRowPin(1); break;
					case 2:	setRowPin(2); break;
					case 3:	setRowPin(3); break;
					case 4:	setRowPin(4); break;
					case 5:	setRowPin(5); break;
					default: return -1; break;
				}
				switch(col){
					case 0:	setColPin(0); break;
					case 1:	setColPin(1); break;
					case 2:	setColPin(2); break;
					case 3:	setColPin(3); break;
					case 4:	setColPin(4); break;
					case 5:	setColPin(5); break;
					default: return -1; break;
				}
				return 0;
		}
		else{
				return -1;
		}
}
//SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0)|SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC), sRAC, setRowAndCol, set row and col);
/**
  * @brief  Select the feedback resistor
  * @param  rsel: which res to be selected, 0 1 2 3 represent each channal 
  * @retval the current state of the selection, -1 when error
  */

static void setResReset(){
//	HAL_GPIO_WritePin(RSEL0_GPIO_Port,RSEL0_Pin,GPIO_PIN_RESET); 
//	HAL_GPIO_WritePin(RSEL1_GPIO_Port,RSEL1_Pin,GPIO_PIN_RESET); 
//	HAL_GPIO_WritePin(RSEL2_GPIO_Port,RSEL2_Pin,GPIO_PIN_RESET); 
//	HAL_GPIO_WritePin(RSEL3_GPIO_Port,RSEL3_Pin,GPIO_PIN_RESET);
}

uint8_t selectRes(uint8_t rsel){
		if( rsel < RSEL_MAX ){
			setResReset();
			
			switch(rsel){
				case 0: 
						HAL_GPIO_WritePin(RSEL0_GPIO_Port,RSEL0_Pin,GPIO_PIN_SET); 
						HAL_GPIO_WritePin(RSEL1_GPIO_Port,RSEL1_Pin,GPIO_PIN_RESET); 
						HAL_GPIO_WritePin(RSEL2_GPIO_Port,RSEL2_Pin,GPIO_PIN_RESET); 
						HAL_GPIO_WritePin(RSEL3_GPIO_Port,RSEL3_Pin,GPIO_PIN_RESET); 
				break;
				case 1: 
						HAL_GPIO_WritePin(RSEL0_GPIO_Port,RSEL0_Pin,GPIO_PIN_RESET); 
						HAL_GPIO_WritePin(RSEL1_GPIO_Port,RSEL1_Pin,GPIO_PIN_SET); 
						HAL_GPIO_WritePin(RSEL2_GPIO_Port,RSEL2_Pin,GPIO_PIN_RESET); 
						HAL_GPIO_WritePin(RSEL3_GPIO_Port,RSEL3_Pin,GPIO_PIN_RESET); 
				break;
				case 2: 
						HAL_GPIO_WritePin(RSEL0_GPIO_Port,RSEL0_Pin,GPIO_PIN_RESET); 
						HAL_GPIO_WritePin(RSEL1_GPIO_Port,RSEL1_Pin,GPIO_PIN_RESET); 
						HAL_GPIO_WritePin(RSEL2_GPIO_Port,RSEL2_Pin,GPIO_PIN_SET); 
						HAL_GPIO_WritePin(RSEL3_GPIO_Port,RSEL3_Pin,GPIO_PIN_RESET); 
				break;
				case 3: 	
						HAL_GPIO_WritePin(RSEL0_GPIO_Port,RSEL0_Pin,GPIO_PIN_RESET); 
						HAL_GPIO_WritePin(RSEL1_GPIO_Port,RSEL1_Pin,GPIO_PIN_RESET); 
						HAL_GPIO_WritePin(RSEL2_GPIO_Port,RSEL2_Pin,GPIO_PIN_RESET); 
						HAL_GPIO_WritePin(RSEL3_GPIO_Port,RSEL3_Pin,GPIO_PIN_SET); 
				break;
				default:	return -1; break;
			}
			return 0;
		}
		else{
				return -1;
		}
}
//SHELL_EXPORT_CMD(SHELL_CMD_PERMISSION(0)|SHELL_CMD_TYPE(SHELL_TYPE_CMD_FUNC), sRes, selectRes, select res);

void resetAll(void){
	setRowReset();
	setColReset();
	setResReset();
}
