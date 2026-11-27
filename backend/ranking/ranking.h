#ifndef RANKING_H
#define RANKING_H

#include <stdbool.h>
#include <stddef.h>
#include "../../common/estruturas.h"

/* Carrega registros validos e os ordena do maior para o menor. */
bool CarregarPontuacoes(const char *caminho, struct Pontuacao **pontuacoes, size_t *quantidade);
/* Acrescenta registros ao historico, sem apagar as partidas anteriores. */
bool SalvarPontuacoes(const char *caminho, const struct Pontuacao *pontuacoes, size_t quantidade);
void OrdenarPontuacoes(struct Pontuacao *pontuacoes, size_t quantidade);
void LiberarPontuacoes(struct Pontuacao *pontuacoes);

#endif
