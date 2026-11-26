#include "util.h"
#include "../common/estruturas.h"
#include <string.h>
#include <stdbool.h>
#include <windows.h>
#include "stdio.h"

struct ResultadoString RepetirString(
    char string[],
    char* ponteiro, 
    size_t capacidade,
    size_t quantidade
)
{
    struct ResultadoString resultado = {
        .sucesso = false
    };

    if (!ponteiro)
    {
        resultado.dado = "erro: falha na alocação da memória.";
        return resultado;
    }
    if (!string)
    {
        resultado.dado = "erro: string nulo";
        return resultado;
    }

    size_t tamanhoDaString = strlen(string);

    if (quantidade * tamanhoDaString + 1 > capacidade) 
    {
        resultado.dado = "erro: capacidade é menor que a quantidade de repetição";
        return resultado;
    }

    ponteiro[0] = '\0';

    for(
        size_t posicao = 0;
        posicao < quantidade * tamanhoDaString;
        posicao += tamanhoDaString
    ) 
    {
        memcpy_s(
            ponteiro + posicao, 
            capacidade - posicao, 
            string, 
            tamanhoDaString
        );
    }

    ponteiro[quantidade * tamanhoDaString] = '\0';

    resultado.dado = ponteiro;
    resultado.sucesso = true;

    return resultado;
}

void CursorPosition
(
    short x,
    short y
)
{
    COORD coordenadas;

    coordenadas.X = x;
    coordenadas.Y = y;

    SetConsoleCursorPosition
    (
        GetStdHandle(STD_OUTPUT_HANDLE),
        coordenadas 
    );
}

void PrintPosition(
    short x,
    short y,
    char* mensagem
)
{
    CursorPosition(x, y);
    printf("%s", mensagem);
}
