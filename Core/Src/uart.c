/*
 * uart.c - simple line-based UART driver for USART2 (register level)
 */

#include "uart.h"
#include <string.h>

/* ---------- Settings ---------- */
#define UART_BAUD       115200U
#define UART_PCLK1      32000000U   /* APB1 clock = 64 MHz / 2 (see main.c) */

#define TX_BUF_SIZE     512         /* total bytes waiting to be sent       */
#define RX_LINE_MAX     64          /* longest received line (incl. '\0')   */
static char tx_buf[TX_BUF_SIZE];
static volatile uint16_t tx_head = 0;
static volatile uint16_t tx_tail = 0;
static char rx_line[RX_LINE_MAX];
static volatile uint8_t rx_len = 0;
static volatile uint8_t rx_ready = 0;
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

    USART2->CR1 = USART_CR1_TE | USART_CR1_RE | USART_CR1_RXNEIE | USART_CR1_UE;

    NVIC_SetPriority(USART2_IRQn, 1);
    NVIC_EnableIRQ(USART2_IRQn);
}

/* ---------------------------------------------------------------- */
int Uart_SendLine(const char *line)
{
    uint16_t len = (uint16_t)strlen(line);
    uint16_t head = tx_head;
    uint16_t tail = tx_tail;
    uint16_t used = (head + TX_BUF_SIZE - tail) % TX_BUF_SIZE;
    uint16_t free_bytes = TX_BUF_SIZE - 1 - used;

    if ((len + 1) > free_bytes){
    	return -1;
    }

    for (uint16_t i = 0; i < len; i++){
    	tx_buf[head] = line[i];
    	head = (head + 1) % TX_BUF_SIZE;
    }
    tx_buf[head] = '\n';
    head = (head + 1) % TX_BUF_SIZE;

    tx_head = head;
    USART2->CR1 |= USART_CR1_TXEIE;

    return 0;
}

/* ---------------------------------------------------------------- */
int Uart_ReadLine(char *buf, int max_len)
{
    if (!rx_ready) {
    	return 0;
    }

    int len = (int)strlen(rx_line);
    if (len > max_len - 1) {
    	len = max_len - 1;
    }
    memcpy(buf, rx_line, (size_t)len);
    buf[len] = '\0';
     rx_ready = 0;
     return len;
}

void USART2_IRQHandler(void)
{
	uint32_t isr = USART2->ISR;

	if (isr & USART_ISR_ORE) {
		USART2->ICR = USART_ICR_ORECF;
	}

	if (isr & USART_ISR_RXNE) {
		char c = (char)USART2->RDR;

		if (rx_ready) {

		}

		else if (c == '\r' || c == '\n') {
			if (rx_len > 0) {
				rx_line[rx_len] = '\0';
				rx_len = 0;
				rx_ready = 1;
			}
		}
		else if (rx_len < RX_LINE_MAX - 1) {
			rx_line[rx_len++] = c;
		}
	}

	if ((USART2->CR1 & USART_CR1_TXEIE) && (isr & USART_ISR_TXE)) {
		if (tx_tail != tx_head) {
			USART2->TDR = (uint8_t)tx_buf[tx_tail];
			tx_tail = (tx_tail + 1) % TX_BUF_SIZE;
		}
		else {
			USART2->CR1 &= ~USART_CR1_TXEIE;
		}
	}
}
