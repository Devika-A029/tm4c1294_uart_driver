/**
 * @file interrupt_tx.c
 *
 * @brief UART transmit interrupt example.
 *
 * Demonstrates UART TX interrupt handling
 * using callback mechanism.
 */

#include "uart.h"

/**
 * @brief TX interrupt callback function.
 *
 * This function is executed when the UART
 * transmit interrupt occurs.
 */
void TX_Callback(void)
{

    /* Prevent continuous TX interrupts */
    UART_DisableTxInterrupt();
}


/**
 * @brief Execute UART TX interrupt test.
 */
void InterruptTx_Test(void)
{
    /* Initialize UART0 */
    UART_Init();

    /* Register TX callback */
    UART_RegisterTxCallback(TX_Callback);

    /* Enable UART TX interrupt */
    UART_EnableTxInterrupt();

    /* Main loop does nothing.
       UART interrupt handles transmission */
    while(1)
    {
    }
}
