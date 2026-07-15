#include "Oscilloscope.h"

uint8_t time_step=1;

void Auto_TimeSet()
{
	switch((uint8_t)(Frequency/1000))
	{
		case 0:
		case 1:
		case 2:time_step=2;break;
		case 3:
		case 4:time_step=1;break;
	}
}
