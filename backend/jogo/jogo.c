#include "jogo.h"
#include "../arquivos/arquivos.h"
#include "../ranking/ranking.h"
#include "../validacao/validacao.h"
#include "../../frontend/telas/telas.h"
#include "../../frontend/menus/menu.h"
#include "../../frontend/teclas/teclas.h"
#include "../../common/util.h"
#include <stdio.h>
#include <stdlib.h>

/* Centraliza as regras para que tela, sorteio e pontuacao usem os mesmos dados. */
struct RegrasJogo ObterRegras(enum Dificuldade dificuldade)
{
    switch (dificuldade)
    {
        case facil: return (struct RegrasJogo){10, 5, 100, "Fácil"};
        case medio: return (struct RegrasJogo){50, 6, 200, "Médio"};
        case dificil: return (struct RegrasJogo){100, 7, 300, "Difícil"};
        default: return (struct RegrasJogo){0, 0, 0, "Inválida"};
    }
}

/* Vitoria: pontos base + 10 por tentativa nao utilizada. Derrota: zero. */
int CalcularPontuacao(enum Dificuldade dificuldade, int tentativasUsadas, bool acertou)
{
    struct RegrasJogo regras = ObterRegras(dificuldade);
    if (!acertou || tentativasUsadas < 1 || tentativasUsadas > regras.tentativas) return 0;
    return regras.pontosBase + 10 * (regras.tentativas - tentativasUsadas);
}

static enum Dificuldade EscolherDificuldade(const struct Moldura *moldura)
{
    const char *opcoes[] = 
    {
        "Fácil (1-10, 5 tentativas)", 
        "Médio (1-50, 6 tentativas)",
        "Difícil (1-100, 7 tentativas)", 
        "Voltar"
    };

    switch (SelecionarMenu(moldura, opcoes, sizeof opcoes / sizeof opcoes[0]))
    {
        case 1: return facil;
        case 2: return medio;
        case 3: return dificil;
        default: return nenhuma;
    }
}

static bool SolicitarIniciais(const struct Moldura *moldura, char iniciais[4])
{
    const char *aviso = "Use exatamente três letras de A a Z.";
    for (;;)
    {
        PrepararTela(moldura, 8);

        TextoTela(1, "IDENTIFICAÇÃO DO JOGADOR");
        TextoTela(3, aviso);
        TextoTela(5, "Iniciais:");
        TextoTela(7, "Enter: confirmar | Esc: voltar");

        char entrada[4];

        enum ResultadoEntrada estado = LerEntrada(12, 5, entrada, sizeof entrada);

        if (estado == ENTRADA_CANCELADA || estado == ENTRADA_FIM) return false;

        if (estado == ENTRADA_OK && ValidarIniciais(entrada, iniciais)) return true;

        aviso = "Iniciais inválidas! Digite três letras.";
    }
}

static void EstruturaDoJogo(const struct Moldura *moldura, const struct RegrasJogo *regras,
                            const char *iniciais, int usadas, const char *aviso)
{
    PrepararTela(moldura, 12);

    TextoTela(1, "ADIVINHE O NÚMERO");

    PrintPositionParam(2, 3, "Jogador: %s | %s", iniciais, regras->nome);
    PrintPositionParam(2, 4, "Intervalo: 1 a %d", regras->limite);
    PrintPositionParam(2, 5, "Tentativas restantes: %d/%d", regras->tentativas - usadas, regras->tentativas);
    
    TextoTela(7, aviso);
    TextoTela(9, "Palpite:");
    TextoTela(11, "Enter: confirmar | Esc: cancelar partida");
}

/* Uma partida concluida gera exatamente um registro, inclusive em derrota.
 * Cancelar antes da conclusao nao gera pontuacao. */
void IniciarJogo(const struct Moldura *moldura)
{
    enum Dificuldade dificuldade = EscolherDificuldade(moldura);
    if (dificuldade == nenhuma) return;
    struct Pontuacao resultado = {{0}, 0};
    if (!SolicitarIniciais(moldura, resultado.iniciais)) return;
    struct RegrasJogo regras = ObterRegras(dificuldade);
    int segredo = rand() % regras.limite + 1;
    int usadas = 0;
    bool acertou = false;
    char aviso[96] = "Digite um número para começar.";
    bool tentado[101] = {false};
    while (usadas < regras.tentativas)
    {
        EstruturaDoJogo(moldura, &regras, resultado.iniciais, usadas, aviso);
        char entrada[12];
        int palpite;
        enum ResultadoEntrada estado = LerEntrada(11, 9, entrada, sizeof entrada);
        if (estado == ENTRADA_CANCELADA || estado == ENTRADA_FIM) return;
        if (estado != ENTRADA_OK || !ValidarPalpite(entrada, regras.limite, &palpite))
        {
            snprintf(aviso, sizeof aviso, "Palpite inválido! Use números de 1 a %d.", regras.limite);
            continue;
        }
        if (tentado[palpite])
        {
            snprintf(aviso, sizeof aviso, "Já tentou %d. Escolha outro número.", palpite);
            continue;
        }
        tentado[palpite] = true;
        usadas++;
        if (palpite == segredo) { acertou = true; break; }
        snprintf(aviso, sizeof aviso, "O número secreto é %s que %d.", palpite < segredo ? "MAIOR" : "MENOR", palpite);
    }
    resultado.valor = CalcularPontuacao(dificuldade, usadas, acertou);
    bool salvo = SalvarPontuacoes(CAMINHO_PONTUACOES, &resultado, 1);
    PrepararTela(moldura, 12);
    TextoTela(1, acertou ? "PARABÉNS! Você acertou!" : "FIM DE JOGO! Tentativas esgotadas.");
    PrintPositionParam(2, 3, "Jogador: %s | %s", resultado.iniciais, regras.nome);
    PrintPositionParam(2, 4, "Número secreto: %d", segredo);
    PrintPositionParam(2, 5, "Tentativas usadas: %d/%d", usadas, regras.tentativas);
    PrintPositionParam(2, 7, "Pontuação: %d", resultado.valor);
    TextoTela(9, salvo ? "Pontuação salva no ranking!" : "Erro ao salvar pontuacoes.txt!");
    AguardarVoltar(12);
}
