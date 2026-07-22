#include "stm32f10x.h"                  // Device header
#include "AD.h"
#include "OLED.h"
#include "Oscilloscope.h"
#include "DISPLAYCONTROLLER.h"

uint16_t Frequency,Period,Index;
uint16_t Display_Buffer[512];
uint16_t max;

void Oscilloscope_Init()
{
	OLED_Init();
	AD_Init();
}
/**
  * @brief  等待DMA传输完成后拷贝到显示缓冲区中，计算频率
  * @param  无
  * @retval 无
  */
void Oscilloscope_Relod()
{
	while(DMA_GetFlagStatus(DMA1_FLAG_TC1==RESET));
	DMA_Cmd(DMA1_Channel1,DISABLE);
	DMA_ClearFlag(DMA1_FLAG_TC1);
	memcp(Dma_buffer,Display_Buffer,512);
	DMA_SetCurrDataCounter(DMA1_Channel1,512);
	Frequency=Get_Freq();
}
/**
  * @brief  解析采样点最大值
  * @param  无
  * @retval 电压最大值
  */
uint16_t Get_Max()
{
	uint16_t max=0;
	for(uint16_t i=0;i<512;i++)
		if(Dma_buffer[i]>max)
			max=Dma_buffer[i];
	return max;
}
/**
  * @brief  取多个上升沿的时间平均值作为周期
  * @param  无
  * @retval 无
  */
void Get_Period()
{
	uint8_t j=0;
	uint16_t index[9]={0,0,0,0,0,0,0,0,0};
	max=Get_Max();
	for(uint16_t i=1;i<512;i++)
	{
		if(j<9)
		{
			if(Display_Buffer[i-1]<=max*0.5 && Display_Buffer[i]>=max*0.5)
			{index[j]=i;j++;}
		}
	}
	for(j=8;j>=0;j--)
	{
		if(index[j]!=0)
			break;
	}
	Period=(index[j]-index[0])/j*7;
	Index=index[0];
	j=0;
}
/**
  * @brief  求频率
  * @param  无
  * @retval 频率
  */
float Get_Freq()
{
	float Freq;
	Get_Period();
	Freq=(float)(1000.0/Period)*1000;
	return Freq;
}
/**
  * @brief  计算采样点显示行号
  * @param  缓冲区采样值
  * @retval 行号
  */
uint8_t Oscilloscope_GetRow(uint16_t buf)
{
	return (uint8_t)((float)buf/4096*3.3/5*64);
}
/**
  * @brief  将图像填入OLED缓冲区，刷新显示
  * @param  无
  * @retval 无
  */
void Oscilloscope_Draw()
{
	uint16_t f;
	uint8_t vpp=(uint8_t)(3.3/4096*max*10);
	DMA_Cmd(DMA1_Channel1,ENABLE);
	Auto_TimeSet();
	OLED_Clear();
	for(uint16_t i=Index;i<Index+128;i++)
	{
		OLED_PutPixel(i-Index,63-Oscilloscope_GetRow(Display_Buffer[Index+time_step*(i-Index)]));
		if((int)Display_Buffer[Index+time_step*(i-Index)]-(int)Display_Buffer[Index+time_step*(i-Index+1)]>600 || (int)Display_Buffer[Index+time_step*(i-Index)]-(int)Display_Buffer[Index+time_step*(i-Index+1)]<-600)
		{
			OLED_DrawLine(i-Index,63-Oscilloscope_GetRow(Display_Buffer[Index+time_step*(i-Index)]),i-Index,63-Oscilloscope_GetRow(Display_Buffer[Index+time_step*(i-Index+1)]));
		}
	}
	OLED_ShowString(1,1,"f:      KHz");
	f=(uint16_t)Frequency;
	OLED_ShowNum(1,3,f/1000,2);
	OLED_ShowChar(1,5,'.');
	OLED_ShowChar(1,14,'.');
	OLED_ShowChar(1,16,'v');
	OLED_ShowNum(1,6,f/100%10,1);
	OLED_ShowNum(1,7,f/10%10,1);
	OLED_ShowNum(1,8,f%10,1);
	OLED_ShowNum(1,13,vpp/10,1);
	OLED_ShowNum(1,15,vpp%10,1);
	OLED_Update();
}
