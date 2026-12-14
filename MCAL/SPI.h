/*
 * SPI.h
 *
 * Created: 7/12/2024 7:00:41 PM
 *  Author: Mo'men
 */ 

#ifndef SPI_H_
#define SPI_H_

// Define SPI pins
#define MOSI PB0
#define MISO PB1
#define SCK  PB2
#define SS   PB3

void SPI_Init(void);
void SPI_SendData(u8 data);
void ISR_SPI_Communication_SetCallBack(void (*LocalFptr)(void));

#endif /* SPI_H_ */