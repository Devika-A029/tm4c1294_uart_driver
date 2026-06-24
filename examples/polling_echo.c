/**
 * @file    polling_echo.c
 * @brief   UART polling-mode echo example.
 *
 * Test Objective:
 * Verify UART receive and transmit functionality using
 * a polling-based UART driver.
 *
 * Operation:
 * Any character received through UART0 is immediately
 * transmitted back to the host terminal.
 *
 * Expected Behavior:
 * Characters typed in the serial terminal should appear
 * back on the terminal as an echo.
 *
 * Terminal Configuration:
 * Baud Rate : 115200
 * Data Bits : 8
 * Parity    : None
 * Stop Bits : 1
 */

#include "uart.h"

void PollingEcho_Test(void)
{
    UINT8 data;

    /* Initialize UART0 peripheral */
    UART_Init();

    while(1)
    {
        /* Wait for incoming data and read received byte */
        data = UART_ReceiveChar();

        /* Send the received byte back to the terminal */
        UART_SendChar(data);
    }
}
