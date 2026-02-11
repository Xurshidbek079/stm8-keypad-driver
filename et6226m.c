/*
 * et6226m.c
 * ET6226M Keypad/LED Controller Driver for STM8S
 */

#include "et6226m.h"
#include "stm8s_i2c.h"

static uint8_t last_keycode = 0;
static uint8_t last_grid = 0;
static uint8_t last_seg = 0;

/**
 * Grid segment buffer - maintains current display state for all grids
 * Index: grid number (0-3), Value: current segment pattern
 */
static uint8_t grid_segments[ET6226M_NUM_GRID] = {0x00, 0x00, 0x00, 0x00};
static uint8_t changes_pending = 0;  /* Bitmask of grids with pending changes */
static uint8_t brightness = 0;

/**
 * @brief Write one byte to ET6226M via I2C
 */
static void ET6226M_WriteByte(uint8_t address, uint8_t data)
{
    while (I2C_GetFlagStatus(I2C_FLAG_BUSBUSY));

    I2C_GenerateSTART(ENABLE);
    while (!I2C_CheckEvent(I2C_EVENT_MASTER_MODE_SELECT));

    I2C_Send7bitAddress(address, I2C_DIRECTION_TX);
    while (!I2C_CheckEvent(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED));

    I2C_SendData(data);
    while (!I2C_CheckEvent(I2C_EVENT_MASTER_BYTE_TRANSMITTED));

    I2C_GenerateSTOP(ENABLE);
}

/**
 * @brief Read one byte from ET6226M via I2C
 */
static uint8_t ET6226M_ReadByte(uint8_t address)
{
    uint8_t data;

    while (I2C_GetFlagStatus(I2C_FLAG_BUSBUSY));

    I2C_GenerateSTART(ENABLE);
    while (!I2C_CheckEvent(I2C_EVENT_MASTER_MODE_SELECT));

    I2C_Send7bitAddress(address, I2C_DIRECTION_RX);
    while (!I2C_CheckEvent(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED));

    I2C_AcknowledgeConfig(DISABLE);

    while (!I2C_CheckEvent(I2C_EVENT_MASTER_BYTE_RECEIVED));

    data = I2C_ReceiveData();

    I2C_GenerateSTOP(ENABLE);

    I2C_AcknowledgeConfig(ENABLE);

    return data;
}

void ET6226M_SetBrightness(uint8_t level)
{
    if (level > 7) level = 7;
    brightness = level;
    changes_pending |= 0x80;  /* Mark brightness change pending */
}

void ET6226M_SetGrid(uint8_t grid, uint8_t segment_pattern)
{
    if (grid > ET6226M_NUM_GRID || grid == 0) return;
    grid--;
    grid_segments[grid] = segment_pattern;
    changes_pending |= (1 << grid);
}

void ET6226M_SetPoint(uint8_t grid, uint8_t seg)
{
    uint8_t current_pattern;

    if (grid > ET6226M_NUM_GRID || seg > ET6226M_NUM_SEGMENT || grid == 0 || seg == 0) return;
    seg--;
    grid--;
    current_pattern = grid_segments[grid];

    if (current_pattern & (1 << seg))
        return;

    current_pattern |= (1 << seg);
    grid_segments[grid] = current_pattern;
    changes_pending |= (1 << grid);
}

void ET6226M_ClearPoint(uint8_t grid, uint8_t seg)
{
    uint8_t current_pattern;

    if (grid > ET6226M_NUM_GRID || seg > ET6226M_NUM_SEGMENT || grid == 0 || seg == 0) return;
    seg--;
    grid--;
    current_pattern = grid_segments[grid];

    if ((current_pattern & (1 << seg)) == 0)
        return;

    current_pattern &= ~(1 << seg);
    grid_segments[grid] = current_pattern;
    changes_pending |= (1 << grid);
}

void ET6226M_Init(void)
{
    uint8_t init_data = 0x01;
    ET6226M_WriteByte(ET6226M_STATUS_ADDRESS, init_data);
}

void ET6226M_Update(void)
{
    uint8_t i;
    uint8_t command;

    last_keycode = ET6226M_ReadByte(ET6226M_KEY_CODE_ADDRESS);

    if (last_keycode > 0x43) {
        last_grid = (last_keycode & 0x0F) - 0x03;
        last_seg = (((last_keycode >> 4) & 0x0F) - 0x04) * 2 + 1;
        if (last_grid > 4) {
            last_grid -= 8;
            last_seg++;
        }
    } else {
        last_grid = 0;
        last_seg = 0;
        last_keycode = 0;
    }

    if (changes_pending == 0)
        return;

    if (changes_pending & 0x80) {
        command = 0x1 | (brightness << 4);
        ET6226M_WriteByte(ET6226M_STATUS_ADDRESS, command);
    }

    for (i = 0; i < ET6226M_NUM_GRID; i++) {
        if ((changes_pending & (1 << i)) == 0)
            continue;
        ET6226M_WriteByte(ET6226M_GR1_ADDRESS + (i * 2), grid_segments[i]);
    }
    changes_pending = 0;
}

void ET6226M_Clear(void)
{
    uint8_t row;
    for (row = 0; row < ET6226M_NUM_GRID; row++) {
        grid_segments[row] = 0x00;
    }
    changes_pending = 0x0F;
}

uint8_t ET6226M_GetKeyCode(void)
{
    return last_keycode;
}

uint8_t ET6226M_GetActiveGrid(void)
{
    if (!last_keycode)
        return 0;
    return last_grid;
}

uint8_t ET6226M_GetBrightness(void)
{
    return brightness;
}

uint8_t ET6226M_GetActiveSegment(void)
{
    if (!last_keycode)
        return 0;
    return last_seg;
}
