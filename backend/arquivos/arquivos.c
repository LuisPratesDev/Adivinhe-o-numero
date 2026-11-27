#ifndef _WIN32
#define _POSIX_C_SOURCE 200809L
#endif
#include "arquivos.h"

#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#ifdef _WIN32
#include <windows.h>
#include <direct.h>
#include <wchar.h>
#else
#include <unistd.h>
#include <sys/stat.h>
#endif

/* Localiza data em relacao ao executavel, nunca ao terminal que o chamou.
 * O layout original usa app/jogo.exe; a distribuicao usa jogo.exe + data/.
 * Se a pasta nao existir, tenta cria-la para permitir gravar pontuacoes. */
bool InicializarArquivos(void)
{
#ifdef _WIN32
    wchar_t caminho[32768];
    DWORD tamanho = GetModuleFileNameW(NULL, caminho, (DWORD)(sizeof caminho / sizeof caminho[0]));
    if (!tamanho || tamanho >= sizeof caminho / sizeof caminho[0]) return false;
    wchar_t *barra = wcsrchr(caminho, L'\\');
    if (!barra) return false;
    bool emApp = false;
    *barra = L'\0';
    wchar_t *pasta = wcsrchr(caminho, L'\\');
    if (pasta) emApp = _wcsicmp(pasta + 1, L"app") == 0;
    /* Mantem a barra no caso de raiz de unidade (C:\\). */
    if (barra == caminho + 2 && caminho[1] == L':') { *barra = L'\\'; barra[1] = L'\0'; }
    if (_wchdir(caminho) != 0) return false;
    DWORD dados = GetFileAttributesW(L"data");
    if (dados == INVALID_FILE_ATTRIBUTES && emApp)
    {
        DWORD pai = GetFileAttributesW(L"..\\data");
        if (pai != INVALID_FILE_ATTRIBUTES && (pai & FILE_ATTRIBUTE_DIRECTORY))
            if (_wchdir(L"..") != 0) return false;
    }
    (void)_wmkdir(L"data");
#else
    char caminho[4096];
    ssize_t tamanho = readlink("/proc/self/exe", caminho, sizeof caminho - 1);
    if (tamanho <= 0 || (size_t)tamanho >= sizeof caminho - 1) return false;
    caminho[tamanho] = '\0';
    char *barra = strrchr(caminho, '/').
    if (!barra) return false;
    *barra = '\0';
    const char *pasta = strrchr(caminho, '/');
    bool emApp = pasta && strcmp(pasta + 1, "app") == 0;
    if (chdir(*caminho ? caminho : "/") != 0) return false;
    struct stat dados;
    if (stat("data", &dados) != 0 && emApp && stat("../data", &dados) == 0 && S_ISDIR(dados.st_mode))
        if (chdir("..") != 0) return false;
    (void)mkdir("data", 0755);
#endif
    return true;
}


/* As funcoes abaixo mantem o contrato de abertura, leitura e fechamento. */
FILE* AbrirArquivo(const char* caminho, const char* modo)
{
    if (!caminho || !modo)
        return NULL;

    return fopen(caminho, modo);
}

enum ResultadoLeitura LerLinha(
    FILE* arquivo,
    char** linha,
    size_t* capacidade
)
{
    if (!arquivo || !linha || !capacidade)
        return LEITURA_ERRO;

    if (*linha != NULL && *capacidade == 0)
        return LEITURA_ERRO;

    if (*linha == NULL)
    {
        *capacidade = 128;
        *linha = malloc(*capacidade);

        if (!*linha)
        {
            *capacidade = 0;
            return LEITURA_ERRO;
        }
    }

    size_t tamanho = 0;
    int caractere;

    while ((caractere = fgetc(arquivo)) != EOF)
    {
        if (caractere == '\n')
            break;

        if (tamanho >= *capacidade - 1)
        {
            if (*capacidade > SIZE_MAX / 2)
                return LEITURA_ERRO;

            size_t novaCapacidade = *capacidade * 2;

            char* novaLinha = realloc(*linha, novaCapacidade);

            if (!novaLinha)
                return LEITURA_ERRO;

            *linha = novaLinha;
            *capacidade = novaCapacidade;
        }

        /* NUL embutido nao deve esconder o restante de uma linha invalida. */
        (*linha)[tamanho++] = caractere == 0 ? '\1' : (char)caractere;
    }

    if (ferror(arquivo))
        return LEITURA_ERRO;

    if (caractere == EOF && tamanho == 0)
        return LEITURA_FIM;

    // Remove o CR de arquivos com quebra de linha Windows.
    if (tamanho > 0 && (*linha)[tamanho - 1] == '\r')
        tamanho--;

    (*linha)[tamanho] = '\0';

    return LEITURA_SUCESSO;
}

bool EscreverLinha(FILE* arquivo, const char* linha)
{
    if (!arquivo || !linha)
        return false;

    if (fputs(linha, arquivo) == EOF)
        return false;

    return fputc('\n', arquivo) != EOF;
}

bool FecharArquivo(FILE* arquivo)
{
    if (!arquivo)
        return false;

    return fclose(arquivo) == 0;
}
