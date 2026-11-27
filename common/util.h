#ifndef UTIL_H
#define UTIL_H

#include <stddef.h>
#include "estruturas.h"

struct ResultadoString RepetirString(const char *string, char *ponteiro,
                                     size_t capacidade, size_t quantidade);
void CursorPosition(short x, short y);
void PrintPosition(short x, short y, const char *mensagem);
void PrintPositionParam(short x, short y, const char *formato, ...);
void LimparArea(short y);
void ConfigurarConsole(void);
void RestaurarConsole(void);
void MostrarCursor(bool mostrar);

#endif
