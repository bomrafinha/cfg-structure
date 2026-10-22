/**
 * @file lexer.c
 * @brief Implementação do analisador léxico para instruções em Código de Três Endereços (C3E).
 *
 * Implementa rotinas de normalização de strings, varredura caractere a caractere,
 * filtragem de comentários e identificação determinística de tokens.
 */

#include "lexer.h"

/**
 * @brief Remove espaços em branco do início e final de uma cadeia (in-place).
 *
 * Desloca a memória usando memmove quando há espaços iniciais e trunca
 * a cadeia substituindo o primeiro espaço final por caractere nulo '\0'.
 *
 * @param str Cadeia a ser tratada.
 */
void trim_whitespace(char *str) {
    if (!str) return;

    /* Avançar ponteiro inicial sobre espaços */
    char *p = str;
    while (isspace((unsigned char)*p)) p++;

    /* Deslocar texto se houver espaços à esquerda */
    if (p != str) {
        memmove(str, p, strlen(p) + 1);
    }

    /* Truncar espaços remanescentes à direita */
    size_t len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[--len] = '\0';
    }
}

/**
 * @brief Normaliza um identificador de rótulo para unificação de formatos de comparação.
 *
 * Elimina caracteres estruturais como '<', '>', ':', ';' e espaços, permitindo
 * que representações equivalentes ("<bb 2>:", "bb 2", "bb2") sejam reconhecidas
 * de forma consistente nas tabelas de símbolos e nós do grafo.
 *
 * @param orig String de origem contendo o rótulo original.
 * @param dest Buffer de destino onde será gravado o identificador normalizado.
 * @param dest_sz Capacidade máxima do buffer de destino.
 */
void normaliza_nome_rotulo(const char *orig, char *dest, size_t dest_sz) {
    if (!orig || !dest || dest_sz == 0) return;
    dest[0] = '\0';

    size_t d = 0;
    for (size_t i = 0; orig[i] != '\0' && d + 1 < dest_sz; i++) {
        char c = orig[i];
        /* Filtrar caracteres de pontuação de rótulo */
        if (c == '<' || c == '>' || c == ':' || c == ';') continue;
        if (isspace((unsigned char)c)) continue;
        dest[d++] = c;
    }
    dest[d] = '\0';
}

/**
 * @brief Inicializa o estado de varredura léxica com um buffer de entrada.
 *
 * @param lex Ponteiro para o descritor de estado do lexer.
 * @param fonte Ponteiro para a sequência de caracteres na memória.
 */
void lexer_inicializa(LexerEstado *lex, const char *fonte) {
    lex->buffer = fonte;
    lex->tamanho = fonte ? strlen(fonte) : 0;
    lex->pos = 0;
    lex->linha_atual = 1;
    lex->col_atual = 1;
}

/**
 * @brief Consulta o caractere corrente sem avançar o cursor de leitura.
 *
 * @param lex Ponteiro para o descritor de estado do lexer.
 * @return Caractere atual ou '\0' se o cursor atingiu o final do buffer.
 */
static char lexer_peek(LexerEstado *lex) {
    if (lex->pos >= lex->tamanho) return '\0';
    return lex->buffer[lex->pos];
}

/**
 * @brief Consome e avança o cursor em um caractere, atualizando linha e coluna.
 *
 * @param lex Ponteiro para o descritor de estado do lexer.
 * @return Caractere consumido ou '\0' se o final do buffer for atingido.
 */
static char lexer_avança(LexerEstado *lex) {
    if (lex->pos >= lex->tamanho) return '\0';
    char c = lex->buffer[lex->pos++];
    if (c == '\n') {
        lex->linha_atual++;
        lex->col_atual = 1;
    } else {
        lex->col_atual++;
    }
    return c;
}

/**
 * @brief Analisador léxico principal: particiona o fluxo de entrada no próximo token.
 *
 * @param lex Ponteiro para o estado atual do analisador léxico.
 * @return Estrutura Token populada com tipo, lexema e posição.
 */
