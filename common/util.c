#include "util.h"
#include <string.h>
#include <limits.h>
#include <stdlib.h>

char* RepetirCaracter(char caracter[2], short quantidade)
{
    short tamanho = SHRT_MAX;

    char *resultado = (char*)malloc(tamanho);

    if (!resultado)
    {
        char* erro = "erro: alocação na memória de repetir caracter";
        return erro;
    }

    resultado[0] = '\0';

    caracter[1] = '\0';

    for (short repeticao = 0; repeticao < quantidade; repeticao++)
    {
        strcat_s
        (
            resultado,
            tamanho,
            caracter
        );        
    }

    return resultado;
}