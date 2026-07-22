#include "stm32f10x.h"                  // Device header
#include "MYI2C.h"
#include "Delay.h"
#include "OLED_Font.h"

#define OLED_ADDRESS		0x78
#define I2C_COMMAND_WRITE	0x00
#define I2C_COMMAND_READ	0x40

uint8_t OLED_Buffer[8][128];

void OLED_WriteCommand(uint8_t Command)
{
	MyI2C_Start();
	MyI2C_SendByte(OLED_ADDRESS);
	MyI2C_ReceiveAck();
	MyI2C_SendByte(I2C_COMMAND_WRITE);
	MyI2C_ReceiveAck();
	MyI2C_SendByte(Command);
	MyI2C_ReceiveAck();
	MyI2C_Stop();
}

void OLED_WriteData(uint8_t *Data,uint8_t Count)
{
	MyI2C_Start();
	MyI2C_SendByte(OLED_ADDRESS);
	MyI2C_ReceiveAck();
	MyI2C_SendByte(I2C_COMMAND_READ);
	MyI2C_ReceiveAck();
	for(uint8_t i=0;i<Count;i++)
	{
		MyI2C_SendByte(Data[i]);
		MyI2C_ReceiveAck();
	}
	MyI2C_Stop();
}

void OLED_Init()
{
	MyI2C_Init();
	Delay_ms(100);
	OLED_WriteCommand(0xAE);		//关闭显示
	
	OLED_WriteCommand(0xD5);		//设置时钟分频和振荡器频率
	OLED_WriteCommand(0x80);		//高四位设置时钟分频，低四位设置振荡器频率
	
	OLED_WriteCommand(0xA8);		//设置复用率（实际扫描行数）
	OLED_WriteCommand(0x3F);		//行数=0x3F+1=64
	
	OLED_WriteCommand(0xD3);		//设置显示偏移		
	OLED_WriteCommand(0x00);		//行偏移量为0
	
	OLED_WriteCommand(0x40);		//设置显示开始行（0x40~0x7F）
	
	OLED_WriteCommand(0xA1);		//设置列地址映射（屏幕镜像）
	
	OLED_WriteCommand(0xC8);		//设置行扫描方向为从63到0
	
	OLED_WriteCommand(0xDA);		//定义COM引脚与物理行的连接方式
	OLED_WriteCommand(0x12);		//查阅手册
	
	OLED_WriteCommand(0x81);		//设置对比度
	OLED_WriteCommand(0xCF);		//0~255
	
	OLED_WriteCommand(0xD9);		//设置充电周期
	OLED_WriteCommand(0xF1);		//高四位：预充电周期；低四位：放电周期
	
	OLED_WriteCommand(0xDB);		//设置VCOMH（OLED公共端电压）
	OLED_WriteCommand(0x30);		//根据实际情况选择（主要影响熄灭位）
	
	OLED_WriteCommand(0xA4);		//设置为RAM显示模式
	
	OLED_WriteCommand(0xA6);		//显示不反转（1位显示，0位熄灭）
	
	OLED_WriteCommand(0x8D);		//电荷泵设置（升压电路）
	OLED_WriteCommand(0x14);		//启用电荷泵（0x10禁用）
	
	OLED_WriteCommand(0xAF);		//开启显示
	
	Delay_ms(100);
}

void OLED_SetCursor(uint8_t X,uint8_t Page)
{
	OLED_WriteCommand(0x00 | (X & 0x0F));
	OLED_WriteCommand(0x10 | ((X & 0xF0) >> 4));
	OLED_WriteCommand(0xB0 | Page);
}

void OLED_Update()
{
	for(uint8_t i=0;i<8;i++)
	{
		OLED_SetCursor(0,i);
		OLED_WriteData(OLED_Buffer[i],128);
	}
}

void OLED_Clear()
{
	for(uint8_t i=0;i<8;i++)
	{
		for(uint8_t j=0;j<128;j++)
		{
			OLED_Buffer[i][j]=0x00;
		}
	}
}

void OLED_ShowChar(uint8_t row,uint8_t line,char Char)
{
	uint8_t i;
	for(i=0;i<8;i++)
	{
		OLED_Buffer[(row-1)*2][i+(line-1)*8]=OLED_F8x16[Char-' '][i];
	}
	for(i=8;i<16;i++)
	{
		OLED_Buffer[(row-1)*2+1][i+(line-1)*8-8]=OLED_F8x16[Char-' '][i];
	}
}

