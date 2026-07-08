/*
 * startup_gcc.c — Cortex-M4 startup code for TM4C123GH6PM.
 *
 * Provides the vector table, the Reset_Handler that sets up .data/.bss
 * before main() runs, and weak default handlers for every exception/IRQ
 * so the linker always finds a symbol for each vector table slot.
 */

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Symbols provided by linker.ld marking the flash/SRAM section boundaries. */
extern uint32_t _text;
extern uint32_t _etext;
extern uint32_t _data;
extern uint32_t _edata;
extern uint32_t _bss;
extern uint32_t _ebss;
extern uint32_t _stack_top;

/* main() may be defined in a .c or .cpp translation unit; either way it
 * has C linkage as far as the startup code is concerned. */
extern int main(void);

void Reset_Handler(void);
void Default_Handler(void);

/* Fault handlers are separated out from Default_Handler so you can set a
 * breakpoint on the specific one that fired while debugging. */
void NMI_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)  __attribute__((weak));
void MemManage_Handler(void)  __attribute__((weak));
void BusFault_Handler(void)   __attribute__((weak));
void UsageFault_Handler(void) __attribute__((weak));
void SVC_Handler(void)        __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)     __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)    __attribute__((weak, alias("Default_Handler")));

/* Tiva-specific peripheral interrupts. Only the first several are named;
 * anything beyond that in the vector table aliases straight to
 * Default_Handler since this project doesn't use those peripherals. */
void GPIOA_Handler(void)      __attribute__((weak, alias("Default_Handler")));
void GPIOB_Handler(void)      __attribute__((weak, alias("Default_Handler")));
void GPIOC_Handler(void)      __attribute__((weak, alias("Default_Handler")));
void GPIOD_Handler(void)      __attribute__((weak, alias("Default_Handler")));
void GPIOE_Handler(void)      __attribute__((weak, alias("Default_Handler")));
void UART0_Handler(void)      __attribute__((weak, alias("Default_Handler")));
void UART1_Handler(void)      __attribute__((weak, alias("Default_Handler")));
void SSI0_Handler(void)       __attribute__((weak, alias("Default_Handler")));
void I2C0_Handler(void)       __attribute__((weak, alias("Default_Handler")));

/*
 * Vector table. Must live in its own ".isr_vector" section so linker.ld can
 * place it at the very start of FLASH (the address the core fetches the
 * initial stack pointer and reset vector from out of reset).
 */
__attribute__((section(".isr_vector")))
void (* const g_pfnVectors[])(void) = {
    (void (*)(void))&_stack_top,   /* Initial stack pointer */
    Reset_Handler,                  /* Reset */
    NMI_Handler,                    /* NMI */
    HardFault_Handler,              /* Hard fault */
    MemManage_Handler,              /* MPU fault */
    BusFault_Handler,               /* Bus fault */
    UsageFault_Handler,             /* Usage fault */
    0, 0, 0, 0,                     /* Reserved */
    SVC_Handler,                    /* SVCall */
    DebugMon_Handler,                /* Debug monitor */
    0,                               /* Reserved */
    PendSV_Handler,                  /* PendSV */
    SysTick_Handler,                 /* SysTick */

    /* --- Tiva-specific IRQs (start of vendor IRQ range) --- */
    GPIOA_Handler,      /* 16: GPIO Port A */
    GPIOB_Handler,      /* 17: GPIO Port B */
    GPIOC_Handler,      /* 18: GPIO Port C */
    GPIOD_Handler,      /* 19: GPIO Port D */
    GPIOE_Handler,      /* 20: GPIO Port E */
    UART0_Handler,      /* 21: UART0 */
    UART1_Handler,      /* 22: UART1 */
    SSI0_Handler,       /* 23: SSI0 */
    I2C0_Handler,       /* 24: I2C0 */
    Default_Handler,    /* 25: PWM0 Fault (unused, everything past here
                            just falls through to Default_Handler) */
};

/*
 * Reset_Handler: the first code the CPU runs out of reset.
 *  1. Copy .data's initial values from flash (where they're stored, right
 *     after .text) into SRAM (where the running program reads/writes them).
 *  2. Zero .bss, since C requires zero-initialized statics to actually be
 *     zero at startup, and SRAM doesn't guarantee that on power-up.
 *  3. Call main(). It should never return, but if it does, loop forever
 *     rather than running off into undefined memory.
 */
void Reset_Handler(void)
{
    uint32_t *src, *dst;

    src = &_etext;
    for (dst = &_data; dst < &_edata; ) {
        *dst++ = *src++;
    }

    for (dst = &_bss; dst < &_ebss; ) {
        *dst++ = 0;
    }

    main();

    while (1) {
    }
}

/* Fault handlers: spin here so a debugger breakpoint lets you inspect the
 * fault status registers / stack frame right where things went wrong. */
void HardFault_Handler(void)
{
    while (1) {
    }
}

void MemManage_Handler(void)
{
    while (1) {
    }
}

void BusFault_Handler(void)
{
    while (1) {
    }
}

void UsageFault_Handler(void)
{
    while (1) {
    }
}

/* Catch-all for any interrupt without a specific handler. */
void Default_Handler(void)
{
    while (1) {
    }
}

#ifdef __cplusplus
}
#endif
