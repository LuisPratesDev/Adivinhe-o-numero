#include "util.h"
#include <stdio.h>
#include <string.h>
#include <stdarg.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#include <termios.h>
#endif

/* O chamador fornece e continua dono do buffer. Evita overflow no calculo. */
struct ResultadoString RepetirString(
    const char *string, 
    char *ponteiro,
    size_t capacidade, 
    size_t quantidade
)
{
    struct ResultadoString resultado = {NULL, false};

    if (!string || !ponteiro || capacidade == 0) return resultado;

    size_t tamanho = strlen(string);

    if (tamanho && quantidade > (capacidade - 1) / tamanho) return resultado;
    if (tamanho)
        for (size_t i = 0; i < quantidade; i++)
            memcpy(ponteiro + i * tamanho, string, tamanho);
            
    ponteiro[quantidade * tamanho] = '\0';
    resultado.dado = ponteiro;
    resultado.sucesso = true;
    return resultado;
}

#ifdef _WIN32
static UINT paginaOriginal;
static CONSOLE_CURSOR_INFO cursorOriginal;
static bool cursorObtido;
#else
static struct termios terminalOriginal;
static bool terminalAlterado;
#endif

void ConfigurarConsole(void)
{
#ifdef _WIN32
    paginaOriginal = GetConsoleOutputCP();
    SetConsoleOutputCP(CP_UTF8);
    cursorObtido = GetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorOriginal) != 0;
#else
    /* Uma unica mudanca de modo evita perder teclas entre leituras. */
    if (isatty(STDIN_FILENO) && tcgetattr(STDIN_FILENO, &terminalOriginal) == 0)
    {
        struct termios modo = terminalOriginal;
        modo.c_lflag &= (tcflag_t)~(ICANON | ECHO | ISIG);
        modo.c_cc[VMIN] = 1;
        modo.c_cc[VTIME] = 0;
        terminalAlterado = tcsetattr(STDIN_FILENO, TCSANOW, &modo) == 0;
    }
#endif
    MostrarCursor(false);
}

void RestaurarConsole(void)
{
#ifdef _WIN32
    if (cursorObtido)
        SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &cursorOriginal);
    if (paginaOriginal)
        SetConsoleOutputCP(paginaOriginal);
#else
    if (terminalAlterado) tcsetattr(STDIN_FILENO, TCSANOW, &terminalOriginal);
    MostrarCursor(true);
#endif
}

void MostrarCursor(bool mostrar)
{
    fflush(stdout);
#ifdef _WIN32
    CONSOLE_CURSOR_INFO info;
    HANDLE saida = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetConsoleCursorInfo(saida, &info))
    {
        info.bVisible = mostrar ? TRUE : FALSE;
        SetConsoleCursorInfo(saida, &info);
    }
#else
    if (isatty(STDOUT_FILENO))
        printf("\033[?25%c", mostrar ? 'h' : 'l');
    fflush(stdout);
#endif
}

void CursorPosition(short x, short y)
{
    fflush(stdout);
#ifdef _WIN32
    COORD coordenadas = {x, y};
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coordenadas);
#else
    printf("\033[%d;%dH", y + 1, x + 1);
#endif
}

void PrintPosition(short x, short y, const char *mensagem)
{
    CursorPosition(x, y);
    fputs(mensagem, stdout);
    fflush(stdout);
}

/* Argumentos variadicos preservam os tipos exigidos pelo formato de printf. */
void PrintPositionParam(short x, short y, const char *formato, ...)
{
    va_list argumentos;
    CursorPosition(x, y);
    va_start(argumentos, formato);
    vprintf(formato, argumentos);
    va_end(argumentos);
    fflush(stdout);
}

/* Limpa somente as linhas usadas pelas telas, sem escrever alem do buffer. */
void LimparArea(short y)
{
    fflush(stdout);
#ifdef _WIN32
    HANDLE saida = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_SCREEN_BUFFER_INFO info;
    if (GetConsoleScreenBufferInfo(saida, &info))
    {
        DWORD escritos;
        COORD inicio = {0, 0};
        if (y > info.dwSize.Y) y = info.dwSize.Y;
        if (y > 0)
        {
            DWORD total = (DWORD)info.dwSize.X * (DWORD)y;
            FillConsoleOutputCharacterW(saida, L' ', total, inicio, &escritos);
            FillConsoleOutputAttribute(saida, info.wAttributes, total, inicio, &escritos);
        }
    }
#else
    for (short linha = 0; linha < y; linha++)
    {
        CursorPosition(0, linha);
        fputs("\033[2K", stdout);
    }
#endif
    CursorPosition(0, 0);
    fflush(stdout);
}
