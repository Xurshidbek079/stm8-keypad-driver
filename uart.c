/**
 * UART1 Driver Implementation
 * STM8S003F3 - UART1 on PD5 (TX), PD6 (RX)
 */

#include "stm8s.h"
#include "uart.h"

void UART_init(uint32_t baud)
{
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_UART1, ENABLE);

    GPIO_Init(GPIOD, GPIO_PIN_5, GPIO_MODE_OUT_PP_HIGH_FAST);  /* TX */
    GPIO_Init(GPIOD, GPIO_PIN_6, GPIO_MODE_IN_FL_NO_IT);       /* RX */

    UART1_Init(baud, UART1_WORDLENGTH_8D, UART1_STOPBITS_1,
               UART1_PARITY_NO, UART1_SYNCMODE_CLOCK_DISABLE,
               UART1_MODE_TXRX_ENABLE);

    UART1_Cmd(ENABLE);
}

void UART_send_byte(uint8_t byte)
{
    while (!UART1_GetFlagStatus(UART1_FLAG_TXE)) {}
    UART1_SendData8(byte);
    while (!UART1_GetFlagStatus(UART1_FLAG_TC)) {}
}

void UART_send_data(const uint8_t *data, uint16_t len)
{
    uint16_t i;
    for (i = 0; i < len; i++) {
        UART_send_byte(data[i]);
    }
}

uint8_t UART_receive_byte(void)
{
    while (!UART1_GetFlagStatus(UART1_FLAG_RXNE)) {}
    return UART1_ReceiveData8();
}

uint8_t UART_data_available(void)
{
    return (UART1_GetFlagStatus(UART1_FLAG_RXNE) ? 1 : 0);
}
