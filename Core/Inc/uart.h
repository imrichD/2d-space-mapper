/*
 * uart.h - simple line-based UART driver for USART2 (register level)
 *
 * Pins:  PA2 = TX, PA15 = RX  (ST-LINK virtual COM port on Nucleo-F303K8)
 * Setup: 115200 baud, 8 data bits, no parity, 1 stop bit
 *
 * Both functions are NON-BLOCKING: they return immediately.
 */

#ifndef INC_UART_H_
#define INC_UART_H_

#include "main.h"
#include <stdint.h>

/* Call once at startup (after SystemClock_Config). */
void Uart_Init(void);

/*
 * Queue one line for sending. The driver adds '\n' at the end,
 * so pass the text WITHOUT a newline, e.g. Uart_SendLine("SCAN_START");
 *
 * Returns  0 = line accepted (it will be sent in the background)
 *         -1 = not enough space in the buffer, nothing was queued
 *              (caller should try again later)
 */
int Uart_SendLine(const char *line);

/*
 * Get one received line, if there is one.
 * The line is copied into buf as a 0-terminated string, without '\n'.
 *
 * Returns length of the line (>= 1), or 0 if no complete line has arrived.
 * Call this often (e.g. every pass of the main loop), because only
 * ONE received line is stored at a time.
 */
int Uart_ReadLine(char *buf, int max_len);

#endif /* INC_UART_H_ */
