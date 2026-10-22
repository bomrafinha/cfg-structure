/**
 * @file cfg.c
 * @brief Implementação do construtor de Grafo de Fluxo de Controle (CFG) e particionador de blocos básicos.
 *
 * Aplica os algoritmos determinísticos de eleição de líderes, particionamento
 * de comandos em blocos básicos e resolução de arestas de sucessão (succs).
 */

#include "cfg.h"

/**
 * @brief Localiza uma instrução no vetor do programa pelo nome de seu rótulo.
 *
 * Estratégia de resolução em três níveis:
 * 1. Correspondência exata da string normalizada do rótulo;
 * 2. Correspondência numérica de índice/linha para instruções endereçadas por número (ex: "goto 6");
 * 3. Correspondência com identificadores de bloco tipo bbN (ex: "bb4" -> bloco ou rótulo "4").
 *
 * @param cfg Ponteiro constante para o grafo contendo as instruções.
 * @param rotulo Nome do rótulo procurado.
 * @return Índice no vetor de instruções (0..N-1), ou -1 se não for encontrado.
 */
int cfg_busca_instrucao_por_rotulo(const GrafoCFG *cfg, const char *rotulo) {
    if (!cfg || !rotulo || strlen(rotulo) == 0) return -1;

    char rot_norm[MAX_NOME_ROTULO];
    normaliza_nome_rotulo(rotulo, rot_norm, sizeof(rot_norm));

    /* Nível 1: Busca por rótulo textual exato previamente normalizado */
    for (int i = 0; i < cfg->total_instrucoes; i++) {
        if (strlen(cfg->instrucoes[i].rotulo_proprio) > 0) {
            char inst_rot_norm[MAX_NOME_ROTULO];
            normaliza_nome_rotulo(cfg->instrucoes[i].rotulo_proprio, inst_rot_norm, sizeof(inst_rot_norm));
            if (strcmp(inst_rot_norm, rot_norm) == 0) {
                return i;
            }
        }
    }

    /* Nível 2: Tratamento para referências puramente numéricas a linhas de código (ex: "goto 6", "goto 27") */
    bool apenas_digitos = true;
    for (size_t k = 0; k < strlen(rot_norm); k++) {
        if (!isdigit((unsigned char)rot_norm[k])) {
            apenas_digitos = false;
            break;
        }
    }

    if (apenas_digitos) {
        int num = atoi(rot_norm);
        /* Mapeamento para convenção indexada em 1 (1-based) */
        if (num >= 1 && num <= cfg->total_instrucoes) {
            return num - 1;
        }
        /* Mapeamento para convenção indexada em 0 (0-based) */
        if (num >= 0 && num < cfg->total_instrucoes) {
            return num;
        }
    }

    /* Nível 3: Tratamento para sintaxe 'bbN' (ex: "bb4" faz referência ao rótulo "4" ou "<bb 4>") */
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

/**
 * @brief Identifica o ID do bloco básico que contém uma determinada instrução.
 *
 * @param cfg Ponteiro para a estrutura do grafo.
 * @param indice_instr Índice da instrução a consultar.
 * @return ID do bloco básico associado, ou -1 caso não pertença a nenhum bloco.
 */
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

/**
 * @brief Adiciona uma aresta direcionada de saída (sucessor) a um bloco básico, evitando duplicatas.
 *
 * Realoca dinamicamente o vetor de sucessores do bloco caso a capacidade seja excedida.
 *
 * @param bloco Bloco básico de origem.
 * @param id_sucessor ID do bloco básico de destino da aresta.
 */
static void adiciona_sucessor(BlocoBasico *bloco, int id_sucessor) {
    if (id_sucessor <= 0) return;

    /* Verificar unicidade para não gerar arestas duplicadas no grafo */
    for (int i = 0; i < bloco->total_sucessores; i++) {
        if (bloco->sucessores[i] == id_sucessor) return;
    }

    /* Expansão geométrica do vetor de sucessores */
    if (bloco->total_sucessores >= bloco->capacidade_sucessores) {
        bloco->capacidade_sucessores = (bloco->capacidade_sucessores == 0) ? 4 : bloco->capacidade_sucessores * 2;
        bloco->sucessores = (int *)realloc(bloco->sucessores, bloco->capacidade_sucessores * sizeof(int));
    }
    bloco->sucessores[bloco->total_sucessores++] = id_sucessor;
}

/**
 * @brief Constrói o Grafo de Fluxo de Controle executando o pipeline em três etapas.
 *
 * Etapa 1: Eleição de Líderes
 * - A instrução de índice 0 é sempre líder;
 * - O destino de qualquer salto condicional ou incondicional é líder;
 * - A instrução imediatamente seguinte a qualquer salto é líder.
 *
 * Etapa 2: Agrupamento em Blocos Básicos
 * - Cada líder demarca o início de um bloco;
 * - As instruções subsequentes são adicionadas até alcançar o próximo líder.
 *
 * Etapa 3: Cálculo das Arestas de Sucessão
 * - Analisa a última instrução de cada bloco para inferir ramificações e fallthrough.
 *
 * @param cfg Ponteiro para a estrutura do GrafoCFG contendo as instruções.
 */
void cfg_construir(GrafoCFG *cfg) {
    if (!cfg || cfg->total_instrucoes == 0) return;

    /* =========================================================================
     * ETAPA 1: Identificação dos Líderes de Blocos Básicos
     * ========================================================================= */

    /* Regra 1: A primeira instrução do programa é sempre líder */
    cfg->instrucoes[0].eh_lider = true;

    /* Regras 2 e 3: Varredura de desvios para identificação de alvos e comandos seguintes */
    for (int i = 0; i < cfg->total_instrucoes; i++) {
        InstrucaoC3E *instr = &cfg->instrucoes[i];

        if (instr->tipo == INSTR_GOTO || instr->tipo == INSTR_IF_GOTO || instr->tipo == INSTR_IF_GOTO_ELSE) {
            /* Regra 2: Qualquer comando que seja alvo de um desvio é líder */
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

            /* Regra 3: Qualquer comando que segue imediatamente um desvio é líder */
            if (i + 1 < cfg->total_instrucoes) {
                cfg->instrucoes[i + 1].eh_lider = true;
            }
        }
    }

    /* =========================================================================
     * ETAPA 2: Construção e Agrupamento dos Blocos Básicos
     * ========================================================================= */

    cfg->total_blocos = 0;
    cfg->capacidade_blocos = 16;
    cfg->blocos = (BlocoBasico *)malloc(cfg->capacidade_blocos * sizeof(BlocoBasico));

    BlocoBasico *bloco_atual = NULL;
    int contador_id_bloco = 1;

    for (int i = 0; i < cfg->total_instrucoes; i++) {
        if (cfg->instrucoes[i].eh_lider) {
            /* Realocação do vetor de blocos se necessário */
            if (cfg->total_blocos >= cfg->capacidade_blocos) {
                cfg->capacidade_blocos *= 2;
                cfg->blocos = (BlocoBasico *)realloc(cfg->blocos, cfg->capacidade_blocos * sizeof(BlocoBasico));
            }

            /* Inicialização de um novo bloco básico */
            bloco_atual = &cfg->blocos[cfg->total_blocos++];
            memset(bloco_atual, 0, sizeof(BlocoBasico));

            /* Atribuição de ID: se a instrução líder trouxer rótulo bbN ou numérico, utiliza-o */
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

        /* Adicionar a instrução atual ao bloco atualmente aberto */
        if (bloco_atual) {
            if (bloco_atual->total_instrucoes >= bloco_atual->capacidade_instrucoes) {
                bloco_atual->capacidade_instrucoes *= 2;
                bloco_atual->indices_instrucoes = (int *)realloc(bloco_atual->indices_instrucoes,
                                                                  bloco_atual->capacidade_instrucoes * sizeof(int));
            }
            bloco_atual->indices_instrucoes[bloco_atual->total_instrucoes++] = i;
        }
    }

    /* =========================================================================
     * ETAPA 3: Determinação das Arestas de Sucessão (succs)
     * ========================================================================= */

    for (int b = 0; b < cfg->total_blocos; b++) {
        BlocoBasico *bloco = &cfg->blocos[b];
        if (bloco->total_instrucoes == 0) continue;

        /* A análise de saída depende exclusivamente da última instrução do bloco */
        int idx_ultima_instr = bloco->indices_instrucoes[bloco->total_instrucoes - 1];
        InstrucaoC3E *ultima = &cfg->instrucoes[idx_ultima_instr];

        int id_proximo_bloco = (b + 1 < cfg->total_blocos) ? cfg->blocos[b + 1].id : -1;

        if (ultima->tipo == INSTR_GOTO) {
            /* Desvio incondicional: único sucessor é o bloco alvo */
            int idx_alvo = cfg_busca_instrucao_por_rotulo(cfg, ultima->alvo_salto1);
            int id_alvo = cfg_busca_bloco_por_instrucao(cfg, idx_alvo);
            if (id_alvo > 0) {
                adiciona_sucessor(bloco, id_alvo);
            }
        } else if (ultima->tipo == INSTR_IF_GOTO) {
            /* Desvio condicional: dois sucessores (alvo do salto e fallthrough sequencial) */
            int idx_alvo = cfg_busca_instrucao_por_rotulo(cfg, ultima->alvo_salto1);
            int id_alvo = cfg_busca_bloco_por_instrucao(cfg, idx_alvo);
            if (id_alvo > 0) {
                adiciona_sucessor(bloco, id_alvo);
            }
            /* Fallthrough quando a condição não é satisfeita */
            if (id_proximo_bloco > 0) {
                adiciona_sucessor(bloco, id_proximo_bloco);
            }
        } else if (ultima->tipo == INSTR_IF_GOTO_ELSE) {
            /* Desvio condicional com dois alvos explícitos */
            int idx_alvo1 = cfg_busca_instrucao_por_rotulo(cfg, ultima->alvo_salto1);
            int id_alvo1 = cfg_busca_bloco_por_instrucao(cfg, idx_alvo1);
            int idx_alvo2 = cfg_busca_instrucao_por_rotulo(cfg, ultima->alvo_salto2);
            int id_alvo2 = cfg_busca_bloco_por_instrucao(cfg, idx_alvo2);

            if (id_alvo1 > 0) adiciona_sucessor(bloco, id_alvo1);
            if (id_alvo2 > 0) adiciona_sucessor(bloco, id_alvo2);
        } else {
            /* Comandos comuns (atribuição, chamadas, etc.): transição sequencial por fallthrough */
            if (id_proximo_bloco > 0) {
                adiciona_sucessor(bloco, id_proximo_bloco);
            }
        }
    }
}

/**
 * @brief Libera com integridade toda a memória dinâmica associada ao grafo.
 *
 * @param cfg Grafo a ter sua memória liberada.
 */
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
