/**
 * @file cfg.h
 * @brief Módulo de construção e gerenciamento do Grafo de Fluxo de Controle (CFG).
 *
 * Implementa o pipeline clássico de otimização de compiladores:
 * 1. Eleição de instruções líderes de blocos básicos;
 * 2. Agrupamento sequencial de comandos em blocos básicos;
 * 3. Resolução de rótulos e conexão de arestas de sucessão (succs).
 */

#ifndef CFG_H
#define CFG_H

#include "common.h"

/**
 * @brief Constrói a estrutura completa do Grafo de Fluxo de Controle a partir das instruções carregadas.
 *
 * Executa as 3 fases determinísticas fundamentais:
 * - Fase 1: Identificação dos Líderes:
 *     * O primeiro comando do programa é sempre um líder;
 *     * O alvo de qualquer instrução de desvio (goto ou if...goto) é um líder;
 *     * O comando imediatamente subsequente a qualquer instrução de desvio é um líder.
 * - Fase 2: Particionamento em Blocos Básicos:
 *     * Cada instrução marcada como líder inicia um novo bloco básico;
 *     * O bloco agrega todas as instruções seguintes até, mas sem incluir, o próximo líder.
 * - Fase 3: Cálculo das Arestas de Sucessão (succs):
 *     * Desvio incondicional: conecta o bloco ao bloco que contém o rótulo de destino;
 *     * Desvio condicional: conecta ao destino do salto e também ao bloco seguinte em sequência (fallthrough);
 *     * Desvio condicional com else: conecta a ambos os blocos alvos explícitos;
 *     * Comandos sequenciais normais: conectam ao bloco imediatamente seguinte em ordem textual.
 *
 * @param cfg Ponteiro para a estrutura GrafoCFG contendo as instruções previamente carregadas.
 */
void cfg_construir(GrafoCFG *cfg);

/**
 * @brief Localiza o índice linear de uma instrução a partir de um nome de rótulo ou identificador de linha.
 *
 * Suporta correspondência textual exata normalizada, identificadores de bloco tipo bbN
 * e endereçamento numérico puro (linhas de código relativas).
 *
 * @param cfg Ponteiro para o grafo contendo o vetor de instruções.
 * @param rotulo Nome do rótulo a ser consultado (ex: "bb4", "LB01", "27").
 * @return Índice linear da instrução (0..N-1) se encontrada, ou -1 se o rótulo não existir.
 */
int cfg_busca_instrucao_por_rotulo(const GrafoCFG *cfg, const char *rotulo);

/**
 * @brief Determina o identificador do bloco básico que contém uma dada instrução.
 *
 * @param cfg Ponteiro para o grafo contendo a partição de blocos básicos.
 * @param indice_instr Índice linear da instrução no vetor de instruções.
 * @return ID do bloco básico correspondente, ou -1 caso a instrução não pertença a nenhum bloco.
 */
int cfg_busca_bloco_por_instrucao(const GrafoCFG *cfg, int indice_instr);

/**
 * @brief Desaloca com segurança toda a memória dinâmica alocada pelo grafo.
 *
 * Libera os vetores de instruções, os blocos básicos, seus índices internos
 * de instruções e suas respectivas listas de sucessores.
 *
 * @param cfg Ponteiro para o grafo a ser liberado.
 */
void cfg_liberar(GrafoCFG *cfg);

#endif /* CFG_H */
