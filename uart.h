/**
 * @file uart.h
 * @brief UART driver public API for TM4C1294 UART0 peripheral.
 *
 * Provides initialization, polling-based communication,
 * and interrupt-driven UART APIs.
 */

#ifndef UART_H
#define UART_H

#include "types.h"


/* Polling APIs */

/**
 * @brief Initialize UART0 peripheral.
 */
void UART_Init(void);


/**
 * @brief Transmit a single byte using polling.
 *
 * @param data Byte to transmit.
 */
void UART_SendChar(UINT8 data);


/**
 * @brief Transmit a null terminated string.
 *
 * @param str String to transmit.
 */
void UART_SendString(const char *str);


/**
 * @brief Receive a single byte using polling.
 *
 * @return Received byte.
 */
UINT8 UART_ReceiveChar(void);


/* RX Interrupt APIs */

/**
 * @brief Enable UART receive interrupt.
 */
void UART_EnableRxInterrupt(void);


/**
 * @brief Disable UART receive interrupt.
 */
void UART_DisableRxInterrupt(void);


/**
 * @brief Register RX callback function.
 *
 * @param callback Function called when data is received.
 */
void UART_RegisterRxCallback(void (*callback)(UINT8 data));


/* TX Interrupt APIs */

/**
 * @brief Enable UART transmit interrupt.
 */
void UART_EnableTxInterrupt(void);


/**
 * @brief Disable UART transmit interrupt.
 */
void UART_DisableTxInterrupt(void);


/**
 * @brief Register TX callback function.
 *
 * @param callback Function called when TX interrupt occurs.
 */
void UART_RegisterTxCallback(void (*callback)(void));


#endif /* UART_H */
