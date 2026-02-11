/**
 * UART Protocol Driver Implementation
 * Interrupt-driven RX with state machine, blocking TX
 */

#include "stm8s.h"
#include "protocol.h"
#include "uart.h"

/* RX state machine variables */
static rx_state_t rx_state = RX_STATE_WAIT_SOF;
static packet_t rx_packet;
static uint8_t rx_data_idx = 0;
static uint8_t rx_checksum = 0;
static packet_callback_t pkt_callback = 0;
static uint8_t buffer[PROTO_MAX_PKT_LEN];
static uint8_t buf_write_idx = 0;
static uint8_t buf_read_idx = 0;

void Protocol_Init(packet_callback_t callback)
{
    UART_init(9600);
    UART1_ITConfig(UART1_IT_RXNE, ENABLE);

    pkt_callback = callback;

    rx_state = RX_STATE_WAIT_SOF;
    rx_data_idx = 0;
    rx_checksum = 0;

    enableInterrupts();
}

void Protocol_SendPacket(uint8_t type, const uint8_t *data, uint8_t len)
{
    uint8_t chk;
    uint8_t i;

    UART_send_byte(PROTO_SOF);
    UART_send_byte(type);
    UART_send_byte(len);

    chk = PROTO_SOF ^ type ^ len;

    for (i = 0; i < len; i++) {
        UART_send_byte(data[i]);
        chk ^= data[i];
    }

    UART_send_byte(chk);
}

void Protocol_ProcessByte(uint8_t byte)
{
    switch (rx_state) {

    case RX_STATE_WAIT_SOF:
        if (byte == PROTO_SOF) {
            rx_checksum = PROTO_SOF;
            rx_state = RX_STATE_TYPE;
        }
        break;

    case RX_STATE_TYPE:
        rx_packet.type = byte;
        rx_checksum ^= byte;
        rx_state = RX_STATE_LEN;
        break;

    case RX_STATE_LEN:
        rx_packet.len = byte;
        rx_checksum ^= byte;
        rx_data_idx = 0;

        if (rx_packet.len == 0) {
            rx_state = RX_STATE_CHK;
        } else {
            rx_state = RX_STATE_DATA;
        }
        break;

    case RX_STATE_DATA:
        if (rx_data_idx < PROTO_MAX_DATA_LEN) {
            rx_packet.data[rx_data_idx++] = byte;
            rx_checksum ^= byte;

            if (rx_data_idx >= rx_packet.len) {
                rx_state = RX_STATE_CHK;
            }
        } else {
            rx_state = RX_STATE_WAIT_SOF;
        }
        break;

    case RX_STATE_CHK:
        if (byte == rx_checksum) {
            if (pkt_callback) {
                pkt_callback(&rx_packet);
            }
        }
        rx_state = RX_STATE_WAIT_SOF;
        break;

    default:
        rx_state = RX_STATE_WAIT_SOF;
        break;
    }
}

void Protocol_Update(void)
{
    while (buf_read_idx != buf_write_idx) {
        uint8_t b = buffer[buf_read_idx++];
        if (buf_read_idx >= PROTO_MAX_PKT_LEN)
            buf_read_idx = 0;
        Protocol_ProcessByte(b);
    }
}

/**
 * @brief UART1 RX Interrupt handler
 * Buffers received bytes for Protocol_Update() to process
 */
INTERRUPT_HANDLER(UART1_RX_IRQHandler, 18)
{
    if (UART1_GetITStatus(UART1_IT_RXNE) != RESET) {
        uint8_t byte = UART1_ReceiveData8();
        buffer[buf_write_idx++] = byte;
        if (buf_write_idx >= PROTO_MAX_PKT_LEN)
            buf_write_idx = 0;
        UART1_ClearITPendingBit(UART1_FLAG_RXNE);
        UART1_ClearITPendingBit(UART1_IT_RXNE);
    }
}
