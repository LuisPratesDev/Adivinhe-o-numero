#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "../frontend/menus/menu.h"
#include "../frontend/telas/telas.h"
#include "../backend/arquivos/arquivos.h"
#include "../common/util.h"

int main(void)
{
    /* Inicializacao unica: arquivos, gerador pseudoaleatorio e console. */
    if (!InicializarArquivos())
    {
        fputs("Não foi possível localizar a pasta do executável.\n", stderr);
        return EXIT_FAILURE;
    }
    srand((unsigned int)time(NULL));
    ConfigurarConsole();
    const struct Moldura moldura = {"╔", "╗", "╚", "╝", "═", "║"};
    IniciarMenu(&moldura);
    LimparArea(ALTURA_TELA + 2);
    RestaurarConsole();
    return EXIT_SUCCESS;
}
