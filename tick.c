/**
 * @file    tick.c
 * @brief   System tick (1ms) library using TIM4
 *
 * Configuration:
 * - Clock: 16MHz / 128 prescaler = 125kHz
 * - Period: 124 counts = 1ms interrupt (125kHz / 125 = 1kHz)
 */

#include "stm8s.h"
#include "tick.h"

static volatile uint32_t systick = 0;

void init_tick(void)
{
    systick = 0;

    CLK_PeripheralClockConfig(CLK_PERIPHERAL_TIMER4, ENABLE);

    TIM4_Cmd(DISABLE);
    TIM4_DeInit();
    TIM4_TimeBaseInit(TIM4_PRESCALER_128, 124);
    TIM4_ClearFlag(TIM4_FLAG_UPDATE);
    TIM4_ITConfig(TIM4_IT_UPDATE, ENABLE);
    TIM4_Cmd(ENABLE);
}

uint32_t get_tick(void)
{
    return systick;
}

void delay_ms(uint16_t ms)
{
    uint32_t end = systick + ms;
    while (systick < end) {}
}

void reset_tick(void)
{
    systick = 0;
}

/**
 * @brief TIM4 Update/Overflow Interrupt handler
 */
INTERRUPT_HANDLER(TIM4_UPD_OVF_IRQHandler, 23)
{
    systick++;
    TIM4_ClearFlag(TIM4_FLAG_UPDATE);
    TIM4_ClearITPendingBit(TIM4_IT_UPDATE);
}
