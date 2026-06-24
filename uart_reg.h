#include "types.h"
#define UART0_BASE_ADDR 0x4000C000U     
#define UART0 ((volatile UART_REGS_T *)UART0_BASE_ADDR)
/* UART Data Register (UARTDR)
 *
 * Contains transmit/receive data and receive error status bits.
 */
typedef union{
    struct{
        UINT32 DATA     : 8;/*data transmitted or receiver [0:7]*/
        UINT32 FE       : 1;/*framing error*/
        UINT32 PE       : 1;/*parity error*/
        UINT32 BE       : 1;/*break error*/
        UINT32 OE       : 1;/*overrun error*/
        UINT32 RESERVED : 20;/*reserved bit*/
    }bits;
    UINT32 all;
}UARTDR_T;
/* UART Flag Register (UARTFR)
 *
 * Provides UART transmitter and receiver status information.
 */
typedef union{
    struct{
        UINT32 CTS      : 1;/*clear to send*/
        UINT32 DSR      : 1;/*data set ready*/
        UINT32 DCD      : 1;/*Data carrier detect*/
        UINT32 BUSY     : 1;/*UART busy*/
        UINT32 RXFE     : 1;/*receiver FIFO empty*/
        UINT32 TXFF     : 1;/*transmitter FIFO full*/
        UINT32 RXFF     : 1;/*receiver FIFO full*/
        UINT32 TXFE     : 1;/*transmitter FIFO empty*/
        UINT32 RI       : 1;/*ring indicator*/
        UINT32 RESERVED : 23;/*RESERVERD BITS*/         
    }bits;
    UINT32 all;
}UARTFR_T;
/* UART Integer Baud Rate Divisor Register (UARTIBRD)
 *
 * Stores the integer portion of the baud-rate divisor.
 */
typedef union{
    struct{
        UINT32 DIVINT   : 16;/*integer baud rate divisor*/
        UINT32 RESERVED : 16;/*RESERVED BITS*/
    }bits;
    UINT32 all;
}UARTIBRD_T;
/* UART Fractional Baud Rate Divisor Register (UARTFBRD)
 *
 * Stores the fractional portion of the baud-rate divisor.
 */
typedef union{
    struct{
        UINT32 DIVFRAC  : 6;/*fractional baud rate divisor*/
        UINT32 RESERVED : 26;/*RESERVED BITS*/
    }bits;
    UINT32 all;
}UARTFBRD_T;
/* UART Line Control Register (UARTLCRH)
 *
 * Configures frame format including:
 *  - Word length
 *  - FIFO enable
 *  - Parity configuration
 *  - Stop bits
 */
typedef union{
    struct{
        UINT32 BRK      : 1;/*uart sent break*/
        UINT32 PEN      : 1;/*parity enable*/
        UINT32 EPS      : 1;/*even parity bit*/
        UINT32 STP2     : 1;/*two stop bit select*/
        UINT32 FEN      : 1;/*UART enable FIFOs*/
        UINT32 WLEN     : 2;/*UART Word length*/
        UINT32 SPS      : 1;/*UART stick parity select*/
        UINT32 RESERVED : 24;/*two stop bit select*/

    }bits;
    UINT32 all;
}UARTLCRH_T;
/* UART Control Register (UARTCTL)
 *
 * Controls UART module operation including:
 *  - UART enable/disable
 *  - TX/RX enable
 *  - Hardware flow control
 *  - Loopback mode
 */
typedef union{
    struct{
        UINT32 UARTEN       : 1;/*uart enable*/
        UINT32 SIREN        : 1;/*uart SIR enable*/
        UINT32 SIRLP        : 1;/*uart SIR low power mode*/
        UINT32 SMART        : 1;/*smart card support*/
        UINT32 EOT          : 1;/*End of transmisson*/
        UINT32 HSE          : 1;/*high speed enable*/
        UINT32 RESERVED0     : 1;/*RESERVED BIT*/
        UINT32 LBE          : 1;/*look back enable*/
        UINT32 TXE          : 1;/*transmit enable*/
        UINT32 RXE          : 1;/*receive enable*/
        UINT32 DTR          : 1;/*data terminal ready*/
        UINT32 RTS          : 1;/*request to send*/
        UINT32 RESERVED1    : 2;/*reserved bit */
        UINT32 RTSEN        : 1;/*Enable request to send*/
        UINT32 CTSEN        : 1;/*enable clear to send*/
        UINT32 RESERVED2    : 16;/*RESERVED BIT*/
    }bits;
    UINT32 all;
}UARTCTL_T;
/* UART Interrupt Mask Register (UARTIM)
 *
 * Enables or disables specific UART interrupt sources.
 */
