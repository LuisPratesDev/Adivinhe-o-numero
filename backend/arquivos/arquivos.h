#ifndef ARQUIVOS_H
#define ARQUIVOS_H

#include <stdio.h>
#include <stdbool.h>
#include <stddef.h>
#include "../../common/enums.h"

#define CAMINHO_PONTUACOES "data/pontuacoes.txt"
#define CAMINHO_CREDITOS "data/creditos.txt"

bool InicializarArquivos(void);
FILE *AbrirArquivo(const char *caminho, const char *modo);
enum ResultadoLeitura LerLinha(FILE *arquivo, char **linha, size_t *capacidade);
bool EscreverLinha(FILE *arquivo, const char *linha);
bool FecharArquivo(FILE *arquivo);

#endif
