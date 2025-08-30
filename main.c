#ifndef __AVR_ATmega328P__
#define __AVR_ATmega328P__
#endif

#include <inttypes.h>

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;

#include <avr/io.h>
#include <avr/interrupt.h>
#include <avr/sleep.h>

u8 counter = 0;
u8 ticksPerSecond = 61;

// set D13 when timer0 overflows ticksPerSecond times
ISR(TIMER0_OVF_vect)
{
	counter++;
	if (counter == ticksPerSecond)
	{
		counter = 0;
		PORTB |= (1 << PB5);
	}
}

// clear D13 when timer0 matches compare value
ISR(TIMER0_COMPA_vect)
{
	PORTB &= ~(1 << PB5);
}

int main ()
{
	DDRB = DDRB | (1 << PB5); // Set pin 5 on Port B (aka digital 13) as output (1)

	TCNT0 = 0x0; // reset timer?
	TCCR0A = 0x0; // timer default mode
	TCCR0B |= _BV(CS02); // 1/1024 prescaler
	TCCR0B |= _BV(CS00); // 1/1024 prescaler

	OCR0A = 0x7f; // output compare value

	TIMSK0 |= _BV(TOIE0); // overflow interrupt enabled
	TIMSK0 |= _BV(OCIE0A); // compare match A interrupt enabled

	sei(); // enable interrupts

	for (;;)
	{
		sleep_mode(); // sleep until the next interrupt
	}

	return 0;
}

