
#include "uart.h"
#include "sysctl_reg.h"
#include "types.h"
#include "uart_reg.h"
#include "gpio_reg.h"
#include "nvic_reg.h"

#define UART0_INTERRUPT_NUM 5U

/*
 * Pointer to application RX callback function.
 * Stores the address of a user-defined function
 * that will be called when UART data is received.
 */
static void (*UART_RxCallback)(UINT8 data) = 0;
/*
 * Pointer to application TX callback function.
 * Stores the address of a user-defined function
 * that will be called when UART transmission is ready.
 */
static void (*UART_TxCallback)(void) = 0;
/*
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
    /*Configure PA0 and PA1 for UART alternate function */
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
/**
 * @brief Register a callback function for UART receive interrupts.
 *
 * Stores the address of an application-defined function
 * that will be called by the UART interrupt handler
 * whenever new data is received.
 *
 * @param callback Pointer to a function that takes
 *        the received byte as input.
 */
void UART_RegisterRxCallback(void (*callback)(UINT8 data))
{
    UART_RxCallback = callback;
}
/**
 * @brief Enable UART receive interrupt.
 *
 * Enables UART RX interrupt generation and
 * allows the NVIC to service UART0 interrupt requests.
 */
void UART_EnableRxInterrupt(void){
    /*Enable UART receive interrupt*/
    UART0->IM.bits.RXIM=1;
    /*Enable UART0 interrupt in NVIC*/
    NVIC->EN[UART0_INTERRUPT_NUM/32] |=(1U<<(UART0_INTERRUPT_NUM%32));
}
/**
 * @brief Disable UART receive interrupt.
 *
 * Disables UART RX interrupt generation and
 * disables UART0 interrupt handling in the NVIC.
 */
void UART_DisableRxInterrupt(void){
    /* Disable UART receive interrupt */
    UART0->IM.bits.RXIM = 0;
    /* Disable UART0 interrupt in NVIC */
    NVIC->DIS[UART0_INTERRUPT_NUM / 32] = (1U << (UART0_INTERRUPT_NUM % 32));
}

/**
 * @brief Enable UART transmit interrupt.
 */
void UART_EnableTxInterrupt(void)
{
    /* Enable UART transmit interrupt */
    UART0->IM.bits.TXIM = 1;

    /* Enable UART0 interrupt in NVIC */
    NVIC->EN[UART0_INTERRUPT_NUM / 32] |=
        (1U << (UART0_INTERRUPT_NUM % 32));
}
/**
 * @brief Disable UART transmit interrupt.
 */
void UART_DisableTxInterrupt(void)
{
    /* Disable UART transmit interrupt */
    UART0->IM.bits.TXIM = 0;

    /* Disable UART0 interrupt in NVIC */
    NVIC->DIS[UART0_INTERRUPT_NUM / 32] =
        (1U << (UART0_INTERRUPT_NUM % 32));
}
/**
 * @brief UART0 interrupt service routine.
 *
 * Handles UART receive and transmit interrupts.
 * Reads received data, clears interrupt flags,
 * and executes registered callback functions.
 */
void UART0_Handler(void)
{
    /* Check if UART receive interrupt occurred */
    if(UART0->MIS.bits.RXMIS)
    {
        UINT8 data = UART0->DR.bits.DATA;

        /* Clear RX interrupt flag */
        UART0->ICR.bits.RXIC = 1;

        /* Execute RX callback */
        if(UART_RxCallback != 0)
        {
            UART_RxCallback(data);
        }
    }

    /* Check if UART transmit interrupt occurred */
    if(UART0->MIS.bits.TXMIS)
    {
        /* Clear TX interrupt flag */
        UART0->ICR.bits.TXIC = 1;

        /* Execute TX callback */
        if(UART_TxCallback != 0)
        {
            UART_TxCallback();
        }
    }
}
/**
 * @brief Register a callback function for UART transmit interrupts.
 *
 * Stores the address of an application-defined function
 * that will be called by the UART interrupt handler
 * whenever a transmit interrupt occurs.
 *
 * @param callback Pointer to TX callback function.
 */
void UART_RegisterTxCallback(void (*callback)(void))
{
    UART_TxCallback = callback;
}
