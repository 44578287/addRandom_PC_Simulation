//
// Created by g9964 on 2025/10/3.
//

#ifndef TEST_GAME_H
#define TEST_GAME_H
#include <stdint.h>
#include <stdlib.h>
#include <windows.h>
#include "basic_graphics_driver.h"


char debugData[1024];

uint8_t number_8x8[10][8] =
{
    {0x3E, 0x63, 0x73, 0x7B, 0x6F, 0x67, 0x3E, 0x00}, // U+0030 (0)
    {0x0C, 0x0E, 0x0C, 0x0C, 0x0C, 0x0C, 0x3F, 0x00}, // U+0031 (1)
    {0x1E, 0x33, 0x30, 0x1C, 0x06, 0x33, 0x3F, 0x00}, // U+0032 (2)
    {0x1E, 0x33, 0x30, 0x1C, 0x30, 0x33, 0x1E, 0x00}, // U+0033 (3)
    {0x38, 0x3C, 0x36, 0x33, 0x7F, 0x30, 0x78, 0x00}, // U+0034 (4)
    {0x3F, 0x03, 0x1F, 0x30, 0x30, 0x33, 0x1E, 0x00}, // U+0035 (5)
    {0x1C, 0x06, 0x03, 0x1F, 0x33, 0x33, 0x1E, 0x00}, // U+0036 (6)
    {0x3F, 0x33, 0x30, 0x18, 0x0C, 0x0C, 0x0C, 0x00}, // U+0037 (7)
    {0x1E, 0x33, 0x33, 0x1E, 0x33, 0x33, 0x1E, 0x00}, // U+0038 (8)
    {0x1E, 0x33, 0x33, 0x3E, 0x30, 0x18, 0x0E, 0x00} // U+0039 (9)
};

uint8_t number_5x7[10][7] =
{
    {0x0E, 0x11, 0x19, 0x15, 0x13, 0x11, 0x0E}, // 0
    {0x04, 0x06, 0x04, 0x04, 0x04, 0x04, 0x0E}, // 1
    {0x0E, 0x11, 0x10, 0x08, 0x04, 0x02, 0x1F}, // 2
    {0x1F, 0x08, 0x04, 0x08, 0x10, 0x11, 0x0E}, // 3
    {0x08, 0x0C, 0x0A, 0x09, 0x1F, 0x08, 0x08}, // 4
    {0x1F, 0x01, 0x0F, 0x10, 0x10, 0x11, 0x0E}, // 5
    {0x0C, 0x02, 0x01, 0x0F, 0x11, 0x11, 0x0E}, // 6
    {0x1F, 0x10, 0x08, 0x04, 0x02, 0x02, 0x02}, // 7
    {0x0E, 0x11, 0x11, 0x0E, 0x11, 0x11, 0x0E}, // 8
    {0x0E, 0x11, 0x11, 0x1E, 0x10, 0x08, 0x06}, // 9
};


typedef struct
{
    uint8_t rand_array[16];
    uint8_t sort_array[16];
    uint8_t bcd_array[16];
    uint8_t sort_bcd_array[16];
    uint16_t sum;
    uint16_t average;
} game_status;


static inline void get_binary_random_number(game_status *status)
{
    debugData[0] = '\0';
    status->average = 0;
    status->sum = 0;
    //改为BCD
    for (int i = 0; i < 16; i++)
    {
        status->rand_array[i] = rand() % 100;
        status->sort_array[i] = status->rand_array[i];
        status->bcd_array[i] = toBcd(status->sort_array[i]);
        status->sum += status->sort_array[i];
    }
    status->average = status->sum / 16;

    sort(status->sort_array, 16);
    for (int i = 0; i < 16; i++)
    {
        status->sort_bcd_array[i] = toBcd(status->sort_array[i]);
    }
    Sleep(1);
}

uint8_t mode = 0, pressedKey = 0, pressedKeyNum = 0xFF;

static inline void game_mode_0()
{
    for (int i = 0; i < 3; i++)
    {
        screen_fill();
        Sleep(500);
        screen_clear();
        Sleep(500);
    }
    mode = 1;
}

static inline void game_mode_1()
{
    screen_push_data_u8(0, 0, number_8x8[2], 8, 1);
    screen_push_data_u8(8, 0, number_8x8[0], 8, 1);

    screen_push_data_u8(0, 8, number_8x8[2], 8, 1);
    screen_push_data_u8(8, 8, number_8x8[5], 8, 1);
    mode = 2;
}

static inline void game_mode_2()
{
    while (1)
    {
        if (pressedKeyNum != 0xFF)
        {
            screen_clear();
            screen_push_data_u8(0, 0, number_8x8[pressedKeyNum], 8, 1);
            pressedKeyNum = 0xFF;
        } else if (pressedKey == '*')
        {
            mode = 3;
            break;
        }
        Sleep(100);
    }
}

static inline void game_mode_3()
{
    screen_clear();
    game_status status = {0};
    uint8_t H = 0, T = 0, U = 0;
    char bitData[10] = {0};

    while (1)
    {
        if (pressedKeyNum != 0xFF)
        {
            debugData[0] = '\0';
            switch (pressedKeyNum)
            {
                case 1:
                    get_binary_random_number(&status);

                    screen_push_data_u8_vertical(0, 0, status.bcd_array, 16, 1);
                    for (int i = 0; i < 16; i++)
                    {
                        toBin(status.bcd_array[i], bitData);
                        sprintf(debugData + strlen(debugData), "Num[%02d]: %02d (0x%02X) %s\n", i, status.rand_array[i],
                                status.bcd_array[i], bitData);
                    }

                    break;
                case 2:
                    screen_push_data_u8_vertical(0, 0, status.sort_bcd_array, 16, 1);
                    for (int i = 0; i < 16; i++)
                    {
                        toBin(status.sort_bcd_array[i], bitData);
                        sprintf(debugData + strlen(debugData), "Num[%02d]: %02d (0x%02X) %s\n", i, status.sort_array[i],
                                status.sort_bcd_array[i], bitData);
                    }

                    break;
                case 3:
                    H = status.sum / 100, T = (status.sum / 10) % 10, U = status.sum % 10;
                    screen_push_data_u8(1, 9, number_5x7[H], 7, 1);
                    screen_push_data_u8(6, 9, number_5x7[T], 7, 1);
                    screen_push_data_u8(11, 9, number_5x7[U], 7, 1);
                    break;
                case 4:
                    H = status.average / 100, T = (status.average / 10) % 10, U = status.average % 10;
                    screen_push_data_u8(1, 9, number_5x7[H], 7, 1);
                    screen_push_data_u8(6, 9, number_5x7[T], 7, 1);
                    screen_push_data_u8(11, 9, number_5x7[U], 7, 1);
                    break;
            }
            pressedKeyNum = 0xFF;
            sprintf(debugData + strlen(debugData), "Sum: %d\nAverage: %d\n", status.sum, status.average);
        }

        Sleep(100);
    }
}

typedef void (*FuncPtr)(void);

FuncPtr game_mode[] = {game_mode_0, game_mode_1, game_mode_2, game_mode_3};

static inline void game()
{
    uint8_t temp_mode = 255;
    while (1)
    {
        if (temp_mode != mode)
        {
            temp_mode = mode;
            pressedKey = 0;
            pressedKeyNum = 0xFF;
            game_mode[mode]();
        } else
        {
            Sleep(100);
        }
    }
}

#endif //TEST_GAME_H
