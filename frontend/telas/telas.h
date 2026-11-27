#ifndef TELAS_H
#define TELAS_H

#include <stddef.h>
#include "../../common/estruturas.h"

#define LARGURA_TELA 50
#define ALTURA_TELA 16

void Estrutura(const struct Moldura *moldura, size_t base, short altura);
void PrepararTela(const struct Moldura *moldura, short altura);
void ExibirPontuacoes(const struct Moldura *moldura);
void ExibirCreditos(const struct Moldura *moldura);
void AguardarVoltar(short linha);
void TextoTela(short linha, const char *texto);

#endif
