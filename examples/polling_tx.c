/*
 * Test Objective:
 * Verify UART polling transmission functionality by sending
 * a periodic message over UART0.
 *
 * Expected Output:
 * HELLO
 * HELLO
 * HELLO
 * ...
 *
 * Terminal Configuration:
 *  Baud Rate : 115200
 *  Data Bits : 8
 *  Parity    : None
 *  Stop Bits : 1
 */
/*
 * @file    polling_tx.c
 * @brief   UART polling-mode transmission example.
 *
 * This example initializes UART0 and periodically transmits
 * the string "HELLO" using the polling-based UART driver.
 */

#include "uart.h"

int main(void)
{
    /* Initialize UART0 peripheral */
    UART_Init();

    while(1)
    {
        /* Transmit test message */
        UART_SendString("HELLO\r\n");
        /* Simple software delay */
        for(volatile int i=0;i<1000000;i++);
    }
}
