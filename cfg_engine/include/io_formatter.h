#ifndef IO_FORMATTER_H
#define IO_FORMATTER_H

#include "common.h"

/* Grava a estrutura do CFG em arquivo no formato especificado pelo trabalho */
bool io_grava_saida_cfg(const char *caminho_arquivo, const GrafoCFG *cfg);

/* Exibe a estrutura do CFG no terminal para depuração e inspeção rápida */
void io_imprime_cfg_console(const GrafoCFG *cfg);

#endif /* IO_FORMATTER_H */