typedef union
{
    struct
    {
        UINT32 RIIM      : 1;  /* Ring indicator interrupt mask */
        UINT32 CTSIM     : 1;  /* CTS modem interrupt mask */
        UINT32 DCDIM     : 1;  /* Data carrier detect interrupt mask */
        UINT32 DSRIM     : 1;  /* DSR modem interrupt mask */
        UINT32 RXIM      : 1;  /* Receive interrupt mask */
        UINT32 TXIM      : 1;  /* Transmit interrupt mask */
        UINT32 RTIM      : 1;  /* Receive timeout interrupt mask */
        UINT32 FEIM      : 1;  /* Framing error interrupt mask */
        UINT32 PEIM      : 1;  /* Parity error interrupt mask */
        UINT32 BEIM      : 1;  /* Break error interrupt mask */
        UINT32 OEIM      : 1;  /* Overrun error interrupt mask */
        UINT32 EOTIM     : 1;  /* End of transmission interrupt mask */
        UINT32 BIT9IM    : 1;  /* 9-bit mode interrupt mask */
        UINT32 RESERVED0 : 3;  /* Bits 13-15 reserved */
        UINT32 DMARXIM   : 1;  /* DMA receive interrupt mask */
        UINT32 DMATXIM   : 1;  /* DMA transmit interrupt mask */
        UINT32 RESERVED1 : 14; /* Bits 18-31 reserved */
    } bits;

    UINT32 all;

} UARTIM_T;
/*
 * UART Raw Interrupt Status Register (UARTRIS)
 *
 * Provides the current raw status of UART interrupt events,
 * regardless of whether the interrupts are enabled.
 */
typedef union
{
    struct
    {
        UINT32 RIRIS      : 1;  /* Ring indicator raw interrupt status */
        UINT32 CTSRIS     : 1;  /* CTS modem raw interrupt status */
        UINT32 DCDRIS     : 1;  /* Data carrier detect raw interrupt status */
        UINT32 DSRRIS     : 1;  /* Data set ready raw interrupt status */
        UINT32 RXRIS      : 1;  /* Receive raw interrupt status */
        UINT32 TXRIS      : 1;  /* Transmit raw interrupt status */
        UINT32 RTRIS      : 1;  /* Receive timeout raw interrupt status */
        UINT32 FERIS      : 1;  /* Framing error raw interrupt status */
        UINT32 PERIS      : 1;  /* Parity error raw interrupt status */
        UINT32 BERIS      : 1;  /* Break error raw interrupt status */
        UINT32 OERIS      : 1;  /* Overrun error raw interrupt status */
        UINT32 EOTRIS     : 1;  /* End of transmission raw interrupt status */
        UINT32 BIT9RIS    : 1;  /* 9-bit mode raw interrupt status */
        UINT32 RESERVED0  : 3;  /* Bits 13-15 reserved */
        UINT32 DMARXRIS   : 1;  /* DMA receive raw interrupt status */
        UINT32 DMATXRIS   : 1;  /* DMA transmit raw interrupt status */
        UINT32 RESERVED1  : 14; /* Bits 18-31 reserved */
    }bits;
    UINT32 all;
}UARTRIS_T;

/*
 * UART Masked Interrupt Status Register (UARTMIS)
 *
 * Provides the current status of UART interrupts
 * that are enabled in the interrupt mask register.
 */
typedef union
{
    struct
    {
        UINT32 RIMIS      : 1;  /* Ring indicator masked interrupt status */
        UINT32 CTSMIS     : 1;  /* CTS modem masked interrupt status */
        UINT32 DCDMIS     : 1;  /* Data carrier detect masked interrupt status */
        UINT32 DSRMIS     : 1;  /* Data set ready masked interrupt status */
        UINT32 RXMIS      : 1;  /* Receive masked interrupt status */
        UINT32 TXMIS      : 1;  /* Transmit masked interrupt status */
        UINT32 RTMIS      : 1;  /* Receive timeout masked interrupt status */
        UINT32 FEMIS      : 1;  /* Framing error masked interrupt status */
        UINT32 PEMIS      : 1;  /* Parity error masked interrupt status */
        UINT32 BEMIS      : 1;  /* Break error masked interrupt status */
        UINT32 OEMIS      : 1;  /* Overrun error masked interrupt status */
        UINT32 EOTMIS     : 1;  /* End of transmission masked interrupt status */
        UINT32 BIT9MIS    : 1;  /* 9-bit mode masked interrupt status */

        UINT32 RESERVED0  : 3;  /* Bits 13-15 reserved */

        UINT32 DMARXMIS   : 1;  /* DMA receive masked interrupt status */
        UINT32 DMATXMIS   : 1;  /* DMA transmit masked interrupt status */

        UINT32 RESERVED1  : 14; /* Bits 18-31 reserved */

    } bits;

    UINT32 all;

} UARTMIS_T;
/*
 * UART Interrupt Clear Register (UARTICR)
 *
 * Clears UART interrupt status flags by writing a 1
 * to the corresponding interrupt clear bit.
 */
