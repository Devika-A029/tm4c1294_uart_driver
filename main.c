#include "uart.h"
int main(void)
{
    UINT8 data;

    UART_Init();

    while(1)
    {
        data = UART_ReceiveChar();
        UART_SendChar(data);
    }
}
