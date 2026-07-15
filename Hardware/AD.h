#ifndef __AD_H
#define __AD_H

extern uint16_t Dma_buffer[512];

void AD_Init();
void memcp(uint16_t Dma[],uint16_t Display[],uint16_t size);

#endif