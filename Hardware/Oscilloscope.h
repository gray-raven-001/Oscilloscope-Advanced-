#include <stdint.h>

#ifndef __OSCILLOSCOPE_H
#define __OSCILLOSCOPE_H

extern uint16_t Frequency,max;

void Oscilloscope_Init();
void Oscilloscope_Relod();
void Oscilloscope_Draw();
float Get_Freq();

#endif