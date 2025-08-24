#ifndef __IO__CTRL__H__
#define __IO__CTRL__H__

#include "main.h"

#define ROW_MAX		6
#define COL_MAX		6
#define RSEL_MAX	4

void setRowPin(uint8_t rrow);
void setColPin(uint8_t ccol);
uint8_t setRowAndCol(uint8_t row, uint8_t col);
uint8_t selectRes(uint8_t rsel);
void resetAll(void);
#endif
