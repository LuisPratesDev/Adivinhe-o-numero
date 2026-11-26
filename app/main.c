#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <windows.h>
#include <stdio.h>
#include "../frontend/menus/menu.h"

int main(void)
{
    SetConsoleOutputCP(CP_UTF8);

    MostrarMenu();

    _getch();
    return 0;
}