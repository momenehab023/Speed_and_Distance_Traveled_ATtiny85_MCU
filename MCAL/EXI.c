#include <avr/io.h>
#include <avr/interrupt.h>

#include "STDTYPES.h"
#include "EXI.h"

static void (*PCINT0_Fptr) (void) = NULLPTR;

void EXI_Init(void)
{
	// Set INTERRUPT_PIN as input
	CLR_BIT(DDRB, INTERRUPT_PIN);
	
	// Enable pull-up resistor on INTERRUPT_PIN
	SET_BIT(PORTB, INTERRUPT_PIN);

	// Enable pin change interrupt on INTERRUPT_PIN
	SET_BIT(PCMSK, INTERRUPT_PIN);
	
	// Enable pin change interrupts
	SET_BIT(GIMSK, PCIE);
}

void ISR_EXI_Calculations_SetCallBack(void(*LocalFptr)(void))
{
	PCINT0_Fptr = LocalFptr;
}

ISR(PCINT0_vect)
{
	if(PCINT0_Fptr != NULLPTR)
	{
		PCINT0_Fptr();
	}	
}