Token lexer_proximo_token(LexerEstado *lex) {
    Token tok;
    memset(&tok, 0, sizeof(Token));

    /* Laço de descarte de espaços em branco e comentários */
    while (lex->pos < lex->tamanho) {
        char c = lexer_peek(lex);

        /* 1. Descartar espaços e quebras de linha */
        if (isspace((unsigned char)c)) {
            lexer_avança(lex);
            continue;
        }

        /* 2. Descartar comentários de linha única: // */
        if (c == '/' && lex->pos + 1 < lex->tamanho && lex->buffer[lex->pos + 1] == '/') {
            while (lex->pos < lex->tamanho && lexer_peek(lex) != '\n') {
                lexer_avança(lex);
            }
            continue;
        }

        /* 3. Descartar comentários de bloco delimitados por barra-asterisco */
        if (c == '/' && lex->pos + 1 < lex->tamanho && lex->buffer[lex->pos + 1] == '*') {
            lexer_avança(lex); /* consome '/' */
            lexer_avança(lex); /* consome '*' */
            while (lex->pos < lex->tamanho) {
                if (lexer_peek(lex) == '*' && lex->pos + 1 < lex->tamanho && lex->buffer[lex->pos + 1] == '/') {
                    lexer_avança(lex); /* consome '*' */
                    lexer_avança(lex); /* consome '/' */
                    break;
                }
                lexer_avança(lex);
            }
            continue;
        }

        break;
    }

    /* Verificar se chegamos ao final da sequência */
    if (lex->pos >= lex->tamanho) {
        tok.tipo = TK_FIM_ARQUIVO;
        strcpy(tok.lexema, "EOF");
        return tok;
    }

    tok.linha = lex->linha_atual;
    tok.coluna = lex->col_atual;

    char c = lexer_peek(lex);

    /* Tratamento de rótulos com formato especial delimitados por colchetes pontiagudos: <bb N> ou <D.XXXX> */
    if (c == '<' && lex->pos + 1 < lex->tamanho && (isalpha((unsigned char)lex->buffer[lex->pos + 1]) || lex->buffer[lex->pos + 1] == 'D' || lex->buffer[lex->pos + 1] == 'b')) {
        int i = 0;
        while (lex->pos < lex->tamanho && i < MAX_NOME_ROTULO - 1) {
            char ch = lexer_avança(lex);
            tok.lexema[i++] = ch;
            if (ch == '>') break;
        }
        tok.lexema[i] = '\0';
        tok.tipo = TK_ROTULO_BB;
        return tok;
    }

    /* Identificadores alfanuméricos ou palavras reservadas */
    if (isalpha((unsigned char)c) || c == '_' || c == '$') {
        int i = 0;
        while ((isalnum((unsigned char)lexer_peek(lex)) || lexer_peek(lex) == '_' || lexer_peek(lex) == '.') && i < MAX_NOME_ROTULO - 1) {
            tok.lexema[i++] = lexer_avança(lex);
        }
        tok.lexema[i] = '\0';

        /* Mapeamento de palavras reservadas */
        if (strcmp(tok.lexema, "if") == 0) tok.tipo = TK_IF;
        else if (strcmp(tok.lexema, "goto") == 0) tok.tipo = TK_GOTO;
        else if (strcmp(tok.lexema, "else") == 0) tok.tipo = TK_ELSE;
        else tok.tipo = TK_ID;
        return tok;
    }

    /* Constantes numéricas inteiras */
    if (isdigit((unsigned char)c)) {
        int i = 0;
        while (isdigit((unsigned char)lexer_peek(lex)) && i < MAX_NOME_ROTULO - 1) {
            tok.lexema[i++] = lexer_avança(lex);
        }
        tok.lexema[i] = '\0';
        tok.tipo = TK_CONST_INT;
        return tok;
    }

    /* Operadores e delimitadores pontuais */
    char c1 = lexer_avança(lex);
    tok.lexema[0] = c1;
    tok.lexema[1] = '\0';

    if (c1 == ':') {
        if (lexer_peek(lex) == '=') {
            tok.lexema[1] = lexer_avança(lex);
            tok.lexema[2] = '\0';
            tok.tipo = TK_ATRIB_PAS; /* := */
        } else {
            tok.tipo = TK_DOIS_PONTOS; /* : */
        }
    } else if (c1 == '=') {
        if (lexer_peek(lex) == '=') {
            tok.lexema[1] = lexer_avança(lex);
            tok.lexema[2] = '\0';
            tok.tipo = TK_IGUAL; /* == */
        } else {
            tok.tipo = TK_ATRIB; /* = */
        }
    } else if (c1 == '!') {
        if (lexer_peek(lex) == '=') {
            tok.lexema[1] = lexer_avança(lex);
            tok.lexema[2] = '\0';
            tok.tipo = TK_DIFERENTE; /* != */
        } else {
            tok.tipo = TK_OUTRO;
        }
    } else if (c1 == '<') {
        if (lexer_peek(lex) == '=') {
            tok.lexema[1] = lexer_avança(lex);
            tok.lexema[2] = '\0';
            tok.tipo = TK_MENOR_IGUAL; /* <= */
        } else if (lexer_peek(lex) == '>') {
            tok.lexema[1] = lexer_avança(lex);
            tok.lexema[2] = '\0';
            tok.tipo = TK_DIFERENTE; /* <> */
        } else {
            tok.tipo = TK_MENOR; /* < */
        }
    } else if (c1 == '>') {
        if (lexer_peek(lex) == '=') {
            tok.lexema[1] = lexer_avança(lex);
            tok.lexema[2] = '\0';
            tok.tipo = TK_MAIOR_IGUAL; /* >= */
        } else {
            tok.tipo = TK_MAIOR; /* > */
        }
    } else if (c1 == '+') tok.tipo = TK_MAIS;
    else if (c1 == '-') tok.tipo = TK_MENOS;
    else if (c1 == '*') tok.tipo = TK_MULT;
    else if (c1 == '/') tok.tipo = TK_DIV;
    else if (c1 == '%') tok.tipo = TK_MOD;
    else if (c1 == ';') tok.tipo = TK_PV;
    else if (c1 == '(') tok.tipo = TK_ABRE_PAR;
    else if (c1 == ')') tok.tipo = TK_FECHA_PAR;
    else if (c1 == '[') tok.tipo = TK_ABRE_COLCH;
    else if (c1 == ']') tok.tipo = TK_FECHA_COLCH;
    else tok.tipo = TK_OUTRO;

    return tok;
}

