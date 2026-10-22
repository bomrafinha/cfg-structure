/**
 * @file lexer.h
 * @brief Módulo do analisador léxico para Código de Três Endereços (C3E).
 *
 * Fornece a máquina de estados léxica para varredura de sequências de caracteres,
 * categorização de tokens, identificação de palavras-chave ("if", "goto", "else"),
 * operadores relacionais e aritméticos, constantes inteiras e delimitadores.
 */

#ifndef LEXER_H
#define LEXER_H

#include "common.h"

/**
 * @defgroup Tokens Códigos numéricos que identificam cada classe de token
 * @{
 */
#define TK_FIM_ARQUIVO       0   /**< Indicador de fim de entrada (EOF). */
#define TK_ID                1   /**< Identificador alfanumérico ou nome de variável. */
#define TK_CONST_INT         2   /**< Constante numérica inteira. */
#define TK_IF                3   /**< Palavra reservada de desvio condicional 'if'. */
#define TK_GOTO              4   /**< Palavra reservada de salto incondicional 'goto'. */
#define TK_ELSE              5   /**< Palavra reservada de ramo alternativo 'else'. */
#define TK_ATRIB             6   /**< Operador de atribuição '='. */
#define TK_ATRIB_PAS         7   /**< Operador de atribuição estilo Pascal ':='. */
#define TK_MAIS              8   /**< Operador de adição '+'. */
#define TK_MENOS             9   /**< Operador de subtração '-'. */
#define TK_MULT             10   /**< Operador de multiplicação '*'. */
#define TK_DIV              11   /**< Operador de divisão '/'. */
#define TK_MOD              12   /**< Operador de resto de divisão '%'. */
#define TK_MAIOR            13   /**< Operador relacional maior que '>'. */
#define TK_MENOR            14   /**< Operador relacional menor que '<'. */
#define TK_MAIOR_IGUAL      15   /**< Operador relacional maior ou igual '>='. */
#define TK_MENOR_IGUAL      16   /**< Operador relacional menor ou igual '<='. */
#define TK_IGUAL            17   /**< Operador de comparação de igualdade '=='. */
#define TK_DIFERENTE        18   /**< Operador de comparação de desigualdade '!=' ou '<>'. */
#define TK_DOIS_PONTOS      19   /**< Delimitador dois pontos ':'. */
#define TK_PV               20   /**< Delimitador ponto e vírgula ';'. */
#define TK_ABRE_PAR         21   /**< Delimitador abre parênteses '('. */
#define TK_FECHA_PAR        22   /**< Delimitador fecha parênteses ')'. */
#define TK_ABRE_COLCH       23   /**< Delimitador abre colchetes '['. */
#define TK_FECHA_COLCH      24   /**< Delimitador fecha colchetes ']'. */
#define TK_ROTULO_BB        25   /**< Rótulo específico delimitado por tags como '<bb N>' ou '<D.NNNN>'. */
#define TK_OUTRO            26   /**< Qualquer outro caractere avulso não mapeado explicitamente. */
/** @} */

/**
 * @brief Registro que descreve um token consumido pelo analisador léxico.
 */
typedef struct {
    int tipo;                    /**< Código numérico identificador do token (TK_*). */
    char lexema[MAX_NOME_ROTULO];/**< Conteúdo textual bruto correspondente ao token. */
    int linha;                   /**< Número da linha de origem onde o token foi identificado. */
    int coluna;                  /**< Posição da coluna de início do token. */
} Token;

/**
 * @brief Estado interno mantido durante a varredura léxica de um buffer de texto.
 */
typedef struct {
    const char *buffer;          /**< Ponteiro para a sequência contínua de caracteres em memória. */
    size_t tamanho;              /**< Quantidade total de caracteres presentes no buffer. */
    size_t pos;                  /**< Posição corrente do cursor de leitura no buffer. */
    int linha_atual;             /**< Contador de linha para relatórios de diagnóstico. */
    int col_atual;               /**< Contador de coluna para relatórios de diagnóstico. */
} LexerEstado;

/**
 * @brief Inicializa o estado do analisador léxico apontando para um buffer de entrada.
 * @param lex Ponteiro para a estrutura de estado do lexer a ser populada.
 * @param fonte Ponteiro para a cadeia de caracteres a ser varrida.
 */
void lexer_inicializa(LexerEstado *lex, const char *fonte);

/**
 * @brief Consome e retorna o próximo token léxico do fluxo de entrada.
 *
 * Ignora automaticamente espaços em branco, quebras de linha e comentários
 * de linha (//) ou de bloco (dupla barra / asterisco).
 *
 * @param lex Ponteiro para o estado atual do analisador léxico.
 * @return Token estruturado contendo o tipo, lexema e posição.
 */
Token lexer_proximo_token(LexerEstado *lex);

/**
 * @brief Retorna uma representação legível em string constante para um tipo numérico de token.
 * @param tipo_token Código numérico correspondente (ex: TK_IF, TK_ID).
 * @return String literal contendo o nome descritivo do token.
 */
const char *lexer_nome_token(int tipo_token);

#endif /* LEXER_H */
