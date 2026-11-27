# Jogo de Adivinhação

Um jogo de terminal escrito em C no qual você precisa descobrir um número secreto antes de esgotar suas tentativas. O jogo oferece três dificuldades, dicas de maior/menor, registro de partidas por iniciais e ranking persistente em arquivo de texto. A interface utiliza molduras de bordas duplas e navegação pelo teclado.

## Como jogar

1. Abra `jogo.exe` e use as setas **↑ / ↓** para navegar pelo menu. Pressione **Enter** para confirmar.
2. Selecione **Jogar**, escolha uma dificuldade e informe exatamente três letras de A a Z como iniciais (por exemplo, `LFP`). Letras minúsculas são convertidas para maiúsculas.
3. Digite um palpite e pressione **Enter**. O jogo informa se o número secreto é maior ou menor. Palpites inválidos ou repetidos não consomem tentativas. Use **Backspace** para corrigir a entrada.
4. Ao acertar ou esgotar as tentativas, veja o resultado e a pontuação. A partida concluída é registrada automaticamente. Pressione **Enter** ou **Esc** para voltar ao menu.

**Esc** permite voltar ou cancelar uma partida em andamento. Partidas canceladas não são registradas. No menu principal, **Sair** ou **Esc** encerra o programa.

### Dificuldades e pontuação

| Dificuldade | Intervalo | Tentativas | Pontos base | Pontuação máxima |
| --- | --- | ---: | ---: | ---: |
| Fácil | 1 a 10 | 5 | 100 | 140 |
| Médio | 1 a 50 | 6 | 200 | 250 |
| Difícil | 1 a 100 | 7 | 300 | 360 |

O intervalo e a quantidade de tentativas mudam em cada dificuldade. Os níveis mais difíceis têm mais tentativas porque a faixa de números é maior, mas recompensam o jogador com mais pontos.

Em caso de vitória:

```text
pontuação = pontos base + 10 × (tentativas disponíveis - tentativas utilizadas)
```

Exemplo: acertar no terceiro palpite no modo Médio vale `200 + 10 × (6 - 3) = 230` pontos. Uma derrota vale zero pontos e também é registrada.

### Ranking e créditos

- **Pontuações:** exibe todas as partidas válidas, da maior pontuação para a menor. Empates são ordenados pelas iniciais em ordem alfabética. Use as setas para navegar entre páginas de dez registros e Enter ou Esc para voltar.
- **Créditos:** lê `data/creditos.txt` e exibe o conteúdo dentro da moldura, com paginação quando necessário. Mantenha cada linha do arquivo com até 48 caracteres de uma coluna para que seja exibida integralmente.
- **Sair:** encerra o jogo e restaura a configuração do cursor do terminal.

## Compilação no Windows

### Requisitos

- Windows com terminal de console compatível com UTF-8 (Windows Terminal ou Prompt de Comando).
- GCC com MinGW-w64, com suporte ao padrão C17, instalado e disponível no `PATH`. Recomenda-se um toolchain MinGW-w64 de 64 bits atual, como o ambiente UCRT64 do MSYS2.
- Terminal com pelo menos 52 colunas e 18 linhas (recomenda-se 80 × 25).

Abra o terminal na **raiz do projeto** (a pasta que contém `app/`, `backend/`, `common/`, `frontend/` e `data/`). Confirme a instalação com `gcc --version` e execute o comando abaixo em uma única linha:

```powershell
gcc -std=c17 -Wall -Wextra -Wpedantic -O2 -static -finput-charset=UTF-8 -fexec-charset=UTF-8 app/main.c common/util.c backend/arquivos/arquivos.c backend/jogo/jogo.c backend/ranking/ranking.c backend/validacao/validacao.c frontend/menus/menu.c frontend/teclas/teclas.c frontend/telas/telas.c -o app/jogo.exe
```

O comando compila e vincula todos os módulos, gerando `app/jogo.exe`. A opção `-static` solicita a vinculação estática das bibliotecas disponíveis do compilador; bibliotecas de sistema do Windows continuam sendo necessárias.

Para executar no PowerShell:

```powershell
.\app\jogo.exe
```

