/**
 * STM8S Keypad Example
 * MCU: STM8S003F3
 * I2C Pins: PB4 (SCL), PB5 (SDA) - connected to ET6226M
 * UART1 Pins: PD5 (TX), PD6 (RX) - sends keypad data to display MCU
 *
 * This example reads keypad presses via the ET6226M controller
 * and sends them over UART using the packet protocol.
 *
 * Protocol: [0xAA][TYPE][LEN][DATA...][XOR_CHK]
 * Keypad packet: [0xAA][0x01][0x01][key_char][CHK]
 */

#include "stm8s.h"
#include "keypad.h"
#include "et6226m.h"
#include "tick.h"
#include "protocol.h"

void CLK_Config(void);
void I2C_Config(void);

/**
 * @brief Configure system clock (16 MHz internal HSI)
 */
void CLK_Config(void)
{
    CLK_HSIPrescalerConfig(CLK_PRESCALER_HSIDIV1);
}

/**
 * @brief Configure I2C for ET6226M communication
 * PB4: SCL, PB5: SDA
 */
void I2C_Config(void)
{
    CLK_PeripheralClockConfig(CLK_PERIPHERAL_I2C, ENABLE);

    I2C_DeInit();
    I2C_Init(
        100000,                    /* 100 kHz */
        0x00,                      /* Own address (master mode) */
        I2C_DUTYCYCLE_2,
        I2C_ACK_CURR,
        I2C_ADDMODE_7BIT,
        16                         /* Input clock MHz */
    );

    I2C_Cmd(ENABLE);
}

int main(void)
{
    /* Initialize system */
    CLK_Config();
    I2C_Config();
    init_tick();
    Protocol_Init(0);  /* No RX callback needed on keypad MCU */
    enableInterrupts();

    /* Initialize keypad (ET6226M) */
    keypad_init();
    delay_ms(100);

    /* Main loop: poll keypad and send presses via UART */
    while (1) {
        keypad_update();
        ET6226M_Update();
        delay_ms(50);
    }
}
