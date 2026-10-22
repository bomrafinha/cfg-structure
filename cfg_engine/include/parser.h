/**
 * @file parser.h
 * @brief Módulo do analisador sintático para Código de Três Endereços (C3E).
 *
 * Responsável pela ingestão do arquivo de texto, normalização de linhas,
 * desacoplamento de rótulos isolados e classificação de comandos em
 * categorias funcionais (saltos condicionais, saltos incondicionais,
 * atribuições de 1 ou 2 operandos).
 */

#ifndef PARSER_H
#define PARSER_H

#include "common.h"

/**
 * @brief Lê um arquivo-fonte em C3E, processa cada linha e popula o vetor linear de instruções do grafo.
 *
 * Realiza as seguintes tarefas fundamentais:
 * - Abertura segura do arquivo e validação de existência;
 * - Limpeza de quebras de linha Unix/Windows (LF/CRLF);
 * - Eliminação de comentários de código (estilo C++ // ou C tradicional);
 * - Descarte de prefixos de numeração de linha (ex: "1. ", "22. ");
 * - Associação de rótulos que aparecem sozinhos em sua linha ao comando imediatamente subsequente;
 * - Alocação dinâmica expansível com realocação geométrica do vetor de instruções.
 *
 * @param caminho_arquivo Caminho do arquivo de entrada contendo o código intermediário.
 * @param cfg Ponteiro para a estrutura GrafoCFG onde as instruções serão armazenadas.
 * @return true se o arquivo foi carregado e analisado com sucesso, false em caso de falha de I/O ou memória.
 */
bool parser_carrega_arquivo(const char *caminho_arquivo, GrafoCFG *cfg);

/**
 * @brief Efetua a análise léxica e sintática de uma linha para classificar o tipo de comando C3E.
 *
 * Extrai, quando aplicável, o rótulo de destino do salto principal e o rótulo
 * do ramo alternativo (no caso de estruturas if-else).
 *
 * @param linha Linha de texto canônica contendo a instrução.
 * @param rotulo_saida Buffer de saída para o rótulo associado à linha (pode ser NULL se não requerido).
 * @param alvo1_saida Buffer de saída para o rótulo do salto principal (ex: destino de goto ou then).
 * @param alvo2_saida Buffer de saída para o rótulo do salto secundário (ex: destino do else).
 * @return TipoInstrucao Categoria sintática detectada para a instrução.
 */
TipoInstrucao parser_identifica_tipo_linha(const char *linha, char *rotulo_saida, char *alvo1_saida, char *alvo2_saida);

#endif /* PARSER_H */
