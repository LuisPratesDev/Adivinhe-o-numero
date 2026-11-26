#include <stdio.h>
#include "../../common/enums.h"
#include <conio.h>
#include <stdbool.h>

enum Teclas PegarTeclas(void)
{
    if(!_kbhit()) return invalida;

    int tecla = _getch();

    switch(tecla)
    {
        case 13:
            return enter;
    
        case 224:
            switch (_getch())
            {
                case 72: return cima;
                case 80: return baixo;
                default: return invalida;
            }

        default:
            return invalida;
    }
}