#define F_CPU	8000000
#include <avr/io.h>
#include <avr/interrupt.h>
#include <util/delay.h>

#include "STDTYPES.h"
#include "TIMERS.h"
#include "SPI.h"
#include "EXI.h"
#include "SpeedAndDistance.h"

int main(void)
{
	TIMER0_Init();
	SPI_Init();
	EXI_Init();
	
	
	// Enable global interrupts
	GI_ENABLE();
	
	SpeedAndDistance_Init();
	TIMER0_SetInterrupt_ms(PERIODIC_TIME, SpeedAndDistance_Calculations);
	
	while (1) 
    {
			
    }
}
