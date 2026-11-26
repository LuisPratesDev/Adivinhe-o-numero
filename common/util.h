#ifndef util_h
#define util_h

#include <stddef.h>

struct ResultadoString RepetirString(
    char string[],
    char* ponteiro, 
    size_t capacidade,
    size_t quantidade
);

void CursorPosition(
    short x,
    short y
);

void PrintPosition(
    short x,
    short y,
    char* mensagem
);

#endif