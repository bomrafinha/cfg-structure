#ifndef LEXER_H
#define LEXER_H

#include "common.h"

/* Tokens de Código de Três Endereços (C3E) */
#define TK_FIM_ARQUIVO       0
#define TK_ID                1
#define TK_CONST_INT         2
#define TK_IF                3
#define TK_GOTO              4
#define TK_ELSE              5
#define TK_ATRIB             6   /* = */
#define TK_ATRIB_PAS         7   /* := */
#define TK_MAIS              8   /* + */
#define TK_MENOS             9   /* - */
#define TK_MULT             10   /* * */
#define TK_DIV              11   /* / */
#define TK_MOD              12   /* % */
#define TK_MAIOR            13   /* > */
#define TK_MENOR            14   /* < */
#define TK_MAIOR_IGUAL      15   /* >= */
#define TK_MENOR_IGUAL      16   /* <= */
#define TK_IGUAL            17   /* == */
#define TK_DIFERENTE        18   /* != ou <> */
#define TK_DOIS_PONTOS      19   /* : */
#define TK_PV               20   /* ; */
#define TK_ABRE_PAR         21   /* ( */
#define TK_FECHA_PAR        22   /* ) */
#define TK_ABRE_COLCH       23   /* [ */
#define TK_FECHA_COLCH      24   /* ] */
#define TK_ROTULO_BB        25   /* ex: <bb 2> */
#define TK_OUTRO            26

typedef struct {
    int tipo;
    char lexema[MAX_NOME_ROTULO];
    int linha;
    int coluna;
} Token;

typedef struct {
    const char *buffer;
    size_t tamanho;
    size_t pos;
    int linha_atual;
    int col_atual;
} LexerEstado;

void lexer_inicializa(LexerEstado *lex, const char *fonte);
Token lexer_proximo_token(LexerEstado *lex);
const char *lexer_nome_token(int tipo_token);

#endif /* LEXER_H */
