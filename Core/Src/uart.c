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
    RCC->AHBENR |= RCC_AHBENR_GPIOAEN;
    RCC->APB1ENR |= RCC_APB1ENR_USART2EN;

    GPIOA->MODER &= ~((3U << (2 * 2)) | (3U << (15 * 2)));
    GPIOA->MODER |= ((2U << (2 * 2)) | (2U << (15 * 2)));

    GPIOA->AFR[0] &= ~(0xFU << (2  * 4));
    GPIOA->AFR[0] |= (7U << (2 * 4));
    GPIOA->AFR[1] &= ~(0xFU << ((15 - 8) * 4));
    GPIOA->AFR[1] |= (7U << ((15 - 8) * 4));

    USART2->BRR = (UART_PCLK1 + UART_BAUD / 2U) / UART_BAUD;

    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_UE;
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
