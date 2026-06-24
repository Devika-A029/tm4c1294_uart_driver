#include "types.h"
/*
 * GPIO Port A base address
 * TM4C123GH6PM memory map:
 * GPIO Port A peripheral base = 0x40058000
 */
#define GPIOA_BASE_ADDRESS 0x40058000U
#define GPIOA ((volatile GPIOA_T *)GPIOA_BASE_ADDRESS)
/*
 * GPIO Alternate Function Select Register (GPIOAFSEL)
 *
 * Controls whether a GPIO pin operates as:
 *  - Standard GPIO function
 *  - Peripheral alternate function (UART, SSI, I2C, etc.)
 * Bit Value:
 *  0 -> GPIO Function
 *  1 -> Alternate Peripheral Function
 */
typedef union
{
    struct
    {
        UINT32 AFSEL    : 8;
        UINT32 RESERVED : 24;
    }BITS;

    UINT32 REG;

} GPIOAFSEL_T;
/*
 * GPIO Digital Enable Register (GPIODEN)
 *
 * Enables the digital I/O circuitry for each GPIO pin.
 *
 * Bit Value:
 *  0 -> Digital functionality disabled
 *  1 -> Digital functionality enabled
 *
 * Pins configured for UART communication must have
 * their digital functionality enabled.
 */
typedef union
{
    struct
    {
        UINT32 DEN      : 8;
        UINT32 RESERVED : 24;
    }BITS;

    UINT32 REG;

} GPIODEN_T;
/*
 * GPIO Port Control Register (GPIOPCTL)
 *
 * Selects the peripheral signal assigned to each pin
 * when Alternate Function mode is enabled.
 *
 * Each pin is controlled by a dedicated 4-bit field:
 *
 * PMC0 -> Pin 0
 * PMC1 -> Pin 1
 * ...
 * PMC7 -> Pin 7
 *
 * Example:
 *  UART0 RX (PA0) -> PMC0 = 0x1
 *  UART0 TX (PA1) -> PMC1 = 0x1
 */
typedef union
{
    struct
    {
        UINT32 PMC0 : 4;
        UINT32 PMC1 : 4;
        UINT32 PMC2 : 4;
        UINT32 PMC3 : 4;
        UINT32 PMC4 : 4;
        UINT32 PMC5 : 4;
        UINT32 PMC6 : 4;
        UINT32 PMC7 : 4;
    }BITS;
    UINT32 all;
}GPIOPCTL_T;
/*
 * GPIO Peripheral Register Map
 *
 * Only the registers required for UART0 pin configuration
 * are represented here.
 *
 * Reserved members are used to preserve the correct memory
 * offsets defined in the device reference manual.
 */
typedef struct
{
    UINT32 RESERVED0[264];
    GPIOAFSEL_T AFSEL;
    UINT32 RESERVED1[62];
    GPIODEN_T DEN;
    UINT32 RESERVED2[3];
    GPIOPCTL_T PCTL;   
}GPIOA_T;
