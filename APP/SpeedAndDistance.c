#include <avr/io.h>
#include <avr/interrupt.h>

#include "STDTYPES.h"
#include "EXI.h"
#include "SPI.h"
#include "SpeedAndDistance.h"

static u32 past_distance = 0;
static u32 present_distance = 0;

static volatile u8 trigger_counter = 0;
static volatile u32 cycles = 0;
static volatile u32 allcycles = 0;

COMMUNICATION_Data_t dataCalculated;

static u8 idxArray = 0;

void SpeedAndDistance_Init(void)
{	
	ISR_EXI_Calculations_SetCallBack(ISR_CyclesCalculations);
	ISR_SPI_Communication_SetCallBack(ISR_SPI_SendDataArray);
}

void SpeedAndDistance_Calculations(void)
{
	GI_DISABLE();
	
	DISTANCE_TRAVELLED();
	present_distance = dataCalculated.distance;
	VEHICLE_SPEED();	
	past_distance = present_distance;
	cycles = 0;
	
	GI_ENABLE();
	
	COMMUNICATION_StartSendDataToNano();
}

void ISR_SPI_SendDataArray(void)
{
	// Clear OVF interrupt flag
	CLR_BIT(USISR, USIOIF);
	
	SPI_SendData(dataCalculated.ArrayOfData[idxArray]);
	idxArray++;
	
	if(idxArray >= NUMBER_BYTES_SEND)
	{
		idxArray = 0;
		
		// Disable overflow interrupt
		CLR_BIT(USICR, USIOIE);
	}
}

void DISTANCE_TRAVELLED(void)
{
	dataCalculated.distance = (allcycles * CIRCUMFERENCE) / 100;	// in Meter
	
}

void VEHICLE_SPEED(void)
{
	// KM/H
	dataCalculated.speed = ((present_distance - past_distance) * 360);
}

void ISR_CyclesCalculations(void)
{
	trigger_counter++;
	if(trigger_counter >= 8)
	{
		allcycles++;
		cycles++;
		trigger_counter = 0;
	}
}

void COMMUNICATION_StartSendDataToNano(void)
{
	SPI_SendData(dataCalculated.ArrayOfData[idxArray]);
		
	// clear the counter
	USISR &= 0xF0;

	// Enable OverFlow Interrupt
	SET_BIT(USICR, USIOIE);
}