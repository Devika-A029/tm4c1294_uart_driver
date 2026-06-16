//apis
#include "uart.h"
#include "sysctl_reg.h"
#include "types.h"
#include "uart_reg.h"
#include "gpio_reg.h"
/******************************************************************************
 * @brief Initialize UART0 for serial communication.
 *
 * Configuration:
 *  - UART0 peripheral
 *  - GPIOA pins PA0 (RX) and PA1 (TX)
 *  - 115200 baud
 *  - 8 data bits
 *  - No parity
 *  - 1 stop bit
 *  - FIFO disabled
 ******************************************************************************/
void UART_Init(){
    /* Enable clock for UART0 peripheral */
    SYSCTL->RCGCUART.BITS.R0 = 1;//Enable and provide a clock to UART module 0 in Run mode.
    /* Enable clock for GPIO Port A */
    SYSCTL->RCGCGPIO.BITS.R0 = 1;
    /* Wait until UART0 is ready for register access */
    while(SYSCTL->PRUART.BITS.R0 == 0);
    /* Wait until GPIOA is ready for register access */
    while(SYSCTL->PRGPIO.BITS.R0 == 0);
    /* Configure PA0 and PA1 for UART alternate function *//afsel
    GPIOA->AFSEL.BITS.AFSEL |= 0x03;
    /* Enable digital functionality on PA0 and PA1 */
    GPIOA->DEN.BITS.DEN |= 0x03;
    /* Select UART function for PA0 (U0RX) */
    GPIOA->PCTL.BITS.PMC0 = 1;
    /* Select UART function for PA1 (U0TX) */
    GPIOA->PCTL.BITS.PMC1 = 1;
    /* Disable UART before changing configuration registers */
    UART0->CTL.bits.UARTEN = 0;
    /*
       * Baud Rate Configuration
       *
       * Assuming:
       * System Clock = 16 MHz
       * Baud Rate    = 115200
       *
       * BRD = 16,000,000 / (16 × 115200)
       *     = 8.6805
       *
       * Integer Part    = 8
       * Fractional Part = 44
       */
    UART0->IBRD.bits.DIVINT=8;
    UART0->FBRD.bits.DIVFRAC=44;
    /* Configure frame format: 8-bit, no parity, 1 stop bit */
    UART0->LCRH.bits.WLEN = 3;
    UART0->LCRH.bits.PEN  = 0;
    UART0->LCRH.bits.STP2 = 0;
    /* Disable FIFO operation (single-byte buffering) */
    UART0->LCRH.bits.FEN  = 0;

    /* Select system clock as UART clock source */
    UART0->CC.bits.CS = 0;
    /* Enable UART transmitter */
    UART0->CTL.bits.TXE = 1;
    /* Enable UART receiver */
    UART0->CTL.bits.RXE = 1;
    /* Enable UART module */
    UART0->CTL.bits.UARTEN = 1;   
}

/******************************************************************************
 * @brief Transmit a single byte.
 *
 * @param data Byte to be transmitted.
 ******************************************************************************/
void UART_SendChar(UINT8 data){
    /* Wait until there is space available in the transmit FIFO */
    while (UART0->FR.bits.TXFF==1);
    /* Write byte to UART data register */
    UART0->DR.bits.DATA=data;
}
/******************************************************************************
 * @brief Receive a single byte.
 *
 * @return Received byte.
 ******************************************************************************/
UINT8 UART_ReceiveChar(void){
    /* Wait until at least one byte is available in the receive buffer */
     while(UART0->FR.bits.RXFE == 1);
     /* Return received byte */
    return UART0->DR.bits.DATA;

}
/******************************************************************************
 * @brief Transmit a null-terminated string.
 *
 * @param str Pointer to string buffer.
 ******************************************************************************/

void UART_SendString(const char *str){
    /* Continue transmission until null terminator is reached */
    while(*str != '\0')
    {
        UART_SendChar(*str);
        str++;
    }
}
