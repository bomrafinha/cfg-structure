/**
 * @file io_formatter.h
 * @brief Módulo de saída e formatação textual do Grafo de Fluxo de Controle (CFG).
 *
 * Responsável por serializar a estrutura de blocos e suas conexões de fluxo
 * em arquivos de texto no formato canônico da ferramenta e disponibilizar
 * visualização estruturada no terminal para diagnóstico.
 */

#ifndef IO_FORMATTER_H
#define IO_FORMATTER_H

#include "common.h"

/**
 * @brief Grava a estrutura particionada do CFG e sua tabela de sucessores em um arquivo de texto.
 *
 * O arquivo gerado segue a formatação padrão da infraestrutura de otimização:
 * 1. Cabeçalho com o mapeamento de arestas de cada bloco: "Bloco X: succs { A B ... }";
 * 2. Linha em branco separadora;
 * 3. Seções individuais por bloco básico: "<bb X>:" seguidas das instruções pertencentes ao bloco.
 *
 * @param caminho_arquivo Caminho do arquivo de saída a ser criado ou sobrescrito.
 * @param cfg Ponteiro constante para a estrutura GrafoCFG construída.
 * @return true se o arquivo foi gerado com sucesso, false em caso de falha de I/O.
 */
bool io_grava_saida_cfg(const char *caminho_arquivo, const GrafoCFG *cfg);

/**
 * @brief Imprime no console (stdout) o relatório visual da estrutura do grafo.
 *
 * Útil para inspeção imediata e depuração rápida durante execuções interativas.
 *
 * @param cfg Ponteiro constante para a estrutura GrafoCFG construída.
 */
void io_imprime_cfg_console(const GrafoCFG *cfg);

#endif /* IO_FORMATTER_H */
