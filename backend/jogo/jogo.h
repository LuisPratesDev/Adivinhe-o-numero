#ifndef JOGO_H
#define JOGO_H

#include "../../common/estruturas.h"
#include "../../common/enums.h"

struct RegrasJogo ObterRegras(enum Dificuldade dificuldade);
int CalcularPontuacao(enum Dificuldade dificuldade, int tentativasUsadas, bool acertou);
void IniciarJogo(const struct Moldura *moldura);

#endif
