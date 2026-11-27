#include "teclas.h"
#include "../../common/util.h"
#include <stdio.h>
#ifdef _WIN32
#include <conio.h>
#else
#include <unistd.h>
#include <sys/select.h>
#endif

/* Espera uma tecla sem exigir Enter e sem consumir CPU em um loop de polling. */
static int LerTeclaBruta(void)
{
#ifdef _WIN32
    return _getch();
#else
    unsigned char tecla;
    ssize_t lidos = read(STDIN_FILENO, &tecla, 1);
    return lidos == 1 ? tecla : EOF;
#endif
}

#ifndef _WIN32
/* No terminal ANSI, Esc sozinho deve ser distinguido de Esc [ A/B. */
static bool TeclaDisponivel(void)
{
    fd_set conjunto;
    FD_ZERO(&conjunto);
    FD_SET(STDIN_FILENO, &conjunto);
    struct timeval espera = {0, 60000};
    int pronto = select(STDIN_FILENO + 1, &conjunto, NULL, NULL, &espera);
    return pronto > 0;
}
#endif

enum Teclas PegarTeclas(void)
{
    int tecla = LerTeclaBruta();
    if (tecla == EOF || tecla == 3 || tecla == 4) return fim_entrada;
    if (tecla == '\r' || tecla == '\n') return enter;
#ifdef _WIN32
    if (tecla == 0 || tecla == 224)
    {
        tecla = LerTeclaBruta();
        if (tecla == 72) return cima;
        if (tecla == 80) return baixo;
        return invalida;
    }
    if (tecla == 27) return voltar;
#else
    if (tecla == 27)
    {
        if (!TeclaDisponivel()) return voltar;
        tecla = LerTeclaBruta();
        if ((tecla == '[' || tecla == 'O') && TeclaDisponivel())
        {
            tecla = LerTeclaBruta();
            if (tecla == 'A') return cima;
            if (tecla == 'B') return baixo;
        }
        return invalida;
    }
#endif
    return invalida;
}

/* Entrada limitada ao campo da moldura, com Backspace e sem scanf inseguro. */
enum ResultadoEntrada LerEntrada(short x, short y, char *destino, size_t capacidade)
{
    if (!destino || capacidade == 0) return ENTRADA_INVALIDA;
    size_t tamanho = 0, excedentes = 0;
    destino[0] = '\0';
    CursorPosition(x, y);
    MostrarCursor(true);
    enum ResultadoEntrada resultado = ENTRADA_OK;
    for (;;)
    {
        int tecla = LerTeclaBruta();
        if (tecla == EOF || tecla == 3 || tecla == 4) { resultado = ENTRADA_FIM; break; }
        if (tecla == '\r' || tecla == '\n')
        {
            if (excedentes) resultado = ENTRADA_INVALIDA;
            break;
        }
        if (tecla == 27) { resultado = ENTRADA_CANCELADA; break; }
#ifdef _WIN32
        if (tecla == 0 || tecla == 224) { (void)LerTeclaBruta(); continue; }
#endif
        if (tecla == 8 || tecla == 127)
        {
            if (excedentes) excedentes--;
            else if (tamanho)
            {
                destino[--tamanho] = '\0';
                PrintPosition((short)(x + tamanho), y, " ");
                CursorPosition((short)(x + tamanho), y);
            }
        }
        else if (tecla >= 32 && tecla <= 126 && tamanho + 1 < capacidade && !excedentes)
        {
            destino[tamanho++] = (char)tecla;
            destino[tamanho] = '\0';
            putchar(tecla);
            fflush(stdout);
        }
        else if (tecla >= 32)
        {
            if (excedentes < (size_t)-1) excedentes++;
        }
    }
    MostrarCursor(false);
    return resultado;
}
