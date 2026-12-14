#ifndef TIMERS_H_
#define TIMERS_H_

#define TIMER0_SetTimer(value) (TCNT0 = value)
#define TIMER0_ReadTimer() (TCNT0)

void TIMER0_Init(void);
void TIMER0_OVF_InterruptEnable(void);
void TIMER0_OVF_InterruptDisable(void);
void TIMER0_SetInterrupt_ms(u16 time, void(*LocalFptr)(void));

#endif /* TIMERS_H_ */