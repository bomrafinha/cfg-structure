#include "io_formatter.h"

bool io_grava_saida_cfg(const char *caminho_arquivo, const GrafoCFG *cfg) {
    if (!cfg || !caminho_arquivo) return false;

    FILE *f = fopen(caminho_arquivo, "w");
    if (!f) {
        fprintf(stderr, "Erro: Nao foi possivel criar o arquivo de saida '%s'\n", caminho_arquivo);
        return false;
    }

    /* 1. Lista de sucessores de cada bloco básico */
    for (int b = 0; b < cfg->total_blocos; b++) {
        const BlocoBasico *bloco = &cfg->blocos[b];
        fprintf(f, "Bloco %d: succs {", bloco->id);
        for (int s = 0; s < bloco->total_sucessores; s++) {
            fprintf(f, " %d", bloco->sucessores[s]);
        }
        fprintf(f, " }\n");
    }

    fprintf(f, "\n");

    /* 2. Código particionado por bloco básico */
    for (int b = 0; b < cfg->total_blocos; b++) {
        const BlocoBasico *bloco = &cfg->blocos[b];
        fprintf(f, "%s:\n", bloco->rotulo_bb);

        for (int i = 0; i < bloco->total_instrucoes; i++) {
            int idx = bloco->indices_instrucoes[i];
            fprintf(f, "%s\n", cfg->instrucoes[idx].texto);
        }

        if (b + 1 < cfg->total_blocos) {
            fprintf(f, "\n");
        }
    }

    fclose(f);
    return true;
}

void io_imprime_cfg_console(const GrafoCFG *cfg) {
    if (!cfg) return;

    printf("\n=== Estrutura do Grafo de Fluxo de Controle (CFG) ===\n\n");

    /* Lista de sucessores */
    for (int b = 0; b < cfg->total_blocos; b++) {
        const BlocoBasico *bloco = &cfg->blocos[b];
        printf("Bloco %d: succs {", bloco->id);
        for (int s = 0; s < bloco->total_sucessores; s++) {
            printf(" %d", bloco->sucessores[s]);
        }
        printf(" }\n");
    }

    printf("\n");

    /* Blocos com suas instruções */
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