void OLED_ShowString(uint8_t row,uint8_t line,char *str)
{
	char *p=str;
	while(*p!='\0')
	{
		OLED_ShowChar(row,line,*p);
		line++;
		p++;
	}
}

uint16_t Pow(uint8_t num,uint8_t pow)
{
	uint16_t result=1;
	for(uint8_t i=0;i<pow;i++)
		result*=num;
	return result;
}

void OLED_ShowNum(uint8_t row,uint8_t line,uint16_t num,uint8_t length)
{
	for(uint8_t i=0;i<length;i++)
		OLED_ShowChar(row,line+i,(num/Pow(10,length-i-1))%10+'0');
}
/**
  * @brief  坐标排序，小的在前
  * @param  x1，x2
  * @retval 无
  */
void get_values(uint8_t *a,uint8_t *b)
{
	uint8_t temp;
	if(*a>*b)
	{
		temp=*b;
		*b=*a;
		*a=temp;
	}
}
/**
  * @brief  取坐标差绝对值
  * @param  value
  * @retval |value|
  */
void abs_value(int16_t *value)
{
	if(*value<0)
	{
		*value=-*value;
	}
}
/**
  * @brief  （已弃用）绘制直线
  * @param  x1,y1,x2,y2
  * @retval 无
  */
void OLED_DrawStraightLine(uint8_t x1,uint8_t y1,uint8_t x2,uint8_t y2)
{
	uint8_t page1,page2,offset1,offset2,i;

	get_values(&y1,&y2);
	page1=y1/8;				//匹配页地址
	page2=y2/8;
	offset1=y1-page1*8;		//获取y轴偏移量
	offset2=y2-page2*8;
	
	//设置x轴像素
	
	if(y1==y2)
	{
		get_values(&x1,&x2);
		for(i=x1;i<=x2;i++)
		{
			OLED_Buffer[page1][i]|=(0x01<<offset1);
		}
	}
	
	//设置y轴像素
	
	else if(x1==x2)
	{
		//点亮page1
		for(i=offset1;i<8;i++)
		{
			OLED_Buffer[page1][x1]|=0x01<<i;
		}
		//点亮中间页
		for(i=page1+1;i<page2;i++)
		{
			OLED_Buffer[i][x1]=0xFF;
		}
		//点亮page2
		for(i=0;i<offset2;i++)
		{
			OLED_Buffer[page2][x1]|=0x01<<i;
		}
	}
	
}
/**
  * @brief  画单个点
  * @param  x,y
  * @retval 无
  */
void OLED_PutPixel(uint8_t x,uint8_t y)
{
	uint8_t page=y/8;
	uint8_t offset=y-page*8;
	OLED_Buffer[page][x]|=(0x01<<offset);
}
/**
  * @brief  画线（直线或斜线）
  * @param  x1,y1,x2,y2
  * @retval 无
  */
void OLED_DrawLine(uint8_t x1,uint8_t y1,uint8_t x2,uint8_t y2)
{
	uint8_t temp,range,flag,i=0;
	int8_t X,Y,dir;
	int16_t dx,dy,D;
	int8_t *coordinate=&Y;
	int16_t *offset1=&dx;
	int16_t *offset2=&dy;
	//交换坐标
	if(x1 > x2)
    {
        temp=x2; x2=x1; x1=temp;
        temp=y2; y2=y1; y1=temp;
    }
	X=x1;
	Y=y1;
	dx=x2-x1;
	dy=y2-y1;
	//判断向上还是向下
	if(dy>=0)
		dir=1;
	else
		dir=-1;
	abs_value(&dy);
	//判断绘制方式是水平还是垂直
	if(dx>=dy)
	{
		range=dx; flag=0;
	}
	else
	{
		range=dy; flag=1;
		offset1=&dy; offset2=&dx;
	}
	//设置D初值
	D=2*(*offset2)-*offset1;
	//绘制斜线，基于Bresenham算法
	for(i=0;i<range+1;i++)
	{
		//判断水平或垂直画法，每次更新
		if(flag)
			Y=y1+i*dir;
		else
			X=x1+i;
		OLED_PutPixel(X,Y);
		if(D>0)
		{
			*coordinate+=dir;
			D-=2*(*offset1);
		}
		D+=2*(*offset2);
	}
}
