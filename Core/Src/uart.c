/*
 * uart.c - simple line-based UART driver for USART2 (register level)
 */

#include "uart.h"

/* ---------- Settings ---------- */
#define UART_BAUD       115200U
#define UART_PCLK1      32000000U   /* APB1 clock = 64 MHz / 2 (see main.c) */

#define TX_BUF_SIZE     512         /* total bytes waiting to be sent       */
#define RX_LINE_MAX     64          /* longest received line (incl. '\0')   */

/* ---------------------------------------------------------------- */
void Uart_Init(void)
{
    /* TODO */
}

/* ---------------------------------------------------------------- */
int Uart_SendLine(const char *line)
{
    (void)line;
    return -1;      /* TODO */
}

/* ---------------------------------------------------------------- */
int Uart_ReadLine(char *buf, int max_len)
{
    (void)buf;
    (void)max_len;
    return 0;       /* TODO */
}
