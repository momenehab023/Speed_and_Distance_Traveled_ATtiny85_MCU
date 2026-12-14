#ifndef EXI_H_
#define EXI_H_

// Define the pin for interrupt (using PCINT)
#define INTERRUPT_PIN	PB4

#define GI_ENABLE()		sei() 
#define GI_DISABLE()	cli() 


void EXI_Init(void);
void ISR_EXI_Calculations_SetCallBack(void(*LocalFptr)(void));

#endif /* EXI_H_ */