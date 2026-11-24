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
 * @brief Exibe as instruções de uso da ferramenta na linha de comando.
 *
 * @param nome_programa Nome do executável invocado (argv[0]).
 */
static void imprimir_uso(const char *nome_programa) {
    fprintf(stderr, "\nUso:\n");
    fprintf(stderr, "  %s <arquivo_c3e_entrada> [arquivo_saida]\n\n", nome_programa);
    fprintf(stderr, "Exemplos:\n");
    fprintf(stderr, "  %s examples/exemplo_definicao.c3e output/saida.txt\n", nome_programa);
    fprintf(stderr, "  %s examples/exemplo_definicao.c3e\n\n", nome_programa);
}

/**
 * @brief Função principal da aplicação CLI.
 *
 * Modos de invocação suportados:
 * - 2 argumentos (argc >= 3): utiliza argv[1] como entrada e argv[2] como saída;
 * - 1 argumento  (argc == 2): utiliza argv[1] como entrada e "saida_cfg.txt" como saída padrão;
 * - 0 argumentos (argc == 1): tenta executar o arquivo de demonstração padrão
 *   "examples/exemplo_definicao.c3e" gerando "saida_cfg.txt", se presente.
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

    const char *arquivo_entrada = NULL;
    const char *arquivo_saida = NULL;
    const char *entrada_padrao = "examples/exemplo_definicao.c3e";
    const char *saida_padrao = "saida_cfg.txt";

    /* Resolução flexível dos argumentos de entrada e saída */
    if (argc >= 3) {
        arquivo_entrada = argv[1];
        arquivo_saida = argv[2];
    } else if (argc == 2) {
        arquivo_entrada = argv[1];
        arquivo_saida = saida_padrao;
        printf("\n[INFO] Arquivo de saida nao especificado. Utilizando padrao: %s\n", arquivo_saida);
    } else {
        /* Sem argumentos: verifica disponibilidade do arquivo de exemplo padrão */
        FILE *teste = fopen(entrada_padrao, "r");
        if (teste) {
            fclose(teste);
            arquivo_entrada = entrada_padrao;
            arquivo_saida = saida_padrao;
            printf("\n[INFO] Nenhum argumento informado. Executando demonstracao padrao:\n");
            printf("       Entrada: %s\n", arquivo_entrada);
            printf("       Saida:   %s\n", arquivo_saida);
            imprimir_uso(argv[0]);
        } else {
            imprimir_uso(argv[0]);
            return 1;
        }
    }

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
