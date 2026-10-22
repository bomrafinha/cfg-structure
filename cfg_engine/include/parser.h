#ifndef PARSER_H
#define PARSER_H

#include "common.h"

/* Carrega e efetua a análise sintática do arquivo C3E, populando as instruções */
bool parser_carrega_arquivo(const char *caminho_arquivo, GrafoCFG *cfg);

/* Classifica uma linha de instrução C3E */
TipoInstrucao parser_identifica_tipo_linha(const char *linha, char *rotulo_saida, char *alvo1_saida, char *alvo2_saida);

#endif /* PARSER_H */
