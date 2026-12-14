#include <avr/io.h>
#include <avr/interrupt.h>

// Define I2C slave address
#define SLAVE_ADDRESS 0x08

// Global variables
volatile uint8_t received_data;

void USI_I2C_init(void) {
	// Set SCL and SDA as input
	DDRB &= ~(1 << PB0) & ~(1 << PB2);
	
	// Enable pull-up resistors on SCL and SDA
	PORTB |= (1 << PB0) | (1 << PB2);
	
	// Set USI to Two-wire mode, no USI Counter overflow hold
	USICR = (1 << USIWM1) | (1 << USIWM0);
	
	// Set default starting conditions for USI I2C mode
	USISR = (1 << USISIF) | (1 << USIOIF) | (1 << USIPF) | (1 << USIDC);
	
	// Enable USI Overflow Interrupt
	USICR |= (1 << USIOIE);
	
	// Global interrupt enable
	sei();
}

// ISR(USI_OVF_vect) {
// 	
// 	static uint8_t i2c_state = 0;
// 	
// 	switch (i2c_state) {
// 		case 0: // Address mode
// 		if ((USIDR >> 1) == SLAVE_ADDRESS) 
// 		{
// 			i2c_state = 1;
// 			USISR = (1 << USIOIF); // Clear overflow flag
// 		} 
// 		else 
// 		{
// 			i2c_state = 0;
// 			USISR = (1 << USISIF) | (1 << USIOIF); // Reset USI
// 		}
// 		break;
// 		case 1: // Data mode
// 		received_data = USIDR;
// 		i2c_state = 0;
// 		USISR = (1 << USISIF) | (1 << USIOIF); // Reset USI
// 		break;
// 	}
// }