#include <stdio.h>
#include "basic_graphics_driver.h"
#include "game.h"

#include <windows.h>
#include <conio.h>

void screen_show()
{
    // 获取控制台句柄
    static HANDLE hConsole = NULL;
    if (!hConsole)
        hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    // 设置光标位置到 (0,0)
    COORD pos = {0, 0};
    SetConsoleCursorPosition(hConsole, pos);

    // 准备整块屏幕输出缓冲
    char screen[16 * (16 * 2 + 2) + 1]; // 每行16符号*2 + 换行 + 结束符
    char *ptr = screen;

    for (int y = 0; y < 16; y++)
    {
        for (int x = 0; x < 16; x++)
        {
            if (screen_buffer[y] & (1 << x))
                *ptr++ = '@';  // ●可以替换为O，兼容CMD
            else
                *ptr++ = '.';  // ◌可以替换为.
            *ptr++ = ' ';
        }
        *ptr++ = '\n';
    }
    *ptr = '\0';

    // 一次性输出整个屏幕
    printf("%s", screen);

    pos.X = 0;
    pos.Y = 17;
    SetConsoleCursorPosition(hConsole, pos);
    printf("%s", debugData);
}

DWORD WINAPI PrintThread(LPVOID lpParam)
{
    while (1) {
        screen_show();
        Sleep(20);
    }
}

DWORD WINAPI KeyboardThread(LPVOID lpParam)
{
    while (1)
    {
        if (_kbhit()) {          // 检测是否有按键
            pressedKey = _getch();   // 读取按键，不显示在屏幕上
            if (pressedKey >= '0' && pressedKey <= '9')
            {
                pressedKeyNum = pressedKey - '0';
            }
        }
        Sleep(100);
    }
}

DWORD WINAPI MainThread(LPVOID lpParam)
{
    game();
    return 0;
}

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);
    system("cls");


    int hThreadscount = 3;
    HANDLE hThreads[hThreadscount];

    hThreads[0] = CreateThread(NULL, 0, PrintThread, NULL, 0, NULL);
    hThreads[1] = CreateThread(NULL, 0, MainThread, NULL, 0, NULL);
    hThreads[2] = CreateThread(NULL, 0, KeyboardThread, NULL, 0, NULL);

    WaitForMultipleObjects(hThreadscount, hThreads, TRUE, INFINITE);

    // 关闭线程句柄
    for (int i = 0; i < hThreadscount; i++) {
        CloseHandle(hThreads[i]);
    }
    return 0;
}
