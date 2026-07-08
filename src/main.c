/*
 * main.c — minimal register-level LED blink for the EK-TM4C123GXL Launchpad.
 *
 * No driverlib: every register is written directly by its datasheet address
 * so the whole thing is readable without any TivaWare headers.
 */

#include <stdint.h>

/* --- System Control (RCC) --- */
#define SYSCTL_RCGCGPIO_R   (*(volatile uint32_t *)0x400FE608)
#define SYSCTL_RCGCGPIO_PF  (1u << 5)   /* Port F is peripheral bit 5 */

/* --- GPIO Port F (APB aperture, base 0x40025000) --- */
#define GPIO_PORTF_DATA_R   (*(volatile uint32_t *)0x400253FC) /* bits 1:0 masked via address */
#define GPIO_PORTF_DIR_R    (*(volatile uint32_t *)0x40025400)
#define GPIO_PORTF_DEN_R    (*(volatile uint32_t *)0x4002551C)

#define LED_RED             (1u << 1)  /* PF1 */

/* Crude busy-wait delay; the core runs on the default 16 MHz internal
 * oscillator at reset (no PLL/clock setup here), so this is not calibrated
 * to a precise time, just "long enough to see the LED blink". */
static void delay(volatile uint32_t count)
{
    while (count--) {
    }
}

int main(void)
{
    /* 1. Enable the clock to GPIO Port F before touching any of its
     *    registers, otherwise writes are ignored. */
    SYSCTL_RCGCGPIO_R |= SYSCTL_RCGCGPIO_PF;

    /* A few cycles' delay for the clock to actually start before we
     * access the peripheral. */
    delay(3);

    /* 2. Set PF1 (red LED) as an output. */
    GPIO_PORTF_DIR_R |= LED_RED;

    /* 3. Enable the digital function on PF1 (GPIO pins are analog/disabled
     *    by default; DEN must be set to use them as digital I/O). */
    GPIO_PORTF_DEN_R |= LED_RED;

    /* 4. Blink forever: LED is active-high, so writing the bit high turns
     *    it on. */
    while (1) {
        GPIO_PORTF_DATA_R |= LED_RED;
        delay(1600000);

        GPIO_PORTF_DATA_R &= ~LED_RED;
        delay(1600000);
    }
}
