#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

#define MAX_LINHA 512
#define MAX_NOME_ROTULO 64
#define MAX_TEXTO_INSTR 256

/* Tipos de Instruções C3E */
typedef enum {
    INSTR_LABEL,           /* Rótulo isolado: "LB001:", "<bb 2>:" */
    INSTR_GOTO,            /* Desvio incondicional: "goto LB000;" */
    INSTR_IF_GOTO,         /* Desvio condicional: "if a > 0 goto bb4" */
    INSTR_IF_GOTO_ELSE,    /* Desvio condicional com else: "if ... goto LB1; else goto LB2;" */
    INSTR_ASSIGN_1,        /* Atribuição de 1 operando (cópia / unário): "t1 = t0", "x = -y" */
    INSTR_ASSIGN_2,        /* Atribuição de 2 operandos (binária): "t0 = t0 + 1", "T1 = n * 4" */
    INSTR_OTHER            /* Outros comandos de 3 endereços */
} TipoInstrucao;

/* Representação de uma Instrução C3E */
typedef struct {
    int indice;                          /* Posição sequencial no código (0..N-1) */
    char texto[MAX_TEXTO_INSTR];         /* Texto completo da instrução */
    TipoInstrucao tipo;                  /* Tipo classificado da instrução */
    char rotulo_proprio[MAX_NOME_ROTULO];/* Rótulo associado a esta instrução (se houver) */
    char alvo_salto1[MAX_NOME_ROTULO];   /* Rótulo do destino principal de salto */
    char alvo_salto2[MAX_NOME_ROTULO];   /* Rótulo do segundo destino (ramo else, se houver) */
    bool eh_lider;                       /* Flag que indica se esta instrução é líder de bloco */
} InstrucaoC3E;

/* Representação de um Bloco Básico do CFG */
typedef struct {
    int id;                              /* Identificador do bloco (ex: 1, 2, 3...) */
    char rotulo_bb[MAX_NOME_ROTULO];     /* Nome do bloco (ex: "<bb 2>" ou "Bloco 2") */
    int *indices_instrucoes;             /* Índices das instruções pertencentes a este bloco */
    int total_instrucoes;
    int capacidade_instrucoes;
    int *sucessores;                     /* IDs dos blocos básicos sucessores (succs) */
    int total_sucessores;
    int capacidade_sucessores;
} BlocoBasico;

/* Estrutura Central do Grafo de Fluxo de Controle */
typedef struct {
    InstrucaoC3E *instrucoes;
    int total_instrucoes;
    int capacidade_instrucoes;
    BlocoBasico *blocos;
    int total_blocos;
    int capacidade_blocos;
} GrafoCFG;

/* Funções utilitárias de manipulação de strings */
void trim_whitespace(char *str);
void normaliza_nome_rotulo(const char *orig, char *dest, size_t dest_sz);

#endif /* COMMON_H */
