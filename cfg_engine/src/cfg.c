#include "cfg.h"

int cfg_busca_instrucao_por_rotulo(const GrafoCFG *cfg, const char *rotulo) {
    if (!cfg || !rotulo || strlen(rotulo) == 0) return -1;

    char rot_norm[MAX_NOME_ROTULO];
    normaliza_nome_rotulo(rotulo, rot_norm, sizeof(rot_norm));

    /* 1. Busca por rótulo textual exato normalizado */
    for (int i = 0; i < cfg->total_instrucoes; i++) {
        if (strlen(cfg->instrucoes[i].rotulo_proprio) > 0) {
            char inst_rot_norm[MAX_NOME_ROTULO];
            normaliza_nome_rotulo(cfg->instrucoes[i].rotulo_proprio, inst_rot_norm, sizeof(inst_rot_norm));
            if (strcmp(inst_rot_norm, rot_norm) == 0) {
                return i;
            }
        }
    }

    /* 2. Tratamento para casos onde o alvo é numérico (ex: "goto 6", "goto 27")
          representando número de linha/instrução (1-based ou 0-based) */
    bool apenas_digitos = true;
    for (size_t k = 0; k < strlen(rot_norm); k++) {
        if (!isdigit((unsigned char)rot_norm[k])) {
            apenas_digitos = false;
            break;
        }
    }

    if (apenas_digitos) {
        int num = atoi(rot_norm);
        /* Se corresponder a índice 1-based */
        if (num >= 1 && num <= cfg->total_instrucoes) {
            return num - 1;
        }
        /* Se corresponder a índice 0-based */
        if (num >= 0 && num < cfg->total_instrucoes) {
            return num;
        }
    }

    /* 3. Tratamento para rótulo formato bbN (ex: "bb4" -> busca rótulo "4" ou "<bb 4>") */
    if (strncmp(rot_norm, "bb", 2) == 0 && isdigit((unsigned char)rot_norm[2])) {
        const char *num_part = rot_norm + 2;
        for (int i = 0; i < cfg->total_instrucoes; i++) {
            if (strcmp(cfg->instrucoes[i].rotulo_proprio, num_part) == 0) {
                return i;
            }
        }
    }

    return -1;
}

int cfg_busca_bloco_por_instrucao(const GrafoCFG *cfg, int indice_instr) {
    if (!cfg || indice_instr < 0 || indice_instr >= cfg->total_instrucoes) return -1;

    for (int b = 0; b < cfg->total_blocos; b++) {
        BlocoBasico *bloco = &cfg->blocos[b];
        for (int i = 0; i < bloco->total_instrucoes; i++) {
            if (bloco->indices_instrucoes[i] == indice_instr) {
                return bloco->id;
            }
        }
    }
    return -1;
}

static void adiciona_sucessor(BlocoBasico *bloco, int id_sucessor) {
    if (id_sucessor <= 0) return;

    /* Verificar se já existe para evitar duplicatas */
    for (int i = 0; i < bloco->total_sucessores; i++) {
        if (bloco->sucessores[i] == id_sucessor) return;
    }

    if (bloco->total_sucessores >= bloco->capacidade_sucessores) {
        bloco->capacidade_sucessores = (bloco->capacidade_sucessores == 0) ? 4 : bloco->capacidade_sucessores * 2;
        bloco->sucessores = (int *)realloc(bloco->sucessores, bloco->capacidade_sucessores * sizeof(int));
    }
    bloco->sucessores[bloco->total_sucessores++] = id_sucessor;
}

