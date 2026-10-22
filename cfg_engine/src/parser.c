#include "parser.h"
#include "lexer.h"

/* Remove comentários de final de linha (dupla barra ou barra-asterisco) */
static void remove_comentarios(char *linha) {
    char *c = strstr(linha, "//");
    if (c) *c = '\0';
    c = strstr(linha, "/*");
    if (c) *c = '\0';
}

/* Remove numeração de linha do tipo "1. " ou "22. " caso exista */
static void remove_prefixo_numeracao(char *linha) {
    trim_whitespace(linha);
    char *p = linha;
    while (isdigit((unsigned char)*p)) p++;
    if (*p == '.' && isspace((unsigned char)*(p + 1))) {
        p += 2;
        while (isspace((unsigned char)*p)) p++;
        memmove(linha, p, strlen(p) + 1);
    }
}

/* Identifica se o início da linha é um rótulo (ex: "LB01:", "<bb 2>:", "22:") */
static bool extrai_rotulo_inicio(char *linha, char *rotulo_saida, size_t rot_sz, char *resto_linha, size_t resto_sz) {
    rotulo_saida[0] = '\0';
    resto_linha[0] = '\0';

    trim_whitespace(linha);
    if (strlen(linha) == 0) return false;

    /* Formato <bb N>: ou <D.XXXX>: */
    if (linha[0] == '<') {
        char *fecha = strchr(linha, '>');
        if (fecha) {
            char *dois_pontos = strchr(fecha, ':');
            if (dois_pontos) {
                size_t len_rot = (size_t)(dois_pontos - linha + 1);
                if (len_rot >= rot_sz) len_rot = rot_sz - 1;
                strncpy(rotulo_saida, linha, len_rot);
                rotulo_saida[len_rot] = '\0';

                const char *resto = dois_pontos + 1;
                while (isspace((unsigned char)*resto)) resto++;
                strncpy(resto_linha, resto, resto_sz - 1);
                resto_linha[resto_sz - 1] = '\0';
                return true;
            }
        }
    }

    /* Formato ID: ou NUMERO: */
    char *dois_pontos = strchr(linha, ':');
    if (dois_pontos && *(dois_pontos + 1) != '=') {
        /* Verificar se antes de ':' é um identificador ou número sem espaços */
        bool valido = true;
        for (char *p = linha; p < dois_pontos; p++) {
            if (isspace((unsigned char)*p)) {
                valido = false;
                break;
            }
        }
        if (valido && dois_pontos > linha) {
            size_t len_rot = (size_t)(dois_pontos - linha + 1);
            if (len_rot >= rot_sz) len_rot = rot_sz - 1;
            strncpy(rotulo_saida, linha, len_rot);
            rotulo_saida[len_rot] = '\0';

            const char *resto = dois_pontos + 1;
            while (isspace((unsigned char)*resto)) resto++;
            strncpy(resto_linha, resto, resto_sz - 1);
            resto_linha[resto_sz - 1] = '\0';
            return true;
        }
    }

    return false;
}

TipoInstrucao parser_identifica_tipo_linha(const char *linha, char *rotulo_saida, char *alvo1_saida, char *alvo2_saida) {
    (void)rotulo_saida;
    if (alvo1_saida) alvo1_saida[0] = '\0';
    if (alvo2_saida) alvo2_saida[0] = '\0';

    char copia[MAX_TEXTO_INSTR];
    strncpy(copia, linha, sizeof(copia) - 1);
    copia[sizeof(copia) - 1] = '\0';
    trim_whitespace(copia);

    LexerEstado lex;
    lexer_inicializa(&lex, copia);

    Token tok = lexer_proximo_token(&lex);

    /* Desvio condicional: if ... goto ALVO [else goto ALVO2] */
    if (tok.tipo == TK_IF) {
        char alvo1[MAX_NOME_ROTULO] = "";
        char alvo2[MAX_NOME_ROTULO] = "";

        while (tok.tipo != TK_FIM_ARQUIVO) {
            if (tok.tipo == TK_GOTO) {
                Token t_dest = lexer_proximo_token(&lex);
                if (t_dest.tipo != TK_FIM_ARQUIVO) {
                    normaliza_nome_rotulo(t_dest.lexema, alvo1, sizeof(alvo1));
                }
            } else if (tok.tipo == TK_ELSE) {
                Token t_goto = lexer_proximo_token(&lex);
                if (t_goto.tipo == TK_GOTO) {
                    Token t_dest2 = lexer_proximo_token(&lex);
                    if (t_dest2.tipo != TK_FIM_ARQUIVO) {
                        normaliza_nome_rotulo(t_dest2.lexema, alvo2, sizeof(alvo2));
                    }
                }
            }
            tok = lexer_proximo_token(&lex);
        }

        if (alvo1_saida) strncpy(alvo1_saida, alvo1, MAX_NOME_ROTULO - 1);
        if (strlen(alvo2) > 0) {
            if (alvo2_saida) strncpy(alvo2_saida, alvo2, MAX_NOME_ROTULO - 1);
            return INSTR_IF_GOTO_ELSE;
        }
        return INSTR_IF_GOTO;
    }

    /* Desvio incondicional: goto ALVO */
    if (tok.tipo == TK_GOTO) {
        Token t_dest = lexer_proximo_token(&lex);
        if (t_dest.tipo != TK_FIM_ARQUIVO && alvo1_saida) {
            normaliza_nome_rotulo(t_dest.lexema, alvo1_saida, MAX_NOME_ROTULO);
        }
        return INSTR_GOTO;
    }

    /* Atribuição */
    bool achou_atrib = false;
    int operadores_binarios = 0;

    while (tok.tipo != TK_FIM_ARQUIVO) {
        if (tok.tipo == TK_ATRIB || tok.tipo == TK_ATRIB_PAS) {
            achou_atrib = true;
        } else if (achou_atrib) {
            if (tok.tipo == TK_MAIS || tok.tipo == TK_MENOS || tok.tipo == TK_MULT ||
                tok.tipo == TK_DIV || tok.tipo == TK_MOD) {
                operadores_binarios++;
            }
        }
        tok = lexer_proximo_token(&lex);
    }

    if (achou_atrib) {
        if (operadores_binarios >= 1) {
            return INSTR_ASSIGN_2;
        }
        return INSTR_ASSIGN_1;
    }

    return INSTR_OTHER;
}

