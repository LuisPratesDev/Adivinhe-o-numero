#include <stdio.h>
#include "../telas/telas.h"
#include "../../common/util.h"

void MostrarMenu(void)
{
    char* superiorEsquerdo = "╔";
    char* superiorDireito =  "╗";
    char* inferiorEsquerdo = "╚";
    char* inferiorDireito =  "╝";
    char caracterHorizontal[] = "═";
    char caracterVertical[] = "║";

    Estrutura(
        superiorEsquerdo,
        superiorDireito,
        inferiorEsquerdo,
        inferiorDireito,
        caracterHorizontal,
        caracterVertical,
        50, 4
    );

    char* opcoes[] = 
    {
        "[x] Jogar",
        "[ ] Pontuação",
        "[ ] Crédtios",
        "[ ] Sair"
    };

    short x = 2;
    short y = 1;

    for (int linha = 0; linha < 4; linha++)
    {
        PrintPosition(
            x,
            y,
            opcoes[linha]
        );

        y++;
    }
}