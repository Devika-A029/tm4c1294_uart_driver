#ifndef NVIC_REG_H_
#define NVIC_REG_H_

#include "types.h"

/*
 * NVIC Base Address
 */
#define NVIC_BASE_ADDR 0xE000E000U


/*
 * Nested Vectored Interrupt Controller (NVIC)
 *
 * Controls enabling and disabling of processor interrupts.
 */
typedef struct
{
    /*
     * Reserved space from offset 0x000 to 0x0FC
     */
    UINT32 RESERVED0[64];


    /*
     * Interrupt Set Enable Registers (EN0 - EN3)
     *
     * Enables interrupts 0 to 113.
     *
     * EN0: Interrupts 0  - 31
     * EN1: Interrupts 32 - 63
     * EN2: Interrupts 64 - 95
     * EN3: Interrupts 96 - 113
     */
    UINT32 EN[4];


    /*
     * Reserved space from offset 0x110 to 0x17C
     */
    UINT32 RESERVED1[28];


    /*
     * Interrupt Clear Enable Registers (DIS0 - DIS3)
     *
     * Disables interrupts 0 to 113.
     *
     * DIS0: Interrupts 0  - 31
     * DIS1: Interrupts 32 - 63
     * DIS2: Interrupts 64 - 95
     * DIS3: Interrupts 96 - 113
     */
    UINT32 DIS[4];

} NVIC_REGS_T;


/*
 * NVIC Register Access Pointer
 */
#define NVIC ((volatile NVIC_REGS_T *)NVIC_BASE_ADDR)


#endif /* NVIC_REG_H_ */
