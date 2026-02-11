# STM8S Keypad Driver (ET6226M)

A driver for reading a 4x3 matrix keypad using the ET6226M keypad/LED controller on STM8S microcontrollers. Includes a UART packet protocol for sending keypad data to another MCU.

## Features

- ET6226M I2C keypad controller driver
- 4x3 key matrix support (0-9, B, C)
- Individual key LED control
- Adjustable brightness (8 levels)
- UART packet protocol for inter-MCU communication
- 1ms system tick with TIM4

## Hardware Setup

### Components

- **MCU:** STM8S003F3P6
- **Keypad Controller:** ET6226M
- **Keypad:** 4x3 matrix (12 keys)

### Pin Connections

| STM8 Pin | ET6226M Pin | Function |
|----------|-------------|----------|
| PB4      | SCL         | I2C Clock |
| PB5      | SDA         | I2C Data  |
| PD5      | -           | UART1 TX (to display MCU) |
| PD6      | -           | UART1 RX |

### Key Map

```
  Col1  Col2  Col3
  [3]   [2]   [1]    Row 1  (Grid 1)
  [6]   [5]   [4]    Row 2  (Grid 2)
  [9]   [8]   [7]    Row 3  (Grid 3)
  [B]   [0]   [C]    Row 4  (Grid 4)
```

- **B** = Back/Backspace
- **C** = Clear/Cancel

## Project Structure

```
stm8-keypad-driver/
  et6226m.c / et6226m.h    - ET6226M I2C controller driver
  keypad.c / keypad.h      - High-level keypad API
  protocol.c / protocol.h  - UART packet protocol
  uart.c / uart.h          - UART1 driver
  tick.c / tick.h           - System tick (1ms) using TIM4
  main.c                   - Example application
```

## Quick Start

### 1. Add Files to Your Project

Copy all `.c` and `.h` files into your STM8 project.

### 2. Initialize and Use

```c
#include "stm8s.h"
#include "keypad.h"
#include "et6226m.h"
#include "tick.h"
#include "protocol.h"

int main(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);

    /* Setup I2C for ET6226M */
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_I2C, ENABLE);
    I2C_DeInit();
    I2C_Init(100000, 0x00, I2C_DUTYCYCLE_2, I2C_ACK_CURR,
             I2C_ADDMODE_7BIT, 16);
    I2C_Cmd(ENABLE);

    init_tick();
    Protocol_Init(0);
    enableInterrupts();

    keypad_init();

    while (1) {
        keypad_update();      /* Poll keypad, sends packet on key press */
        ET6226M_Update();     /* Flush display changes + read key code */
        delay_ms(50);
    }
}
```

## UART Packet Protocol

Keypad presses are sent over UART using a simple packet format:

```
[SOF] [TYPE] [LEN] [DATA...] [CHK]
 0xAA  0x01   0x01   key      XOR
```

| Field | Size | Description |
|-------|------|-------------|
| SOF   | 1    | Start of frame marker (0xAA) |
| TYPE  | 1    | Packet type (0x01 = keypad) |
| LEN   | 1    | Data length in bytes |
| DATA  | LEN  | Payload (ASCII key character) |
| CHK   | 1    | XOR checksum of all previous bytes |

### Packet Types

| Type | Value | Description |
|------|-------|-------------|
| PKT_TYPE_KEYPAD | 0x01 | Keypad key press |
| PKT_TYPE_NFC_UID | 0x02 | NFC card UID |
| PKT_TYPE_PING | 0x03 | Ping request |
| PKT_TYPE_ACK | 0x04 | Acknowledgment |

### Example: Key '5' Pressed

```
TX: AA 01 01 35 6F
     |  |  |  |  |
     |  |  |  |  +-- CHK: 0xAA ^ 0x01 ^ 0x01 ^ 0x35 = 0x6F
     |  |  |  +-- DATA: '5' = 0x35
     |  |  +-- LEN: 1 byte
     |  +-- TYPE: keypad
     +-- SOF
```

## API Reference

### Keypad Functions

| Function | Description |
|----------|-------------|
| `keypad_init()` | Initialize keypad (calls ET6226M_Init) |
| `keypad_update()` | Poll for key changes, send via UART protocol |
| `keypad_get_key()` | Get currently pressed key (returns ASCII or 0) |
| `keypad_light_key(key, state)` | Control key LED |
| `keypad_clear_display()` | Turn off all key LEDs |
| `keypad_pressed(key)` | Callback on key press (override in your app) |

### ET6226M Low-Level Functions

| Function | Description |
|----------|-------------|
| `ET6226M_Init()` | Initialize ET6226M controller |
| `ET6226M_Update()` | Flush pending changes + read key code via I2C |
| `ET6226M_Clear()` | Clear all grid segments |
| `ET6226M_SetBrightness(level)` | Set LED brightness (0-7) |
| `ET6226M_SetGrid(grid, pattern)` | Set segment pattern for grid (1-4) |
| `ET6226M_SetPoint(grid, seg)` | Turn on single segment |
| `ET6226M_ClearPoint(grid, seg)` | Turn off single segment |
| `ET6226M_GetKeyCode()` | Get raw key code |
| `ET6226M_GetActiveGrid()` | Get grid of pressed key (1-4) |
| `ET6226M_GetActiveSegment()` | Get segment of pressed key |

### Protocol Functions

| Function | Description |
|----------|-------------|
| `Protocol_Init(callback)` | Initialize protocol + UART |
| `Protocol_SendPacket(type, data, len)` | Send a packet |
| `Protocol_ProcessByte(byte)` | Process one received byte |
| `Protocol_Update()` | Process buffered RX bytes (call from main loop) |

## Integration with GN1640T Display

This keypad driver is designed to work with the [stm8-gn1640t-driver](https://github.com/Xurshidbek079/stm8-gn1640t-driver) for a two-MCU system:

```
[Keypad MCU]  --UART-->  [Display MCU]
 ET6226M                   GN1640T
 keypad_update()           UART1 RX parses protocol
 Protocol_SendPacket()     Displays key on 16-seg display
```

See the GN1640T driver repository for the display-side integration example.

## Compiler Notes

- Tested with COSMIC cxstm8 compiler (C90 standard)
- All variable declarations are at the top of blocks (C90 compliant)
- Uses STM8S Standard Peripheral Library

## License

This project is open source and available for free use.
