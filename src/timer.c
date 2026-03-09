#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer.h"

static volatile uint32_t systemTicks = 0;

ISR(TIMER1_COMPA_vect) {
    systemTicks++;
}

void timer1_init(void) {
    cli();

    TCCR1A = 0;
    TCCR1B = 0;

    TCCR1B |= (1 << WGM12); // Sets CTC mode
    TCCR1B |= (1 << CS11) | (1 << CS10); // Prescale 64
    OCR1A = 249; // 1ms @ 16MHz

    TIMSK1 |= (1 << OCIE1A); // Enable interupts

    sei();
}
/*
* Safely copy systemTicks() and reuse where else throughout the application 
*/
uint32_t timer_getTicks(void) {
    uint32_t copy;

    cli();
    copy = systemTicks;
    sei();

    return copy;
}
