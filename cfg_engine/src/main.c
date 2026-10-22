/**
 * @file main.c
 * @brief Ponto de entrada CLI para o CFG Structure Engine.
 *
 * Gerencia a interface de linha de comando, coordena o ciclo de vida
 * das estruturas do grafo e direciona a execução das fases de análise,
 * construção e emissão do Grafo de Fluxo de Controle (CFG).
 */

#include "common.h"
#include "parser.h"
#include "cfg.h"
#include "io_formatter.h"

/**
 * @brief Função principal da aplicação CLI.
 *
 * Espera exatamente 2 parâmetros posicionais via linha de comando:
 * - argv[1]: Caminho do arquivo de entrada com as instruções em C3E;
 * - argv[2]: Caminho do arquivo de saída onde o resultado será gravado.
 *
 * @param argc Quantidade de argumentos passados na linha de comando.
 * @param argv Vetor de strings contendo os argumentos.
 * @return 0 em caso de execução bem-sucedida, 1 em caso de erro.
 */
int main(int argc, char *argv[]) {
    printf("=====================================================\n");
    printf("   CFG Structure Engine - Control Flow Graph Builder\n");
    printf("   Analise de Blocos Basicos e Fluxo de Controle C3E\n");
    printf("=====================================================\n");

    /* Validação dos argumentos fornecidos */
    if (argc < 3) {
        fprintf(stderr, "\nUso:\n");
        fprintf(stderr, "  %s <arquivo_c3e_entrada> <arquivo_saida>\n\n", argv[0]);
        fprintf(stderr, "Exemplo:\n");
        fprintf(stderr, "  %s examples/exemplo_definicao.c3e output/saida.txt\n\n", argv[0]);
        return 1;
    }

    const char *arquivo_entrada = argv[1];
    const char *arquivo_saida = argv[2];

    /* Fase 1: Inicialização e carga do arquivo de entrada */
    printf("\n[1/4] Carregando e analisando instrucoes de: %s\n", arquivo_entrada);
    GrafoCFG cfg;
    memset(&cfg, 0, sizeof(GrafoCFG));

    if (!parser_carrega_arquivo(arquivo_entrada, &cfg)) {
        fprintf(stderr, "Erro fatal ao carregar arquivo de entrada.\n");
        return 1;
    }

    printf("      -> %d instrucoes de 3 enderecos reconhecidas.\n", cfg.total_instrucoes);

    /* Fase 2: Eleição de líderes e particionamento em blocos básicos */
    printf("[2/4] Identificando lideres e construindo o Grafo de Fluxo de Controle (CFG)...\n");
    cfg_construir(&cfg);
    printf("      -> %d blocos basicos identificados.\n", cfg.total_blocos);

    /* Fase 3: Gravação do resultado no arquivo de saída */
    printf("[3/4] Gravando resultado formatado em: %s\n", arquivo_saida);
    if (!io_grava_saida_cfg(arquivo_saida, &cfg)) {
        fprintf(stderr, "Erro fatal ao gravar arquivo de saida.\n");
        cfg_liberar(&cfg);
        return 1;
    }

    /* Fase 4: Apresentação no console e desalocação segura de memória */
    printf("[4/4] Processamento concluido com sucesso!\n");
    io_imprime_cfg_console(&cfg);

    cfg_liberar(&cfg);
    return 0;
}
