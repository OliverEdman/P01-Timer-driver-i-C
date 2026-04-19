#ifndef TIMER_HW_H_
#define TIMER_HW_H_

/**
 * @file timer_hw.h
 * @brief Hårdvaruabstraktion för ATmega328P timers.
 */

/**
 * @brief Initierar den fysiska timern (Timer0) på ATmega328P.
 * * Konfigurerar timern i CTC-läge med en prescaler så att ett 
 * interrupt genereras exakt varje millisekund (1ms).
 */
void timer_hw_init(void);

#endif /* TIMER_HW_H_ */