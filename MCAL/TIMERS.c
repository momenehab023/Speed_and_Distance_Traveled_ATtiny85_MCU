#include <avr/io.h>
#include <avr/interrupt.h>

#include "STDTYPES.h"
#include "TIMERS.h"

static volatile u16 NofOverFlowtimer0 = 0;
static void(*Fptr_timer0)(void) = NULLPTR;

void TIMER0_Init(void)
{
	// Normal mode
	TCCR0A = 0x00;             
	TCCR0B = 0x00;
	
	// Configure Prescaller with 8
	CLR_BIT(TCCR0B, CS00);
	SET_BIT(TCCR0B, CS01);
	CLR_BIT(TCCR0B, CS02);
	
	SET_BIT(TCCR0B, FOC0A);
	SET_BIT(TCCR0B, FOC0B);
	
	// Enable Timer0 Interrupt
	// SET_BIT(TIMSK, TOIE0);

	// Zero the timer
	TIMER0_SetTimer(0);
}

void TIMER0_OVF_InterruptEnable(void)
{
	// Enable Timer0 Interrupt
	SET_BIT(TIMSK, TOIE0);
}

void TIMER0_OVF_InterruptDisable(void)
{
	// Enable Timer0 Interrupt
	CLR_BIT(TIMSK, TOIE0);
}

void TIMER0_SetInterrupt_ms(u16 time, void (*LocalFptr)(void))
{
	NofOverFlowtimer0 = time * 4;
	TIMER0_SetTimer(6);
	Fptr_timer0 = LocalFptr;
	TIMER0_OVF_InterruptEnable();
}

ISR (TIMER0_OVF_vect)
{
	static u16 counter = 0;
	counter++;
	
	if (counter >= NofOverFlowtimer0)
	{
		if(Fptr_timer0 != NULLPTR)
		{
			counter = 0;
			Fptr_timer0();
			//TIMER0_OC_InterruptDisable();
		}
	}
	TIMER0_SetTimer(6);
}