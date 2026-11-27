#include "telas.h"
#include "../../common/util.h"
#include "../teclas/teclas.h"
#include "../../backend/ranking/ranking.h"
#include "../../backend/arquivos/arquivos.h"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>

/* Desenha a mesma moldura de bordas duplas do menu original. */

void Estrutura(
    const struct Moldura *moldura, 
    size_t base, 
    short altura
)
{
    if (!moldura || !base || altura < 1) return;

    size_t tamanho = strlen(moldura->horizontal);

    if (!tamanho || base > (SIZE_MAX - 1) / tamanho) return;

    size_t capacidade = base * tamanho + 1;

    char *horizontal = malloc(capacidade);

    char *espacos = malloc(base + 1);

    if (!horizontal || !espacos) { free(horizontal); free(espacos); return; }

    struct ResultadoString linha = RepetirString(moldura->horizontal, horizontal, capacidade, base);
    struct ResultadoString vazio = RepetirString(" ", espacos, base + 1, base);

    if (linha.sucesso && vazio.sucesso)
    {
        PrintPositionParam(
            0, 0, 
            "%s%s%s", 
            moldura->superiorEsquerdo, 
            linha.dado, 
            moldura->superiorDireito
        );

        for (short y = 1; y <= altura; y++)
            PrintPositionParam(
                0, y, 
                "%s%s%s", 
                moldura->vertical, 
                vazio.dado,
                moldura->vertical
            );

        PrintPositionParam(
            0, (short)(altura + 1), 
            "%s%s%s", 
            moldura->inferiorEsquerdo, 
            linha.dado, 
            moldura->inferiorDireito
        );
    }

    free(horizontal);
    free(espacos);
}

/* Toda mudanca de conteudo passa pela limpeza da maior area utilizada. */
void PrepararTela(
    const struct Moldura *moldura, 
    short altura
)
{
    LimparArea(ALTURA_TELA + 2);
    Estrutura(moldura, LARGURA_TELA, altura);
}

/* Limita a linha a 48 caracteres, sem cortar sequencias UTF-8 no meio.
 * Os textos originais usam apenas caracteres de uma coluna. */
void TextoTela(
    short linha, 
    const char *texto
)
{
    char saida[(LARGURA_TELA - 2) * 4 + 1];

    size_t bytes = 0, colunas = 0;

    while (*texto && colunas < LARGURA_TELA - 2)
    {
        unsigned char c = (unsigned char)*texto;
        size_t n = c < 0x80 ? 1 : c < 0xE0 ? 2 : c < 0xF0 ? 3 : 4;
        if (c < 32 || c == 127 || (c >= 0x80 && c < 0xC2) || c > 0xF4)
        { saida[bytes++] = ' '; texto++; }
        else
        {
            size_t i = 1;
            while (i < n && texto[i] && ((unsigned char)texto[i] & 0xC0) == 0x80) i++;
            if (i != n) { saida[bytes++] = '?'; texto++; }
            else { memcpy(saida + bytes, texto, n); bytes += n; texto += n; }
        }
        colunas++;
    }
    while (colunas++ < LARGURA_TELA - 2) saida[bytes++] = ' ';
    saida[bytes] = '\0';
    PrintPosition(2, linha, saida);
}

void AguardarVoltar(short linha)
{
    TextoTela(linha, "[X] Voltar (Enter ou Esc)");
    enum Teclas tecla;
    do { tecla = PegarTeclas(); }
    while (tecla != enter && tecla != voltar && tecla != fim_entrada);
}

/* Mostra todos os registros em paginas para nunca ultrapassar a moldura. */
void ExibirPontuacoes(
    const struct Moldura *moldura
)
{
    struct Pontuacao *lista = NULL;
    size_t quantidade = 0;
    bool sucesso = CarregarPontuacoes(
        CAMINHO_PONTUACOES, 
        &lista, 
        &quantidade
    );

    const size_t porPagina = 10;

    size_t pagina = 0;
    size_t paginas = quantidade ? (quantidade - 1) / porPagina + 1 : 1;

    for (;;)
    {
        PrepararTela(moldura, ALTURA_TELA);
        TextoTela(1, "PONTUAÇÕES - Ranking");
        TextoTela(2, "Posição    Iniciais    Pontos");
        if (!sucesso) TextoTela(4, "Erro ao carregar pontuacoes.txt.");
        else if (!quantidade) TextoTela(4, "Nenhuma partida registrada.");
        else
        {
            size_t inicio = pagina * porPagina;
            size_t restantes = quantidade - inicio;
            size_t exibidos = restantes < porPagina ? restantes : porPagina;
            for (size_t i = 0; i < exibidos; i++)
            {
                char linha[96];
                snprintf(linha, sizeof linha, "%7zu    %-8s    %d", inicio + i + 1,
                         lista[inicio + i].iniciais, lista[inicio + i].valor);
                TextoTela((short)(3 + i), linha);
            }
        }
        PrintPositionParam(2, 14, "Página %zu/%zu", pagina + 1, paginas);
        TextoTela(15, "Setas: página anterior/próxima");
        TextoTela(16, "[X] Voltar (Enter ou Esc)");
        enum Teclas tecla;
        do { tecla = PegarTeclas(); }
        while (tecla == invalida || (tecla == cima && pagina == 0) || (tecla == baixo && pagina + 1 == paginas));
        if (tecla == cima) pagina--;
        else if (tecla == baixo) pagina++;
        else break;
    }
    
    LiberarPontuacoes(lista);
}

/* Le o arquivo a cada pagina; a navegacao nao depende do tamanho do texto. */
void ExibirCreditos(const struct Moldura *moldura)
{
    FILE *arquivo = AbrirArquivo(CAMINHO_CREDITOS, "r");
    char *linha = NULL;
    size_t capacidade = 0, pagina = 0;
    const size_t porPagina = 12;
    for (;;)
    {
        PrepararTela(moldura, ALTURA_TELA);
        TextoTela(1, "CRÉDITOS");
        if (!arquivo)
        {
            TextoTela(4, "Não foi possível abrir data/creditos.txt.");
            AguardarVoltar(16);
            break;
        }
        rewind(arquivo);
        enum ResultadoLeitura leitura = LEITURA_SUCESSO;
        for (size_t i = 0; i < pagina * porPagina && leitura == LEITURA_SUCESSO; i++)
            leitura = LerLinha(arquivo, &linha, &capacidade);
        for (size_t i = 0; i < porPagina && leitura == LEITURA_SUCESSO; i++)
        {
            leitura = LerLinha(arquivo, &linha, &capacidade);
            if (leitura == LEITURA_SUCESSO) TextoTela((short)(2 + i), linha);
            else if (leitura == LEITURA_FIM && i == 0 && pagina == 0) TextoTela(4, "Arquivo de créditos vazio.");
        }
        if (leitura == LEITURA_SUCESSO) leitura = LerLinha(arquivo, &linha, &capacidade);
        if (leitura == LEITURA_ERRO) TextoTela(14, "Erro durante a leitura dos créditos.");
        else PrintPositionParam(2, 14, "Página %zu", pagina + 1);
        TextoTela(15, "Setas: página anterior/próxima");
        TextoTela(16, "[X] Voltar (Enter ou Esc)");
        enum Teclas tecla;
        do { tecla = PegarTeclas(); }
        while (tecla == invalida || (tecla == cima && !pagina) || (tecla == baixo && leitura != LEITURA_SUCESSO));
        if (tecla == cima) pagina--;
        else if (tecla == baixo) pagina++;
        else break;
    }
    free(linha);
    if (arquivo) FecharArquivo(arquivo);
}
