#ifndef __OLED_H
#define __OLED_H

void OLED_Init();
void OLED_SetCursor(uint8_t X,uint8_t Page);
void OLED_WriteData(uint8_t *Data,uint8_t Count);
void OLED_Clear();
void OLED_Update();
void OLED_DrawLine(uint8_t x1,uint8_t y1,uint8_t x2,uint8_t y2);
void OLED_DrawStraightLine(uint8_t x1,uint8_t y1,uint8_t x2,uint8_t y2);
void OLED_PutPixel(uint8_t x,uint8_t y);
void OLED_ShowChar(uint8_t row,uint8_t line,char Char);
void OLED_ShowString(uint8_t row,uint8_t line,char *str);
void OLED_ShowNum(uint8_t row,uint8_t line,uint16_t num,uint8_t length);

#endif