No VS Code, abra a pasta raiz e pressione **Ctrl+Shift+B** para executar a tarefa `Compilar jogo (GCC)`, configurada em `.vscode/tasks.json`. Não compile apenas o arquivo que estiver aberto: o jogo depende dos outros módulos.

## Arquivos de dados

| Arquivo | Finalidade |
| --- | --- |
| `data/creditos.txt` | Créditos exibidos pelo jogo; editar o texto modifica a tela de créditos. |
| `data/pontuacoes.txt` | Histórico de partidas, criado na primeira gravação se estiver ausente. |

O ranking usa uma linha por partida, no formato `INICIAIS:PONTOS`:

```text
ABC:140
LFP:230
XYZ:0
```

Novas partidas são acrescentadas ao final do arquivo; o histórico anterior não é apagado. A ordenação é feita em memória quando a tela de ranking é aberta. Linhas malformadas são ignoradas. Arquivos com quebras de linha CRLF ou LF são aceitos, inclusive quando a última linha não termina com uma quebra. O arquivo original está vazio e não contém registros fictícios.

O programa localiza os arquivos em relação à pasta do executável, e não à pasta em que o terminal foi aberto. Ele aceita o layout de desenvolvimento (`app/jogo.exe` e `../data/`) e o de distribuição (`jogo.exe` e `data/` lado a lado). Se não encontrar uma pasta `data`, tenta criá-la ao lado do executável. Se não houver permissão de escrita, avisa que não conseguiu salvar a pontuação. Se os créditos estiverem ausentes, a tela informa o problema sem impedir o jogo.

O antigo `config.txt` foi removido, pois não é utilizado. Execute apenas uma instância do jogo por vez se compartilhar o mesmo arquivo de pontuações; não há bloqueio concorrente do arquivo.

## Distribuição do executável

Depois de compilar no Windows, você pode entregar uma pasta ou ZIP com apenas estes itens:

```text
Jogo_de_adivinhacao/
├── jogo.exe
└── data/
    ├── creditos.txt
    └── pontuacoes.txt
```

O jogador não precisa instalar o GCC nem receber o código-fonte. O computador precisa ser compatível com a arquitetura e versão de Windows do executável e possuir suas dependências de runtime. A compilação com `-static` reduz as dependências externas do toolchain; teste em outro Windows antes de distribuir.

É possível jogar com somente o `jogo.exe`, desde que consiga executar o programa. O jogo tenta criar a pasta `data` automaticamente e criar o arquivo de pontuações ao salvar a primeira partida, se houver permissão de escrita. Entretanto, **os créditos originais e o histórico anterior não estão embutidos no executável**. Para a experiência completa, distribua também a pasta `data`.

## Organização do código

```text
Jogo_de_adivinhacao/
├── .vscode/tasks.json     # Tarefa de compilação de todos os módulos
├── app/main.c             # Inicialização e encerramento
├── backend/
│   ├── arquivos/          # Caminhos e operações de arquivo
│   ├── jogo/              # Regras, sorteio, tentativas e pontuação
│   ├── ranking/           # Carregamento, ordenação e persistência
│   └── validacao/         # Validação de iniciais e palpites
├── common/
│   ├── enums.h            # Todas as enumerações próprias do projeto
│   ├── estruturas.h       # Todas as estruturas próprias do projeto
│   ├── util.c             # Cursor, limpeza e funções de texto
│   └── util.h
├── data/                  # Créditos e histórico de partidas
├── frontend/
│   ├── menus/             # Seleção e navegação entre opções
│   ├── teclas/            # Entrada de teclado
│   └── telas/             # Molduras, ranking e créditos
├── tests/                 # Testes de unidade e integração
├── .gitignore
└── README.md
```

A moldura é compartilhada por todas as telas através de `struct Moldura`. `PrepararTela()` sempre chama `LimparArea()` antes de desenhar o próximo conteúdo. `struct ResultadoString` e `struct Pontuacao` são definidos apenas em `common/estruturas.h`, que inclui `<stdbool.h>` e tem proteção contra inclusão múltipla. Os demais cabeçalhos incluem diretamente as dependências necessárias, evitando declarações de estruturas com escopo indevido e redefinições.


## Créditos

Desenvolvido por Luis Fernando. Projeto escrito em C, utilizando GCC (GNU Compiler Collection). Os créditos originais estão preservados em `data/creditos.txt`.
