#include "menu.h"
#include "../telas/telas.h"
#include "../teclas/teclas.h"
#include "../../common/util.h"
#include "../../backend/jogo/jogo.h"

/* Mover o cursor nao executa a opcao: apenas Enter confirma a selecao. */
enum Teclas MoverMenu(int *posicao, size_t quantidadeDeElementos)
{
    enum Teclas tecla = PegarTeclas();
    if ((tecla == cima && *posicao > 1) ||
        (tecla == baixo && (size_t)*posicao < quantidadeDeElementos))
    {
        PrintPosition(3, (short)*posicao, " ");
        *posicao += tecla == cima ? -1 : 1;
        PrintPosition(3, (short)*posicao, "X");
    }
    return tecla;
}

/* O tamanho do vetor e passado pelo chamador; sizeof de ponteiro nao serve. */
void MostrarMenu(const struct Moldura *moldura, const char *const opcoes[], size_t quantidade, int posicao)
{
    PrepararTela(moldura, (short)(quantidade + 2));
    for (size_t i = 0; i < quantidade; i++)
    {
        PrintPositionParam(2, (short)(i + 1), "[%c] %s", (int)(i + 1) == posicao ? 'X' : ' ', opcoes[i]);
    }
    TextoTela((short)(quantidade + 2), "Setas: selecionar | Enter: confirmar");
}

int SelecionarMenu(const struct Moldura *moldura, const char *const opcoes[], size_t quantidade)
{
    int posicao = 1;
    MostrarMenu(moldura, opcoes, quantidade, posicao);
    for (;;)
    {
        enum Teclas tecla = MoverMenu(&posicao, quantidade);
        if (tecla == enter) return posicao;
        if (tecla == voltar || tecla == fim_entrada) return 0;
    }
}

/* Cada submenu retorna naturalmente ao menu principal, sem recursao. */
void IniciarMenu(const struct Moldura *moldura)
{
    const char *opcoes[] = {"Jogar", "Pontuações", "Créditos", "Sair"};
    for (;;)
    {
        switch (SelecionarMenu(moldura, opcoes, sizeof opcoes / sizeof opcoes[0]))
        {
            case 1: IniciarJogo(moldura); break;
            case 2: ExibirPontuacoes(moldura); break;
            case 3: ExibirCreditos(moldura); break;
            case 0:
            case 4: return;
            default: break;
        }
    }
}
