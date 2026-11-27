#ifndef MENU_H
#define MENU_H

#include <stddef.h>
#include "../../common/enums.h"
#include "../../common/estruturas.h"

enum Teclas MoverMenu(int *posicao, size_t quantidadeDeElementos);
void MostrarMenu(const struct Moldura *moldura, const char *const opcoes[], size_t quantidade, int posicao);
/* Retorna a opcao de 1 a N, ou zero quando o jogador volta/encerra a entrada. */
int SelecionarMenu(const struct Moldura *moldura, const char *const opcoes[], size_t quantidade);
void IniciarMenu(const struct Moldura *moldura);

#endif
