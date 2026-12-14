/*
 * SPI.c
 *
 * Created: 7/12/2024 7:00:41 PM
 *  Author: Mo'men
 */ 

#include <avr/io.h>
#include <avr/interrupt.h>

#include "STDTYPES.h"
#include "SPI.h"

static void (*SPI_Fptr) (void) = NULLPTR;

void SPI_Init(void)
{
		// Set MOSI, SCK, and SS as outputs
		SET_BIT(DDRB, MOSI);
		SET_BIT(DDRB, SCK);
		SET_BIT(DDRB, SS);
		
		// Set MISO as input
		CLR_BIT(DDRB, MISO);

		// Enable  Three-wire mode (SPI)
		SET_BIT(USICR, USIWM0);
		CLR_BIT(USICR, USIWM1);
		
		SET_BIT(USICR, USICS1);
		CLR_BIT(USICR, USICS0); 
		SET_BIT(USICR, USICLK);
		
		// Toggle Clock Port Pin
		SET_BIT(USICR, USITC);
		
		// Set SS pin to be ground
		CLR_BIT(PORTB, SS); 
}

void SPI_SendData(u8 data)
{
	USIDR = data;
}

void ISR_SPI_Communication_SetCallBack(void (*LocalFptr)(void))
{
	SPI_Fptr = LocalFptr;
}

ISR(USI_OVF_vect)
{
	if(SPI_Fptr != NULLPTR)
	{
		SPI_Fptr();
	}
}