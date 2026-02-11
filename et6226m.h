/*
 * et6226m.h
 * ET6226M Keypad/LED Controller Driver for STM8S
 * I2C Interface: PB4 (SCL), PB5 (SDA)
 */

#ifndef ET6226M_H
#define ET6226M_H

#include <stdint.h>

/* ET6226M I2C addresses (7-bit) */
#define ET6226M_STATUS_ADDRESS      0x48
#define ET6226M_KEY_CODE_ADDRESS    0x4F

#define ET6226M_GR1_ADDRESS  0x68
#define ET6226M_GR2_ADDRESS  0x6A
#define ET6226M_GR3_ADDRESS  0x6C
#define ET6226M_GR4_ADDRESS  0x6E

#define ET6226M_SG1_ADDRESS  0xB0
#define ET6226M_SG2_ADDRESS  0xB1
#define ET6226M_SG3_ADDRESS  0xB2
#define ET6226M_SG4_ADDRESS  0xB3
#define ET6226M_SG5_ADDRESS  0xB4
#define ET6226M_SG6_ADDRESS  0xB5
#define ET6226M_SG7_ADDRESS  0xB6
#define ET6226M_SG8_ADDRESS  0xB7

#define ET6226M_NUM_GRID    4   /* Number of grids (digits) */
#define ET6226M_NUM_SEGMENT 8   /* Number of segment outputs */

/**
 * @brief Initialize the ET6226M controller
 * @note Must be called after I2C is initialized
 */
void ET6226M_Init(void);

/**
 * @brief Clear all grids (turn off all LEDs)
 */
void ET6226M_Clear(void);

/**
 * @brief Send pending changes to the ET6226M via I2C
 * @note Also reads the current key code from the controller
 */
void ET6226M_Update(void);

/**
 * @brief Set display brightness level
 * @param level Brightness (0-7, where 0=min, 7=max)
 */
void ET6226M_SetBrightness(uint8_t level);

/**
 * @brief Set segment pattern for a specific grid
 * @param grid Grid number (1-4)
 * @param segment_pattern 8-bit segment pattern
 */
void ET6226M_SetGrid(uint8_t grid, uint8_t segment_pattern);

/**
 * @brief Turn on a single segment point
 * @param grid Grid number (1-4)
 * @param seg Segment number (1-8)
 */
void ET6226M_SetPoint(uint8_t grid, uint8_t seg);

/**
 * @brief Turn off a single segment point
 * @param grid Grid number (1-4)
 * @param seg Segment number (1-8)
 */
void ET6226M_ClearPoint(uint8_t grid, uint8_t seg);

/**
 * @brief Get the raw key code from ET6226M
 * @return Raw key code (0 if no key pressed)
 */
uint8_t ET6226M_GetKeyCode(void);

/**
 * @brief Get current brightness level
 * @return Brightness (0-7)
 */
uint8_t ET6226M_GetBrightness(void);

/**
 * @brief Get active grid number of the currently pressed key
 * @return Grid number (1-4), or 0 if no key pressed
 */
uint8_t ET6226M_GetActiveGrid(void);

/**
 * @brief Get active segment number of the currently pressed key
 * @return Segment number (1-8), or 0 if no key pressed
 */
uint8_t ET6226M_GetActiveSegment(void);

#endif /* ET6226M_H */