typedef union
{
    struct
    {
        UINT32 RIMIC      : 1;  /* Ring indicator interrupt clear */
        UINT32 CTSMIC     : 1;  /* CTS modem interrupt clear */
        UINT32 DCDMIC     : 1;  /* Data carrier detect interrupt clear */
        UINT32 DSRMIC     : 1;  /* Data set ready interrupt clear */
        UINT32 RXIC       : 1;  /* Receive interrupt clear */
        UINT32 TXIC       : 1;  /* Transmit interrupt clear */
        UINT32 RTIC       : 1;  /* Receive timeout interrupt clear */
        UINT32 FEIC       : 1;  /* Framing error interrupt clear */
        UINT32 PEIC       : 1;  /* Parity error interrupt clear */
        UINT32 BEIC       : 1;  /* Break error interrupt clear */
        UINT32 OEIC       : 1;  /* Overrun error interrupt clear */
        UINT32 EOTIC      : 1;  /* End of transmission interrupt clear */
        UINT32 BIT9IC     : 1;  /* 9-bit mode interrupt clear */

        UINT32 RESERVED0  : 3;  /* Bits 13-15 reserved */

        UINT32 DMARXIC    : 1;  /* DMA receive interrupt clear */
        UINT32 DMATXIC    : 1;  /* DMA transmit interrupt clear */

        UINT32 RESERVED1  : 14; /* Bits 18-31 reserved */

    } bits;

    UINT32 all;

} UARTICR_T;


/* UART Clock Configuration Register (UARTCC)
 *
 * Selects the clock source used by the UART baud-rate generator.
 */
typedef union
{
    struct
    {
        UINT32 CS         : 4;/*UART Baud Clock Source*/
        UINT32 RESERVED   : 28;/*RESERVED*/

    } bits;

    UINT32 all;

} UARTCC_T;

typedef struct
{
    UARTDR_T DR;                     /* UART Data Register - 0x000 */
    volatile UINT32 RSR;                   /* UART Receive Status Register - 0x004 */

    UINT32 RESERVED0[4];             /* Reserved - 0x008 to 0x017 */

    UARTFR_T FR;                     /* UART Flag Register - 0x018 */

    UINT32 RESERVED1[1];             /* Reserved - 0x01C to 0x01F */

    volatile UINT32 ILPR;                 /* UART IrDA Low-Power Register - 0x020 */
    UARTIBRD_T IBRD;                 /* UART Integer Baud-Rate Divisor - 0x024 */
    UARTFBRD_T FBRD;                 /* UART Fractional Baud-Rate Divisor - 0x028 */
    UARTLCRH_T LCRH;                 /* UART Line Control Register - 0x02C */
    UARTCTL_T CTL;                   /* UART Control Register - 0x030 */

    volatile UINT32 IFLS;                 /* UART Interrupt FIFO Level Select - 0x034 */
    UARTIM_T IM;                     /* UART Interrupt Mask Register - 0x038 */
    UARTRIS_T RIS;                   /* UART Raw Interrupt Status Register - 0x03C */
    UARTMIS_T MIS;                   /* UART Masked Interrupt Status Register - 0x040 */
    UARTICR_T ICR;                   /* UART Interrupt Clear Register - 0x044 */
    volatile UINT32 DMACTL;             /* UART DMA Control Register - 0x048 */

    UINT32 RESERVED2[22];            /* Reserved - 0x04C to 0x0A3 */

    volatile UINT32 BIT9ADDR;         /* UART 9-Bit Self Address Register - 0x0A4 */
    volatile UINT32 BIT9AMASK;       /* UART 9-Bit Self Address Mask Register - 0x0A8 */

    UINT32 RESERVED3[965];           /* Reserved - 0x0AC to 0xFBF */

    volatile UINT32 PP;                     /* UART Peripheral Properties Register - 0xFC0 */

    UINT32 RESERVED4[1];             /* Reserved - 0xFC4 to 0xFC7 */

    UARTCC_T CC;                     /* UART Clock Configuration Register - 0xFC8 */

    UINT32 RESERVED5[1];             /* Reserved - 0xFCC to 0xFCF */

    volatile UINT32 PERIPHID4;       /* UART Peripheral ID4 Register - 0xFD0 */
    volatile UINT32 PERIPHID5;       /* UART Peripheral ID5 Register - 0xFD4 */
    volatile UINT32 PERIPHID6;       /* UART Peripheral ID6 Register - 0xFD8 */
    volatile UINT32 PERIPHID7;       /* UART Peripheral ID7 Register - 0xFDC */

    volatile UINT32 PERIPHID0;       /* UART Peripheral ID0 Register - 0xFE0 */
    volatile UINT32 PERIPHID1;       /* UART Peripheral ID1 Register - 0xFE4 */
    volatile UINT32 PERIPHID2;       /* UART Peripheral ID2 Register - 0xFE8 */
    volatile UINT32 PERIPHID3;       /* UART Peripheral ID3 Register - 0xFEC */

    volatile UINT32 PCELLID0;         /* UART PrimeCell ID0 Register - 0xFF0 */
    volatile UINT32 PCELLID1;         /* UART PrimeCell ID1 Register - 0xFF4 */
    volatile UINT32 PCELLID2;         /* UART PrimeCell ID2 Register - 0xFF8 */
    volatile UINT32 PCELLID3;         /* UART PrimeCell ID3 Register - 0xFFC */

} UART_REGS_T;

