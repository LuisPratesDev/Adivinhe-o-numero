#include "validacao.h"
#include <string.h>
#include <stdlib.h>
#include <errno.h>

/* O formato do ranking utiliza exatamente tres letras ASCII, em maiusculas. */
bool ValidarIniciais(const char *entrada, char iniciais[4])
{
    if (!entrada || !iniciais || strlen(entrada) != 3) return false;

    for (int i = 0; i < 3; i++)
        if (
            !(
                (
                    entrada[i] >= 'A' && 
                    entrada[i] <= 'Z'
                ) 
                ||
                (entrada[i] >= 'a'  && 
                    entrada[i] <= 'z'
                )
            )
        )  return false;

    for (int i = 0; i < 3; i++)
        
    iniciais[i] = entrada[i] >= 'a' && entrada[i] <= 'z'? (char)(entrada[i] - 'a' + 'A') : entrada[i];
    iniciais[3] = '\0';
    return true;
}

/* Valida a entrada inteira, sem aceitar letras, sinais ou valores fora da faixa. */
bool ValidarPalpite(const char *entrada, int limite, int *palpite)
{
    if (!entrada || !*entrada || !palpite) return false;

    for (const char *p = entrada; *p; p++)
        if (*p < '0' || *p > '9') return false;

    errno = 0;

    char *fim;

    long valor = strtol(entrada, &fim, 10);

    if (errno == ERANGE || *fim || valor < 1 || valor > limite) return false;

    *palpite = (int)valor;
    
    return true;
}
