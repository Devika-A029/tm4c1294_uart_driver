#include "uart.h"

void RX_Callback(UINT8 data)
{
    UART_SendChar(data);
}

void InterruptRx_Test(void)
{
    UART_Init();

    UART_RegisterRxCallback(RX_Callback);

    UART_EnableRxInterrupt();

    while(1)
    {
    }
}
