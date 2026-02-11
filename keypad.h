#ifndef __KEYPAD_H__
#define __KEYPAD_H__

#include "et6226m.h"
#include <stdint.h>

/**
 * @brief Initialize the keypad module (ET6226M)
 * @note Must be called after I2C is initialized
 */
void keypad_init(void);

/**
 * @brief Poll keypad for changes and send via UART protocol
 * @note Call this periodically in your main loop
 */
void keypad_update(void);

/**
 * @brief Callback function when a key is pressed
 * @param key ASCII character of pressed key ('0'-'9', 'B', 'C')
 * @note Override this in your application for custom behavior
 */
void keypad_pressed(uint8_t key);

/**
 * @brief Read currently pressed key
 * @return ASCII character ('0'-'9', 'B', 'C') or 0 if no key pressed
 *
 * Key map (4x3 matrix):
 *   Col1  Col2  Col3
 *   '3'   '2'   '1'    Row 1
 *   '6'   '5'   '4'    Row 2
 *   '9'   '8'   '7'    Row 3
 *   'B'   '0'   'C'    Row 4
 */
uint8_t keypad_get_key(void);

/**
 * @brief Light up a specific key LED
 * @param key Key character ('0'-'9', 'B', 'C')
 * @param state LED state (0=OFF, 1=ON)
 */
void keypad_light_key(uint8_t key, uint8_t state);

/**
 * @brief Clear all key LEDs
 */
void keypad_clear_display(void);

#endif
