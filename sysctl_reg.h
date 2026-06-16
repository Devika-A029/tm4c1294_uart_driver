/******************************************************************************
 * @file    sysctl_reg.h
 * @brief   System Control (SYSCTL) register definitions.
 *
 * This file contains register structures and bitfield definitions
 * required for clock gating and peripheral readiness monitoring.
 *
 * Target Device:
 *      TM4C123GH6PM
 *
 ******************************************************************************/

#ifndef SYSCTL_REG_H
#define SYSCTL_REG_H
/*
 * SYSCTL Peripheral Base Address
 *
 * SYSCTL provides clock control, reset control,
 * peripheral status, and system configuration functions.
 */
#define SYSCTL_BASE_ADDRESS (0x400FE000U)
#define SYSCTL ((volatile SYSCTL_T *)SYSCTL_BASE_ADDRESS)

#include "types.h"
/*
 * Run Mode Clock Gating Control Register for UART Modules
 * Offset: 0x618
 *
 * Enables clock generation for UART peripherals during
 * normal run mode operation.
 *
 * Bit n:
 *      0 -> Clock disabled
 *      1 -> Clock enabled
 */
typedef union
{
    struct
    {
        UINT32 R0 : 1;
        UINT32 R1 : 1;
        UINT32 R2 : 1;
        UINT32 R3 : 1;
        UINT32 R4 : 1;
        UINT32 R5 : 1;
        UINT32 R6 : 1;
        UINT32 R7 : 1;
        UINT32 RESERVED : 24;
    }BITS;
    UINT32 all;

} RCGCUART_T;
/*
 * Run Mode Clock Gating Control Register for GPIO Modules
 * Offset: 0x608
 *
 * Controls clock distribution to GPIO peripherals.
 *
 * Software must enable the corresponding GPIO clock
 * before accessing GPIO registers.
 */
typedef union
{
    struct
    {
        UINT32 R0   : 1;
        UINT32 R1   : 1;
        UINT32 R2   : 1;
        UINT32 R3   : 1;
        UINT32 R4   : 1;
        UINT32 R5   : 1;
        UINT32 R6   : 1;
        UINT32 R7   : 1;
        UINT32 R8   : 1;    
        UINT32 R9   : 1;
        UINT32 R10   : 1;
        UINT32 R11   : 1;
        UINT32 R12   : 1;
        UINT32 R13   : 1;
        UINT32 R14   : 1;
        UINT32 RESERVED   : 17;
    }BITS;
    UINT32 all;
}RCGCGPIO_T;
/*
 * UART Peripheral Ready Register
 * Offset: 0xA18
 *
 * Indicates whether a UART peripheral has completed
 * its clock initialization sequence and is ready for
 * register access.
 *
 * Typical Usage:
 *
 *      SYSCTL->RCGCUART.BITS.R0 = 1;
 *
 *      while(SYSCTL->PRUART.BITS.R0 == 0)
 *      {
 *      }
 *
 */
typedef union
{
    struct
    {
        UINT32 R0       : 1;
        UINT32 R1       : 1;
        UINT32 R2       : 1;
        UINT32 R3       : 1;
        UINT32 R4       : 1;
        UINT32 R5       : 1;
        UINT32 R6       : 1;
        UINT32 R7       : 1;
        UINT32 RESERVED : 24;
        
    }BITS;
    UINT32 all;
}PRUART_T;
/*
 * GPIO Peripheral Ready Register
 * Offset: 0xA08
 *
 * Indicates whether a GPIO module is ready for
 * software access following clock enable.
 */
typedef union
{
    struct
    {
        UINT32 R0       : 1;
        UINT32 R1       : 1;
        UINT32 R2       : 1;
        UINT32 R3       : 1;
        UINT32 R4       : 1;
        UINT32 R5       : 1;
        UINT32 R6       : 1;
        UINT32 R7       : 1;
        UINT32 R8       : 1;
        UINT32 R9       : 1;
        UINT32 R10      : 1;
        UINT32 R11      : 1;
        UINT32 R12      : 1;
        UINT32 R13      : 1;
        UINT32 R14      : 1;
        
        UINT32 RESERVED : 17;
        
    }BITS;
    UINT32 all;
}PRGPIO_T;
/*
 * SYSCTL Register Map
 *
 * Only the registers required by the UART driver
 * are represented here.
 *
 * Reserved entries are used to preserve register
 * offsets exactly as defined in the device memory map.
 */
typedef struct
{
    UINT32 RESERVED0[386];
    RCGCGPIO_T RCGCGPIO;/* GPIO Run Mode Clock Gating Register */
    UINT32 RESERVED1[3];
    RCGCUART_T RCGCUART;/* UART Run Mode Clock Gating Register */
    UINT32 RESERVED2[251];
    PRGPIO_T PRGPIO; /* GPIO Peripheral Ready Register */
    UINT32 RESERVED3[3];
    PRUART_T PRUART;/* UART Peripheral Ready Register */

}SYSCTL_T;

#endif
