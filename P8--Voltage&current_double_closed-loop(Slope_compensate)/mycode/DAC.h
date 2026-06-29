#ifndef __DAC_H_
#define __DAC_H_

#include "common.h"
void DAC1_Init(void);
void DAC1_DMA(void);
void Set_compensate_slope(float Verror,float current_slope);
void change_adc(float v11);

#endif