void cfg_construir(GrafoCFG *cfg) {
    if (!cfg || cfg->total_instrucoes == 0) return;

    /* ETAPA 1: Identificação dos Líderes (Algoritmo do Livro do Dragão) */
    /* Regra 1: O primeiro comando é um líder */
    cfg->instrucoes[0].eh_lider = true;

    /* Regras 2 e 3: Alvos de desvio e comandos seguintes a desvios */
    for (int i = 0; i < cfg->total_instrucoes; i++) {
        InstrucaoC3E *instr = &cfg->instrucoes[i];

        if (instr->tipo == INSTR_GOTO || instr->tipo == INSTR_IF_GOTO || instr->tipo == INSTR_IF_GOTO_ELSE) {
            /* Regra 2: Alvo de desvio é líder */
            int alvo1 = cfg_busca_instrucao_por_rotulo(cfg, instr->alvo_salto1);
            if (alvo1 >= 0 && alvo1 < cfg->total_instrucoes) {
                cfg->instrucoes[alvo1].eh_lider = true;
            }

            if (instr->tipo == INSTR_IF_GOTO_ELSE) {
                int alvo2 = cfg_busca_instrucao_por_rotulo(cfg, instr->alvo_salto2);
                if (alvo2 >= 0 && alvo2 < cfg->total_instrucoes) {
                    cfg->instrucoes[alvo2].eh_lider = true;
                }
            }

            /* Regra 3: Comando imediatamente após desvio é líder */
            if (i + 1 < cfg->total_instrucoes) {
                cfg->instrucoes[i + 1].eh_lider = true;
            }
        }
    }

    /* ETAPA 2: Construção dos Blocos Básicos */
    cfg->total_blocos = 0;
    cfg->capacidade_blocos = 16;
    cfg->blocos = (BlocoBasico *)malloc(cfg->capacidade_blocos * sizeof(BlocoBasico));

    BlocoBasico *bloco_atual = NULL;
    int contador_id_bloco = 1;

    for (int i = 0; i < cfg->total_instrucoes; i++) {
        if (cfg->instrucoes[i].eh_lider) {
            /* Se já havia um bloco sendo construído, ele fecha aqui */
            if (cfg->total_blocos >= cfg->capacidade_blocos) {
                cfg->capacidade_blocos *= 2;
                cfg->blocos = (BlocoBasico *)realloc(cfg->blocos, cfg->capacidade_blocos * sizeof(BlocoBasico));
            }

            bloco_atual = &cfg->blocos[cfg->total_blocos++];
            memset(bloco_atual, 0, sizeof(BlocoBasico));

            /* Se a instrução líder tiver um rótulo numérico ou tipo bb N, adota como ID */
            int id_personalizado = contador_id_bloco;
            if (strlen(cfg->instrucoes[i].rotulo_proprio) > 0) {
                char rot_norm[MAX_NOME_ROTULO];
                normaliza_nome_rotulo(cfg->instrucoes[i].rotulo_proprio, rot_norm, sizeof(rot_norm));

                if (strncmp(rot_norm, "bb", 2) == 0 && isdigit((unsigned char)rot_norm[2])) {
                    id_personalizado = atoi(rot_norm + 2);
                } else if (isdigit((unsigned char)rot_norm[0])) {
                    id_personalizado = atoi(rot_norm);
                }
            }

            bloco_atual->id = id_personalizado;
            snprintf(bloco_atual->rotulo_bb, sizeof(bloco_atual->rotulo_bb), "<bb %d>", bloco_atual->id);

            bloco_atual->capacidade_instrucoes = 8;
            bloco_atual->indices_instrucoes = (int *)malloc(bloco_atual->capacidade_instrucoes * sizeof(int));
            bloco_atual->total_instrucoes = 0;

            contador_id_bloco = id_personalizado + 1;
        }

        if (bloco_atual) {
            if (bloco_atual->total_instrucoes >= bloco_atual->capacidade_instrucoes) {
                bloco_atual->capacidade_instrucoes *= 2;
                bloco_atual->indices_instrucoes = (int *)realloc(bloco_atual->indices_instrucoes,
                                                                  bloco_atual->capacidade_instrucoes * sizeof(int));
            }
            bloco_atual->indices_instrucoes[bloco_atual->total_instrucoes++] = i;
        }
    }

    /* ETAPA 3: Determinação das Arestas e Sucessores (succs) */
    for (int b = 0; b < cfg->total_blocos; b++) {
        BlocoBasico *bloco = &cfg->blocos[b];
        if (bloco->total_instrucoes == 0) continue;

        int idx_ultima_instr = bloco->indices_instrucoes[bloco->total_instrucoes - 1];
        InstrucaoC3E *ultima = &cfg->instrucoes[idx_ultima_instr];

        int id_proximo_bloco = (b + 1 < cfg->total_blocos) ? cfg->blocos[b + 1].id : -1;

        if (ultima->tipo == INSTR_GOTO) {
            int idx_alvo = cfg_busca_instrucao_por_rotulo(cfg, ultima->alvo_salto1);
            int id_alvo = cfg_busca_bloco_por_instrucao(cfg, idx_alvo);
            if (id_alvo > 0) {
                adiciona_sucessor(bloco, id_alvo);
            }
        } else if (ultima->tipo == INSTR_IF_GOTO) {
            int idx_alvo = cfg_busca_instrucao_por_rotulo(cfg, ultima->alvo_salto1);
            int id_alvo = cfg_busca_bloco_por_instrucao(cfg, idx_alvo);
            if (id_alvo > 0) {
                adiciona_sucessor(bloco, id_alvo);
            }
            /* Fallthrough quando a condição é falsa */
            if (id_proximo_bloco > 0) {
                adiciona_sucessor(bloco, id_proximo_bloco);
            }
        } else if (ultima->tipo == INSTR_IF_GOTO_ELSE) {
            int idx_alvo1 = cfg_busca_instrucao_por_rotulo(cfg, ultima->alvo_salto1);
            int id_alvo1 = cfg_busca_bloco_por_instrucao(cfg, idx_alvo1);
            int idx_alvo2 = cfg_busca_instrucao_por_rotulo(cfg, ultima->alvo_salto2);
            int id_alvo2 = cfg_busca_bloco_por_instrucao(cfg, idx_alvo2);

            if (id_alvo1 > 0) adiciona_sucessor(bloco, id_alvo1);
            if (id_alvo2 > 0) adiciona_sucessor(bloco, id_alvo2);
        } else {
            /* Comando sequencial normal (atribuição, etc.) */
            if (id_proximo_bloco > 0) {
                adiciona_sucessor(bloco, id_proximo_bloco);
            }
        }
    }
}

void cfg_liberar(GrafoCFG *cfg) {
    if (!cfg) return;

    if (cfg->instrucoes) {
        free(cfg->instrucoes);
        cfg->instrucoes = NULL;
    }
    cfg->total_instrucoes = 0;

    if (cfg->blocos) {
        for (int i = 0; i < cfg->total_blocos; i++) {
            if (cfg->blocos[i].indices_instrucoes) {
                free(cfg->blocos[i].indices_instrucoes);
            }
            if (cfg->blocos[i].sucessores) {
                free(cfg->blocos[i].sucessores);
            }
        }
        free(cfg->blocos);
        cfg->blocos = NULL;
    }
    cfg->total_blocos = 0;
}
