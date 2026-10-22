#ifndef CFG_H
#define CFG_H

#include "common.h"

/* Executa o pipeline completo de construção do CFG:
   1. Identifica líderes (Algoritmo do Livro do Dragão)
   2. Particiona em blocos básicos
   3. Determina as arestas do grafo e os sucessores (succs) */
void cfg_construir(GrafoCFG *cfg);

/* Encontra o índice da instrução associada a um determinado rótulo */
int cfg_busca_instrucao_por_rotulo(const GrafoCFG *cfg, const char *rotulo);

/* Encontra o ID do bloco básico que contém uma dada instrução */
int cfg_busca_bloco_por_instrucao(const GrafoCFG *cfg, int indice_instr);

/* Libera toda a memória dinâmica alocada pelo grafo */
void cfg_liberar(GrafoCFG *cfg);

#endif /* CFG_H */
