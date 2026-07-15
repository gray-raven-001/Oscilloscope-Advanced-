#include "stm32f10x.h"                  // Device header
#include "Delay.h"
#include "OSCILLOSCOPE.h"
#include "MYPWM.h"

extern uint8_t OLED_Buffer[8][128];

int main()
{
	Oscilloscope_Init();
	MyPWM_Init();
	
	while(1)
	{
		Oscilloscope_Relod();
		Oscilloscope_Draw();
		Delay_ms(500);
	}
}
