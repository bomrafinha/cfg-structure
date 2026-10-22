#include "lexer.h"

void trim_whitespace(char *str) {
    if (!str) return;
    char *p = str;
    while (isspace((unsigned char)*p)) p++;
    if (p != str) {
        memmove(str, p, strlen(p) + 1);
    }
    size_t len = strlen(str);
    while (len > 0 && isspace((unsigned char)str[len - 1])) {
        str[--len] = '\0';
    }
}

void normaliza_nome_rotulo(const char *orig, char *dest, size_t dest_sz) {
    if (!orig || !dest || dest_sz == 0) return;
    dest[0] = '\0';

    size_t d = 0;
    for (size_t i = 0; orig[i] != '\0' && d + 1 < dest_sz; i++) {
        char c = orig[i];
        if (c == '<' || c == '>' || c == ':' || c == ';') continue;
        if (isspace((unsigned char)c)) continue;
        dest[d++] = c;
    }
    dest[d] = '\0';
}

void lexer_inicializa(LexerEstado *lex, const char *fonte) {
    lex->buffer = fonte;
    lex->tamanho = fonte ? strlen(fonte) : 0;
    lex->pos = 0;
    lex->linha_atual = 1;
    lex->col_atual = 1;
}

static char lexer_peek(LexerEstado *lex) {
    if (lex->pos >= lex->tamanho) return '\0';
    return lex->buffer[lex->pos];
}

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

Token lexer_proximo_token(LexerEstado *lex) {
    Token tok;
    memset(&tok, 0, sizeof(Token));

    /* Pular espaços em branco e comentários */
    while (lex->pos < lex->tamanho) {
        char c = lexer_peek(lex);
        if (isspace((unsigned char)c)) {
            lexer_avança(lex);
            continue;
        }
        /* Comentário de linha // */
        if (c == '/' && lex->pos + 1 < lex->tamanho && lex->buffer[lex->pos + 1] == '/') {
            while (lex->pos < lex->tamanho && lexer_peek(lex) != '\n') {
                lexer_avança(lex);
            }
            continue;
        }
        /* Comentário de bloco (slash-star ... star-slash) */
        if (c == '/' && lex->pos + 1 < lex->tamanho && lex->buffer[lex->pos + 1] == '*') {
            lexer_avança(lex);
            lexer_avança(lex);
            while (lex->pos < lex->tamanho) {
                if (lexer_peek(lex) == '*' && lex->pos + 1 < lex->tamanho && lex->buffer[lex->pos + 1] == '/') {
                    lexer_avança(lex);
                    lexer_avança(lex);
                    break;
                }
                lexer_avança(lex);
            }
            continue;
        }
        break;
    }

    if (lex->pos >= lex->tamanho) {
        tok.tipo = TK_FIM_ARQUIVO;
        strcpy(tok.lexema, "EOF");
        return tok;
    }

    tok.linha = lex->linha_atual;
    tok.coluna = lex->col_atual;

    char c = lexer_peek(lex);

    /* Formato especial de rótulo entre colchetes/chaves pontiagudas: <bb 2> ou <D.1397> */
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

    /* Identificadores ou palavras-chave */
    if (isalpha((unsigned char)c) || c == '_' || c == '$') {
        int i = 0;
        while ((isalnum((unsigned char)lexer_peek(lex)) || lexer_peek(lex) == '_' || lexer_peek(lex) == '.') && i < MAX_NOME_ROTULO - 1) {
            tok.lexema[i++] = lexer_avança(lex);
        }
        tok.lexema[i] = '\0';

        if (strcmp(tok.lexema, "if") == 0) tok.tipo = TK_IF;
        else if (strcmp(tok.lexema, "goto") == 0) tok.tipo = TK_GOTO;
        else if (strcmp(tok.lexema, "else") == 0) tok.tipo = TK_ELSE;
        else tok.tipo = TK_ID;
        return tok;
    }

    /* Constante inteira */
    if (isdigit((unsigned char)c)) {
        int i = 0;
        while (isdigit((unsigned char)lexer_peek(lex)) && i < MAX_NOME_ROTULO - 1) {
            tok.lexema[i++] = lexer_avança(lex);
        }
        tok.lexema[i] = '\0';
        tok.tipo = TK_CONST_INT;
        return tok;
    }

    /* Operadores e pontuação */
    char c1 = lexer_avança(lex);
    tok.lexema[0] = c1;
    tok.lexema[1] = '\0';

    if (c1 == ':') {
        if (lexer_peek(lex) == '=') {
            tok.lexema[1] = lexer_avança(lex);
            tok.lexema[2] = '\0';
            tok.tipo = TK_ATRIB_PAS;
        } else {
            tok.tipo = TK_DOIS_PONTOS;
        }
    } else if (c1 == '=') {
        if (lexer_peek(lex) == '=') {
            tok.lexema[1] = lexer_avança(lex);
            tok.lexema[2] = '\0';
            tok.tipo = TK_IGUAL;
        } else {
            tok.tipo = TK_ATRIB;
        }
    } else if (c1 == '!') {
        if (lexer_peek(lex) == '=') {
            tok.lexema[1] = lexer_avança(lex);
            tok.lexema[2] = '\0';
            tok.tipo = TK_DIFERENTE;
        } else {
            tok.tipo = TK_OUTRO;
        }
    } else if (c1 == '<') {
        if (lexer_peek(lex) == '=') {
            tok.lexema[1] = lexer_avança(lex);
            tok.lexema[2] = '\0';
            tok.tipo = TK_MENOR_IGUAL;
        } else if (lexer_peek(lex) == '>') {
            tok.lexema[1] = lexer_avança(lex);
            tok.lexema[2] = '\0';
            tok.tipo = TK_DIFERENTE;
        } else {
            tok.tipo = TK_MENOR;
        }
    } else if (c1 == '>') {
        if (lexer_peek(lex) == '=') {
            tok.lexema[1] = lexer_avança(lex);
            tok.lexema[2] = '\0';
            tok.tipo = TK_MAIOR_IGUAL;
        } else {
            tok.tipo = TK_MAIOR;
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
