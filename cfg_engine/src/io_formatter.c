/**
 * @file io_formatter.c
 * @brief Implementação da formatação de saída e serialização do Grafo de Fluxo de Controle (CFG).
 *
 * Emite os blocos básicos e suas listas de arestas sucessoras no formato
 * canônico de relatório do motor CFG.
 */

#include "io_formatter.h"

/**
 * @brief Grava o resultado do particionamento e o grafo de fluxo em arquivo de texto.
 *
 * O formato produzido é estruturado em duas etapas principais:
 * 1. Resumo tabular das arestas: cada linha descreve um bloco e seus sucessores:
 *    "Bloco X: succs { Y Z ... }"
 * 2. Detalhamento instrucional: para cada bloco "<bb X>:", lista as instruções que o compõem.
 *
 * @param caminho_arquivo Nome/caminho do arquivo de destino no sistema de arquivos.
 * @param cfg Ponteiro constante para a estrutura do GrafoCFG construído.
 * @return true se a escrita no arquivo foi concluída com sucesso, false caso contrário.
 */
bool io_grava_saida_cfg(const char *caminho_arquivo, const GrafoCFG *cfg) {
    if (!cfg || !caminho_arquivo) return false;

    FILE *f = fopen(caminho_arquivo, "w");
    if (!f) {
        fprintf(stderr, "Erro: Nao foi possivel criar o arquivo de saida '%s'\n", caminho_arquivo);
        return false;
    }

    /* 1. Mapeamento das listas de sucessores para cada bloco básico */
    for (int b = 0; b < cfg->total_blocos; b++) {
        const BlocoBasico *bloco = &cfg->blocos[b];
        fprintf(f, "Bloco %d: succs {", bloco->id);
        for (int s = 0; s < bloco->total_sucessores; s++) {
            fprintf(f, " %d", bloco->sucessores[s]);
        }
        fprintf(f, " }\n");
    }

    /* Linha em branco separadora entre o mapa de arestas e o código dos blocos */
    fprintf(f, "\n");

    /* 2. Código particionado em blocos básicos */
    for (int b = 0; b < cfg->total_blocos; b++) {
        const BlocoBasico *bloco = &cfg->blocos[b];
        fprintf(f, "%s:\n", bloco->rotulo_bb);

        for (int i = 0; i < bloco->total_instrucoes; i++) {
            int idx = bloco->indices_instrucoes[i];
            fprintf(f, "%s\n", cfg->instrucoes[idx].texto);
        }

        /* Espaçamento entre blocos consecutivos */
        if (b + 1 < cfg->total_blocos) {
            fprintf(f, "\n");
        }
    }

    fclose(f);
    return true;
}

/**
 * @brief Exibe na saída padrão (stdout) o relatório visual estruturado do CFG.
 *
 * Formata os blocos e as arestas para rápida inspeção durante testes e execuções no terminal.
 *
 * @param cfg Ponteiro constante para o GrafoCFG.
 */
void io_imprime_cfg_console(const GrafoCFG *cfg) {
    if (!cfg) return;

    printf("\n=== Estrutura do Grafo de Fluxo de Controle (CFG) ===\n\n");

    /* Tabela de sucessores */
    for (int b = 0; b < cfg->total_blocos; b++) {
        const BlocoBasico *bloco = &cfg->blocos[b];
        printf("Bloco %d: succs {", bloco->id);
        for (int s = 0; s < bloco->total_sucessores; s++) {
            printf(" %d", bloco->sucessores[s]);
        }
        printf(" }\n");
    }

    printf("\n");

    /* Blocos e instruções associadas */
    for (int b = 0; b < cfg->total_blocos; b++) {
        const BlocoBasico *bloco = &cfg->blocos[b];
        printf("%s:\n", bloco->rotulo_bb);

        for (int i = 0; i < bloco->total_instrucoes; i++) {
            int idx = bloco->indices_instrucoes[i];
            printf("  %s\n", cfg->instrucoes[idx].texto);
        }

        printf("\n");
    }
}
