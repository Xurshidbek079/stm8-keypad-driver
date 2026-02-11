/**
 * UART Protocol Driver Header
 * Simple packet protocol for STM8S inter-MCU communication
 *
 * Packet format: [SOF][TYPE][LEN][DATA...][CHK]
 * - SOF  = 0xAA (Start of Frame)
 * - TYPE = Packet type (1 byte)
 * - LEN  = Data length 0-255 (1 byte)
 * - DATA = Payload (0-255 bytes)
 * - CHK  = XOR checksum of all previous bytes
 */

#ifndef __PROTOCOL_H
#define __PROTOCOL_H

#include <stdint.h>

/* Protocol constants */
#define PROTO_SOF           0xAA
#define PROTO_MAX_DATA_LEN  64
#define PROTO_MAX_PKT_LEN   (PROTO_MAX_DATA_LEN + 4)

/* Packet types */
#define PKT_TYPE_KEYPAD     0x01    /* Keypad input data */
#define PKT_TYPE_NFC_UID    0x02    /* NFC card UID */
#define PKT_TYPE_PING       0x03    /* Ping request */
#define PKT_TYPE_ACK        0x04    /* Acknowledgment */

/* RX state machine states */
typedef enum {
    RX_STATE_WAIT_SOF = 0,
    RX_STATE_TYPE,
    RX_STATE_LEN,
    RX_STATE_DATA,
    RX_STATE_CHK
} rx_state_t;

/* Packet structure */
typedef struct {
    uint8_t type;
    uint8_t len;
    uint8_t data[PROTO_MAX_DATA_LEN];
} packet_t;

/* Callback function type for received packets */
typedef void (*packet_callback_t)(const packet_t *pkt);

/**
 * @brief Initialize protocol layer (also inits UART and enables RX interrupt)
 * @param callback Function to call when valid packet received (or 0 for none)
 */
void Protocol_Init(packet_callback_t callback);

/**
 * @brief Send a packet over UART
 * @param type Packet type (PKT_TYPE_xxx)
 * @param data Pointer to data payload (can be NULL if len=0)
 * @param len Data length (0-255)
 */
void Protocol_SendPacket(uint8_t type, const uint8_t *data, uint8_t len);

/**
 * @brief Process a received byte through the state machine
 * @param byte Received byte
 */
void Protocol_ProcessByte(uint8_t byte);

/**
 * @brief Process buffered bytes from ISR (call from main loop)
 */
void Protocol_Update(void);

#endif /* __PROTOCOL_H */
