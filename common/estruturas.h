#ifndef ESTRUTURAS_H
#define ESTRUTURAS_H

#include <stdbool.h>

/* Todas as estruturas do projeto sao definidas somente aqui. */
struct ResultadoString
{
    char *dado;
    bool sucesso;
};

struct Pontuacao
{
    char iniciais[4]; /* Tres letras e o terminador nulo. */
    int valor;
};

struct Moldura
{
    const char *superiorEsquerdo;
    const char *superiorDireito;
    const char *inferiorEsquerdo;
    const char *inferiorDireito;
    const char *horizontal;
    const char *vertical;
};

struct RegrasJogo
{
    int limite;
    int tentativas;
    int pontosBase;
    const char *nome;
};

#endif
