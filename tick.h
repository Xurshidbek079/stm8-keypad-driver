/**
 * @file    tick.h
 * @brief   System tick (1ms) library using TIM4
 */

#ifndef __TICK_H
#define __TICK_H

#include <stdint.h>

/**
 * @brief Initialize system tick (1ms interrupt using TIM4)
 */
void init_tick(void);

/**
 * @brief Get current system tick value in milliseconds
 * @return Current tick count
 */
uint32_t get_tick(void);

/**
 * @brief Delay for specified milliseconds (blocking)
 * @param ms Number of milliseconds to delay
 */
void delay_ms(uint16_t ms);

/**
 * @brief Reset tick counter to zero
 */
void reset_tick(void);

#endif /* __TICK_H */
