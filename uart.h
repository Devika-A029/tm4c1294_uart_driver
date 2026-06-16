#ifndef UART_H_
#define UART_H_

#include "types.h"

void UART_Init(void);/*initialization*/

void UART_SendChar(UINT8 data);/*transmission of one character*/

UINT8 UART_ReceiveChar(void);/*receive one character*/

void UART_SendString(const char *str);/*sent string */
#endif /*UART_H_*/