#include "ranking.h"
#include "../arquivos/arquivos.h"
#include "../validacao/validacao.h"
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <limits.h>
#include <stdint.h>
#include <ctype.h>

/* Formato persistente: ABC:150. Linhas malformadas sao ignoradas na leitura. */
static bool InterpretarPontuacao(const char *linha, struct Pontuacao *resultado)
{
    const char *separador = strchr(linha, ':');
    if (!separador || separador != linha + 3) return false;
    char iniciais[4];
    memcpy(iniciais, linha, 3);
    iniciais[3] = '\0';
    if (!ValidarIniciais(iniciais, resultado->iniciais)) return false;
    const char *numero = separador + 1;
    if (*numero < '0' || *numero > '9') return false;
    errno = 0;
    char *fim;
    long valor = strtol(numero, &fim, 10);
    if (errno == ERANGE || valor < 0 || valor > INT_MAX) return false;
    while (*fim && isspace((unsigned char)*fim)) fim++;
    if (*fim) return false;
    resultado->valor = (int)valor;
    return true;
}

/* Sem subtrair inteiros: evita overflow. Empates por iniciais alfabeticas. */
static int CompararPontuacoes(const void *a, const void *b)
{
    const struct Pontuacao *primeira = a, *segunda = b;
    if (primeira->valor != segunda->valor)
        return primeira->valor > segunda->valor ? -1 : 1;
    return strcmp(primeira->iniciais, segunda->iniciais);
}

void OrdenarPontuacoes(struct Pontuacao *pontuacoes, size_t quantidade)
{
    if (pontuacoes && quantidade > 1)
        qsort(pontuacoes, quantidade, sizeof *pontuacoes, CompararPontuacoes);
}

bool CarregarPontuacoes(const char *caminho, struct Pontuacao **pontuacoes, size_t *quantidade)
{
    if (!caminho || !pontuacoes || !quantidade) return false;
    *pontuacoes = NULL;
    *quantidade = 0;
    FILE *arquivo = AbrirArquivo(caminho, "rb");
    if (!arquivo) return errno == ENOENT; /* Primeira execucao: ranking vazio. */
    char *linha = NULL;
    size_t capacidade = 0, alocados = 0;
    bool sucesso = true;
    for (;;)
    {
        enum ResultadoLeitura leitura = LerLinha(arquivo, &linha, &capacidade);
        if (leitura == LEITURA_FIM) break;
        if (leitura == LEITURA_ERRO) { sucesso = false; break; }
        struct Pontuacao resultado;
        if (!InterpretarPontuacao(linha, &resultado)) continue;
        /* Crescimento geometrico evita realocar o vetor a cada registro. */
        if (*quantidade == alocados)
        {
            if (alocados > SIZE_MAX / sizeof **pontuacoes / 2) { sucesso = false; break; }
            size_t novaCapacidade = alocados ? alocados * 2 : 16;
            struct Pontuacao *novo = realloc(*pontuacoes, novaCapacidade * sizeof **pontuacoes);
            if (!novo) { sucesso = false; break; }
            *pontuacoes = novo;
            alocados = novaCapacidade;
        }
        (*pontuacoes)[(*quantidade)++] = resultado;
    }
    free(linha);
    if (!FecharArquivo(arquivo)) sucesso = false;
    if (!sucesso)
    {
        LiberarPontuacoes(*pontuacoes);
        *pontuacoes = NULL;
        *quantidade = 0;
        return false;
    }
    OrdenarPontuacoes(*pontuacoes, *quantidade);
    return true;
}

bool SalvarPontuacoes(const char *caminho, const struct Pontuacao *pontuacoes, size_t quantidade)
{
    if (!caminho || (!pontuacoes && quantidade)) return false;
    /* Valida todos os dados antes de tocar no arquivo. */
    char iniciais[4];
    for (size_t i = 0; i < quantidade; i++)
        if (pontuacoes[i].iniciais[3] != '\0' ||
            !ValidarIniciais(pontuacoes[i].iniciais, iniciais) || pontuacoes[i].valor < 0)
            return false;
    if (!quantidade) return true;
    FILE *arquivo = AbrirArquivo(caminho, "ab+");
    if (!arquivo) return false;
    /* Protege o ultimo registro de arquivos editados sem quebra de linha. */
    bool sucesso = fseek(arquivo, 0, SEEK_END) == 0;
    long tamanho = sucesso ? ftell(arquivo) : -1;
    if (tamanho < 0) sucesso = false;
    if (sucesso && tamanho > 0)
    {
        sucesso = fseek(arquivo, -1, SEEK_END) == 0;
        int ultimo = sucesso ? fgetc(arquivo) : EOF;
        if (ultimo == EOF || fseek(arquivo, 0, SEEK_END) != 0) sucesso = false;
        if (sucesso && ultimo != '\n') sucesso = fputc('\n', arquivo) != EOF;
    }
    for (size_t i = 0; sucesso && i < quantidade; i++)
    {
        char linha[32];
        (void)ValidarIniciais(pontuacoes[i].iniciais, iniciais);
        int n = snprintf(linha, sizeof linha, "%s:%d", iniciais, pontuacoes[i].valor);
        sucesso = n >= 0 && (size_t)n < sizeof linha && EscreverLinha(arquivo, linha);
    }
    if (!FecharArquivo(arquivo)) sucesso = false;
    return sucesso;
}

void LiberarPontuacoes(struct Pontuacao *pontuacoes)
{
    free(pontuacoes);
}
