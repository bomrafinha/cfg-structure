/**
 * @file common.h
 * @brief Definições globais, estruturas de dados e tipos fundamentais do CFG Structure Engine.
 *
 * Este cabeçalho centraliza as constantes dimensionais, os tipos enumerados
 * de instruções em Código de Três Endereços (C3E), as estruturas que representam
 * instruções individuais, blocos básicos e o grafo de fluxo de controle (CFG),
 * além de utilitários auxiliares de manipulação de cadeias de caracteres.
 */

#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <ctype.h>

/**
 * @defgroup LimitesDimensionais Limites de buffers estáticos e dinâmicos
 * @{
 */
#define MAX_LINHA 512           /**< Tamanho máximo de uma linha lida do arquivo-fonte. */
#define MAX_NOME_ROTULO 64      /**< Capacidade para identificadores de rótulos (labels). */
#define MAX_TEXTO_INSTR 256     /**< Tamanho máximo do texto canônico de uma instrução. */
/** @} */

/**
 * @brief Classificação semântica das instruções de Código de Três Endereços (C3E).
 *
 * Utilizada pelo analisador sintático e pelo algoritmo de fluxo de controle para
 * determinar líderes de blocos e arestas de sucessão.
 */
typedef enum {
    INSTR_LABEL,           /**< Rótulo isolado que marca um ponto de desvio (ex: "LB001:", "<bb 2>:"). */
    INSTR_GOTO,            /**< Desvio incondicional para um rótulo alvo (ex: "goto LB000;"). */
    INSTR_IF_GOTO,         /**< Desvio condicional simples com salto se verdadeiro (ex: "if a > 0 goto bb4"). */
    INSTR_IF_GOTO_ELSE,    /**< Desvio condicional duplo com cláusula else (ex: "if ... goto LB1; else goto LB2;"). */
    INSTR_ASSIGN_1,        /**< Atribuição de cópia ou unária com 1 operando (ex: "t1 = t0", "x = -y"). */
    INSTR_ASSIGN_2,        /**< Atribuição aritmética/lógica com 2 operandos (ex: "t0 = t0 + 1", "T1 = n * 4"). */
    INSTR_OTHER            /**< Outros comandos de três endereços não categorizados acima. */
} TipoInstrucao;

/**
 * @brief Estrutura que representa uma instrução C3E individual na lista linear do programa.
 */
typedef struct {
    int indice;                          /**< Índice sequencial linear da instrução no programa (0..N-1). */
    char texto[MAX_TEXTO_INSTR];         /**< Texto integral da instrução para emissão na saída. */
    TipoInstrucao tipo;                  /**< Categoria sintática e funcional da instrução. */
    char rotulo_proprio[MAX_NOME_ROTULO];/**< Rótulo normalizado associado ao início desta instrução (se houver). */
    char alvo_salto1[MAX_NOME_ROTULO];   /**< Rótulo do destino principal do salto (incondicional ou ramo then). */
    char alvo_salto2[MAX_NOME_ROTULO];   /**< Rótulo do destino alternativo do salto (ramo else, se existir). */
    bool eh_lider;                       /**< Indica se esta instrução foi eleita líder de um bloco básico. */
} InstrucaoC3E;

/**
 * @brief Estrutura que modela um Bloco Básico (Basic Block) no Grafo de Fluxo de Controle.
 *
 * Um bloco básico é uma sequência de instruções executadas linearmente,
 * onde a entrada se dá exclusivamente pela primeira instrução e a saída
 * ocorre unicamente pela última instrução.
 */
typedef struct {
    int id;                              /**< Identificador numérico do bloco básico (ex: 1, 2, 3...). */
    char rotulo_bb[MAX_NOME_ROTULO];     /**< Rótulo textual formatado do bloco (ex: "<bb 2>" ou "Bloco 2"). */
    int *indices_instrucoes;             /**< Vetor dinâmico contendo os índices lineares das instruções do bloco. */
    int total_instrucoes;                /**< Quantidade de instruções atualmente agregadas neste bloco. */
    int capacidade_instrucoes;           /**< Capacidade alocada para o vetor de instruções. */
    int *sucessores;                     /**< Vetor dinâmico com os IDs dos blocos básicos sucessores (succs). */
    int total_sucessores;                /**< Quantidade de arestas direcionadas saintes deste bloco. */
    int capacidade_sucessores;           /**< Capacidade alocada para o vetor de sucessores. */
} BlocoBasico;

/**
 * @brief Estrutura central agregadora do Grafo de Fluxo de Controle (CFG).
 *
 * Contém a lista completa de instruções decodificadas, bem como a partição
 * em blocos básicos e as conexões do grafo.
 */
typedef struct {
    InstrucaoC3E *instrucoes;            /**< Vetor dinâmico contendo todas as instruções lineares do programa. */
    int total_instrucoes;                /**< Número total de instruções carregadas. */
    int capacidade_instrucoes;           /**< Capacidade alocada do vetor de instruções. */
    BlocoBasico *blocos;                 /**< Vetor dinâmico contendo todos os blocos básicos particionados. */
    int total_blocos;                    /**< Número total de blocos gerados no grafo. */
    int capacidade_blocos;               /**< Capacidade alocada do vetor de blocos. */
} GrafoCFG;

/**
 * @brief Remove espaços em branco do início e do final de uma cadeia de caracteres (in-place).
 * @param str Ponteiro para a string a ser ajustada.
 */
void trim_whitespace(char *str);

/**
 * @brief Normaliza um identificador de rótulo para fins de comparação e busca.
 *
 * Remove pontuações delimitadoras (ex: '<', '>', ':', ';') e espaços,
 * garantindo compatibilidade entre variações sintáticas como "<bb 2>:", "bb2", "LB01:".
 *
 * @param orig String original do rótulo.
 * @param dest Buffer de destino para a string normalizada.
 * @param dest_sz Capacidade máxima do buffer de destino.
 */
void normaliza_nome_rotulo(const char *orig, char *dest, size_t dest_sz);

#endif /* COMMON_H */
