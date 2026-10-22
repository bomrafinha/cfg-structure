#include "common.h"
#include "parser.h"
#include "cfg.h"
#include "io_formatter.h"

int main(int argc, char *argv[]) {
    printf("=====================================================\n");
    printf("   CFG Structure Engine - Analisador de Blocos Basicos\n");
    printf("   Compiladores - Prof. Dr. Ricardo Vargas Dorneles\n");
    printf("=====================================================\n");

    if (argc < 3) {
        fprintf(stderr, "\nUso:\n");
        fprintf(stderr, "  %s <arquivo_c3e_entrada> <arquivo_saida>\n\n", argv[0]);
        fprintf(stderr, "Exemplo:\n");
        fprintf(stderr, "  %s examples/exemplo_definicao.c3e saida.txt\n\n", argv[0]);
        return 1;
    }

    const char *arquivo_entrada = argv[1];
    const char *arquivo_saida = argv[2];

    printf("\n[1/4] Carregando e analisando instrucoes de: %s\n", arquivo_entrada);
    GrafoCFG cfg;
    memset(&cfg, 0, sizeof(GrafoCFG));

    if (!parser_carrega_arquivo(arquivo_entrada, &cfg)) {
        fprintf(stderr, "Erro fatal ao carregar arquivo de entrada.\n");
        return 1;
    }

    printf("      -> %d instrucoes de 3 enderecos reconhecidas.\n", cfg.total_instrucoes);

    printf("[2/4] Identificando lideres e construindo o Grafo de Fluxo de Controle (CFG)...\n");
    cfg_construir(&cfg);
    printf("      -> %d blocos basicos identificados.\n", cfg.total_blocos);

    printf("[3/4] Gravando resultado formatado em: %s\n", arquivo_saida);
    if (!io_grava_saida_cfg(arquivo_saida, &cfg)) {
        fprintf(stderr, "Erro fatal ao gravar arquivo de saida.\n");
        cfg_liberar(&cfg);
        return 1;
    }

    printf("[4/4] Processamento concluido com sucesso!\n");
    io_imprime_cfg_console(&cfg);

    cfg_liberar(&cfg);
    return 0;
}
