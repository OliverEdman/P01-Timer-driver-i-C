#include <avr/io.h>
#include <avr/interrupt.h>
#include "timer_hw.h"

// Vi berättar för hårdvaran att det finns en funktion i timer.c som heter timer_tick
extern void timer_tick(void);

void timer_hw_init(void) {
    /* Välj CTC-läge (Clear Timer on Compare)
       Det betyder att timern nollställer sig själv när den når ett visst värde.
       Vi sätter biten WGM01 i registret TCCR0A. */ 
    TCCR0A = (1 << WGM01);

    /* Sätter Prescaler till 64
       Vår processor kör i 16 000 000 Hz. 
       Genom att sätta CS01 och CS00 sänker vi farten så timern tickar i 250 000 Hz istället. */
    TCCR0B = (1 << CS01) | (1 << CS00);

    /*      (OCR0A)
       Vi vill ha ett interrupt varje 1 ms.
           250 000 Hz / 1000 ms = 250 steg.
       Vi skriver 249 (eftersom den börjar räkna på 0). */
    OCR0A = 249;
 
    /*   Aktivera interrupt
       Vi säger till processorn: "Skicka en signal varje gång du når 249" */
    TIMSK0 = (1 << OCIE0A);

    /*  globala interrupts
       Utan denna rad kommer processorn ignorera alla signaler från timern. */
    sei();
}

/**
 * funktionen (ISR) som anropas av hårdvaran 
 * exakt varje gång timern når 249.
 */

ISR(TIMER0_COMPA_vect) {
    
    //  elapsed_ms++ 
    timer_tick();
}