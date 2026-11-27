#ifndef TECLAS_H
#define TECLAS_H

#include <stddef.h>
#include "../../common/enums.h"

enum Teclas PegarTeclas(void);
enum ResultadoEntrada LerEntrada(short x, short y, char *destino, size_t capacidade);

#endif
