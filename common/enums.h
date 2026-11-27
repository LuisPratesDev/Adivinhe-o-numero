#ifndef ENUMS_H
#define ENUMS_H

/* Tipos compartilhados pelos modulos de entrada, jogo e arquivos. */
enum Teclas { 
    cima, 
    baixo, 
    invalida, 
    enter, 
    voltar, 
    fim_entrada 
};

enum Dificuldade { 
    facil, 
    medio, 
    dificil, 
    nenhuma 
};

enum ResultadoLeitura { 
    LEITURA_ERRO = -1, 
    LEITURA_FIM = 0, 
    LEITURA_SUCESSO = 1 
};

enum ResultadoEntrada { 
    ENTRADA_OK, 
    ENTRADA_INVALIDA, 
    ENTRADA_CANCELADA, 
    ENTRADA_FIM 
};

#endif
