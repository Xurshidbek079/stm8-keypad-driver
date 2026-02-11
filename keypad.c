#include "keypad.h"
#include "et6226m.h"
#include "protocol.h"

static uint8_t last_keycode = 0;
static uint8_t last_grid = 0;
static uint8_t last_seg = 0;

static const uint8_t key_map[4][3] = {
    {'3', '2', '1'},
    {'6', '5', '4'},
    {'9', '8', '7'},
    {'B', '0', 'C'}
};

void keypad_init(void)
{
    ET6226M_Init();
}

void keypad_update(void)
{
    uint8_t key_code;
    uint8_t key;

    key_code = ET6226M_GetKeyCode();

    if (key_code != last_keycode) {
        last_keycode = key_code;

        ET6226M_ClearPoint(last_grid, last_seg);

        last_grid = ET6226M_GetActiveGrid();
        last_seg = ET6226M_GetActiveSegment();

        if (key_code) {
            key = key_map[last_grid - 1][last_seg - 1];
            ET6226M_SetPoint(last_grid, last_seg);
            keypad_pressed(key);
            Protocol_SendPacket(PKT_TYPE_KEYPAD, &key, 1);
        }
    }
}

uint8_t keypad_get_key(void)
{
    uint8_t row;
    uint8_t col;

    if (ET6226M_GetKeyCode() == 0)
        return 0;

    row = ET6226M_GetActiveGrid() - 1;
    col = ET6226M_GetActiveSegment() - 1;
    return key_map[row][col];
}

void keypad_light_key(uint8_t key, uint8_t state)
{
    uint8_t grid, segment;

    (void)state;

    switch (key) {
        case '1': grid = 1; segment = 3; break;
        case '2': grid = 1; segment = 2; break;
        case '3': grid = 1; segment = 1; break;
        case '4': grid = 2; segment = 3; break;
        case '5': grid = 2; segment = 2; break;
        case '6': grid = 2; segment = 1; break;
        case '7': grid = 3; segment = 3; break;
        case '8': grid = 3; segment = 2; break;
        case '9': grid = 3; segment = 1; break;
        case '0': grid = 4; segment = 3; break;
        case 'B': grid = 4; segment = 2; break;
        case 'C': grid = 4; segment = 1; break;
        default: return;
    }
    ET6226M_SetPoint(grid, segment);
}

void keypad_clear_display(void)
{
    uint8_t i;
    for (i = 1; i <= 4; i++) {
        ET6226M_SetGrid(i, 0x00);
    }
}

/**
 * @brief Weak callback - override in your application
 */
void keypad_pressed(uint8_t key)
{
    (void)key;
}