/**
 * @brief Retorna uma string descritiva correspondente ao código numérico do token.
 *
 * @param tipo_token Código do token.
 * @return String constante legível.
 */
const char *lexer_nome_token(int tipo_token) {
    switch (tipo_token) {
        case TK_FIM_ARQUIVO: return "FIM_ARQUIVO";
        case TK_ID: return "ID";
        case TK_CONST_INT: return "CONST_INT";
        case TK_IF: return "IF";
        case TK_GOTO: return "GOTO";
        case TK_ELSE: return "ELSE";
        case TK_ATRIB: return "ATRIB";
        case TK_ATRIB_PAS: return "ATRIB_PAS";
        case TK_MAIS: return "MAIS";
        case TK_MENOS: return "MENOS";
        case TK_MULT: return "MULT";
        case TK_DIV: return "DIV";
        case TK_MOD: return "MOD";
        case TK_MAIOR: return "MAIOR";
        case TK_MENOR: return "MENOR";
        case TK_MAIOR_IGUAL: return "MAIOR_IGUAL";
        case TK_MENOR_IGUAL: return "MENOR_IGUAL";
        case TK_IGUAL: return "IGUAL";
        case TK_DIFERENTE: return "DIFERENTE";
        case TK_DOIS_PONTOS: return "DOIS_PONTOS";
        case TK_PV: return "PV";
        case TK_ABRE_PAR: return "ABRE_PAR";
        case TK_FECHA_PAR: return "FECHA_PAR";
        case TK_ABRE_COLCH: return "ABRE_COLCH";
        case TK_FECHA_COLCH: return "FECHA_COLCH";
        case TK_ROTULO_BB: return "ROTULO_BB";
        default: return "OUTRO";
    }
}
