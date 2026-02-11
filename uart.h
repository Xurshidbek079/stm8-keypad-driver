/**
 * UART1 Driver Header
 * STM8S003F3 - UART1 on PD5 (TX), PD6 (RX)
 */

#ifndef __UART_H
#define __UART_H

#include <stdint.h>

void UART_init(uint32_t baud);
void UART_send_byte(uint8_t byte);
void UART_send_data(const uint8_t *data, uint16_t len);
uint8_t UART_receive_byte(void);
uint8_t UART_data_available(void);

#endif /* __UART_H */
