#include "../../common/util.h"
#include "../../common/estruturas.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

void Estrutura(
    char* superiorEsquerdo,
    char* superiorDireito,
    char* inferiorEsquerdo,
    char* inferiorDireito,
    char caracterHorizontal[],
    char caracterVertical[],
    size_t base,
    short altura
)
{
    struct ResultadoString linhaHorizontal = RepetirString
    (
        caracterHorizontal,
        (char*)malloc(
            base * strlen(caracterHorizontal) + 1
        ),
        base * strlen(caracterHorizontal) + 1,
        base
    );
    
    if (!linhaHorizontal.sucesso)
    {
        printf("%s", linhaHorizontal.dado);
        return;
    }

    char espaco[] = " ";

    struct ResultadoString linhaEmBranco = RepetirString
    (
        espaco,
        (char*)malloc(
            base * strlen(caracterHorizontal) + 1
        ),
        base * strlen(caracterHorizontal) + 1,
        base
    );

    if (!linhaEmBranco.sucesso)
    {
        printf("%s", linhaEmBranco.dado);
        return;
    }

    CursorPosition(0, 0);

    printf("%s", superiorEsquerdo);
    printf("%s", linhaHorizontal.dado);
    printf("%s", superiorDireito);

    for(int i = 0; i < altura; i++)
    {
        CursorPosition(0, i + 1);

        printf("%s", caracterVertical);
        printf("%s", linhaEmBranco.dado);
        printf("%s", caracterVertical);
    }

    CursorPosition(0, altura + 1);

    printf("%s", inferiorEsquerdo);
    printf("%s", linhaHorizontal.dado);
    printf("%s", inferiorDireito);

    free(linhaHorizontal.dado);
    free(linhaEmBranco.dado);
}