bool parser_carrega_arquivo(const char *caminho_arquivo, GrafoCFG *cfg) {
    FILE *f = fopen(caminho_arquivo, "r");
    if (!f) {
        fprintf(stderr, "Erro: Nao foi possivel abrir o arquivo '%s'\n", caminho_arquivo);
        return false;
    }

    cfg->total_instrucoes = 0;
    cfg->capacidade_instrucoes = 32;
    cfg->instrucoes = (InstrucaoC3E *)malloc(cfg->capacidade_instrucoes * sizeof(InstrucaoC3E));
    if (!cfg->instrucoes) {
        fclose(f);
        return false;
    }

    char linha[MAX_LINHA];
    char rotulo_pendente[MAX_NOME_ROTULO] = "";

    while (fgets(linha, sizeof(linha), f)) {
        remove_comentarios(linha);
        remove_prefixo_numeracao(linha);
        trim_whitespace(linha);

        if (strlen(linha) == 0) continue;

        char rotulo_extraido[MAX_NOME_ROTULO] = "";
        char resto_instrucao[MAX_TEXTO_INSTR] = "";

        if (extrai_rotulo_inicio(linha, rotulo_extraido, sizeof(rotulo_extraido), resto_instrucao, sizeof(resto_instrucao))) {
            char rot_norm[MAX_NOME_ROTULO];
            normaliza_nome_rotulo(rotulo_extraido, rot_norm, sizeof(rot_norm));

            if (strlen(resto_instrucao) == 0) {
                /* Rótulo isolado na linha: guardar para o próximo comando */
                strncpy(rotulo_pendente, rot_norm, sizeof(rotulo_pendente) - 1);
                continue;
            } else {
                /* Rótulo e comando na mesma linha */
                strncpy(rotulo_pendente, rot_norm, sizeof(rotulo_pendente) - 1);
                strncpy(linha, resto_instrucao, sizeof(linha) - 1);
                linha[sizeof(linha) - 1] = '\0';
                trim_whitespace(linha);
            }
        }

        /* Se sobrou comando a ser processado */
        if (strlen(linha) == 0) continue;

        /* Realocar vetor de instruções se necessário */
        if (cfg->total_instrucoes >= cfg->capacidade_instrucoes) {
            cfg->capacidade_instrucoes *= 2;
            InstrucaoC3E *novo = (InstrucaoC3E *)realloc(cfg->instrucoes, cfg->capacidade_instrucoes * sizeof(InstrucaoC3E));
            if (!novo) {
                fclose(f);
                return false;
            }
            cfg->instrucoes = novo;
        }

        InstrucaoC3E *instr = &cfg->instrucoes[cfg->total_instrucoes];
        memset(instr, 0, sizeof(InstrucaoC3E));

        instr->indice = cfg->total_instrucoes;
        strncpy(instr->texto, linha, sizeof(instr->texto) - 1);

        if (strlen(rotulo_pendente) > 0) {
            strncpy(instr->rotulo_proprio, rotulo_pendente, sizeof(instr->rotulo_proprio) - 1);
            rotulo_pendente[0] = '\0';
        }

        instr->tipo = parser_identifica_tipo_linha(linha, NULL, instr->alvo_salto1, instr->alvo_salto2);
        instr->eh_lider = false;

        cfg->total_instrucoes++;
    }

    fclose(f);
    return true;
}
