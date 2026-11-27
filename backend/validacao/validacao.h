#ifndef VALIDACAO_H
#define VALIDACAO_H

#include <stdbool.h>

bool ValidarIniciais(const char *entrada, char iniciais[4]);
bool ValidarPalpite(const char *entrada, int limite, int *palpite);

#endif
