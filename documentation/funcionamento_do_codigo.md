# Funcionamento Técnico e Arquitetura do Código-Fonte

Este documento detalha a arquitetura interna, as estruturas de dados, os algoritmos e o fluxo de execução dos módulos que compõem o **CFG Structure Engine** (`cfg_engine`).

---

## 1. Visão Geral da Arquitetura

O sistema é construído segundo o modelo clássico de pipeline linear em três fases: **Análise Léxica e Sintática (Front-end de C3E)**, **Análise de Fluxo e Particionamento em Blocos (Núcleo CFG)** e **Geração e Serialização de Relatório (Back-end de I/O)**.

```mermaid
flowchart TD
    A["Arquivo de Entrada (.c3e)"] --> B["parser_carrega_arquivo()"]
    B --> C["lexer_proximo_token()"]
    C --> B
    B --> D["Vetor Linear de Instruções (InstrucaoC3E[])"]
    D --> E["cfg_construir()"]
    subgraph "Núcleo de Construção do CFG"
        E --> F["Etapa 1: Identificação de Líderes (3 Regras)"]
        F --> G["Etapa 2: Agrupamento em Blocos Básicos (BlocoBasico[])"]
        G --> H["Etapa 3: Resolução de Rótulos e Cálculo de 'succs'"]
    end
    H --> I["GrafoCFG Consolidado"]
    I --> J["io_grava_saida_cfg()"]
    I --> K["io_imprime_cfg_console()"]
    J --> L["Arquivo de Saída (.txt)"]
    K --> M["Terminal / Stdout"]
```

---

## 2. Estruturas de Dados Centrais (`include/common.h`)

O projeto evita o uso de variáveis globais ocultas. Todo o estado do programa reside na estrutura `GrafoCFG`, composta por dois vetores dinâmicos principais: o de instruções lineares e o de blocos básicos.

### 2.1 Classificação das Instruções (`TipoInstrucao`)
```c
typedef enum {
    INSTR_LABEL,           // Rótulo isolado ("LB001:", "<bb 2>:")
    INSTR_GOTO,            // Desvio incondicional ("goto LB000;")
    INSTR_IF_GOTO,         // Desvio condicional simples ("if a > 0 goto bb4")
    INSTR_IF_GOTO_ELSE,    // Desvio condicional com ramo else ("if ... goto L1; else goto L2;")
    INSTR_ASSIGN_1,        // Atribuição unária ou cópia simples ("t1 = t0", "x = -y")
    INSTR_ASSIGN_2,        // Atribuição binária ("t0 = t0 + 1", "T1 = n * 4")
    INSTR_OTHER            // Outras instruções
} TipoInstrucao;
```

### 2.2 Representação de Instrução (`InstrucaoC3E`)
Cada linha processada do código intermediário é decodificada em uma instância de `InstrucaoC3E`:
- `indice`: Posição linear $0 \le i < N$.
- `texto`: Linha canônica preservada para reprodução no bloco.
- `tipo`: Classificação funcional conforme o enum acima.
- `rotulo_proprio`: Identificador associado diretamente a este comando (ex: `bb2`, `LB001`).
- `alvo_salto1`: Destino do salto (`goto` ou condição verdadeira).
- `alvo_salto2`: Destino alternativo (ramo `else`, se presente).
- `eh_lider`: Flag booleana que indica se o comando inicia um bloco básico.

### 2.3 Bloco Básico (`BlocoBasico`)
Representa um nó do grafo de fluxo:
- `id`: Identificador numérico do bloco (ex: 1, 2, 3...).
- `rotulo_bb`: Rótulo de exibição (ex: `<bb 2>`).
- `indices_instrucoes`: Vetor dinâmico contendo os índices das instruções agrupadas.
- `total_instrucoes` e `capacidade_instrucoes`: Dimensões para controle de buffer.
- `sucessores`: Vetor dinâmico com os IDs dos blocos alcançáveis diretamente a partir da saída deste bloco (`succs`).

---

## 3. Módulo Léxico (`src/lexer.c` e `include/lexer.h`)

O analisador léxico atua como uma máquina de estados finitos que opera sobre ponteiros de memória:

1. **Normalização e Tratamento de Espaços:**
   - A função `trim_whitespace()` elimina espaços em branco das extremidades *in-place*.
   - A função `normaliza_nome_rotulo()` remove caracteres de pontuação (`<`, `>`, `:`, `;`) para unificar referências como `<bb 2>:`, `bb2`, `bb 2` e `LB01:`.
2. **Filtragem de Comentários:**
   - Comentários de linha iniciados por `//` são consumidos até o caractere de quebra de linha `\n`.
   - Comentários de bloco delimitados por `/*` e `*/` são ignorados integralmente.
3. **Reconhecimento de Tokens Especiais:**
   - Rótulos delimitados por colchetes pontiagudos (`<bb N>` ou `<D.XXXX>`) são capturados como tokens dedicados `TK_ROTULO_BB`.
   - Operadores compostos (`:=`, `==`, `!=`, `<=`, `>=`) são analisados por consulta ao caractere seguinte (*lookahead* de 1 símbolo via `lexer_peek`).
   - Identificadores são categorizados entre palavras-chave (`if`, `goto`, `else`) e identificadores genéricos (`TK_ID`).

---

## 4. Módulo Sintático (`src/parser.c` e `include/parser.h`)

O parser é responsável pela ingestão do arquivo físico e povoamento do vetor linear:

1. **Limpeza Prévia de Linha:**
   - Remove comentários e prefixos numéricos de linha (ex: `1. if n<m goto 27` é convertido em `if n<m goto 27`).
2. **Desacoplamento de Rótulos:**
   - Se uma linha contém apenas um rótulo (como `<bb 2>:` ou `LB001:`), esse identificador é retido na variável `rotulo_pendente` e atribuído formalmente à próxima instrução executável.
   - Se uma linha contém rótulo e instrução na mesma linha (ex: `LB01: a = b + c`), o rótulo é extraído e o restante da linha segue para classificação.
3. **Classificação Sintática (`parser_identifica_tipo_linha`):**
   - Utiliza a sequência de tokens para distinguir:
     - Instruções `if`: busca a ocorrência de `goto` para extrair o rótulo principal e verifica se há cláusula `else goto` para o segundo alvo.
     - Instruções `goto`: extrai o rótulo de destino imediato.
     - Atribuições: localiza `=` ou `:=` e contabiliza os operadores aritméticos à direita para classificar entre atribuição simples (`INSTR_ASSIGN_1`) ou binária (`INSTR_ASSIGN_2`).
4. **Alocação Dinâmica Expansível:**
   - O vetor `cfg->instrucoes` inicia com 32 posições e dobra de tamanho conforme necessário, garantindo complexidade amortizada $O(1)$ por inserção.

---

## 5. Módulo de Construção do CFG (`src/cfg.c` e `include/cfg.h`)

Implementa as três etapas fundamentais de construção do grafo:

### 5.1 Etapa 1: Eleição dos Líderes
Aplica deterministamente três regras canônicas:
1. **Regra 1:** A instrução de índice $0$ é marcada como líder (`eh_lider = true`).
2. **Regra 2:** Para qualquer instrução de salto (`goto`, `if ... goto` ou `if ... goto ... else`):
   - Localiza o índice da instrução de destino através de `cfg_busca_instrucao_por_rotulo()` e marca essa instrução como líder.
3. **Regra 3:** Para qualquer instrução de salto, se houver uma instrução imediatamente seguinte no vetor (índice $i + 1 < N$), ela é marcada como líder.

### 5.2 Resolução de Rótulos (`cfg_busca_instrucao_por_rotulo`)
A busca implementa tolerância semântica em 3 níveis:
- **Nível 1 (Texto Exato):** Compara a string normalizada do rótulo da instrução com o alvo do salto.
- **Nível 2 (Numérico):** Caso o alvo seja puramente numérico (ex: `goto 6` ou `goto 22`), mapeia tanto para a instrução na linha correspondente (1-based) quanto para o índice linear (0-based).
- **Nível 3 (Formato Gimple `bbN`):** Reconhece que `bb4` referencia uma instrução rotulada com `4` ou `<bb 4>`.

### 5.3 Etapa 2: Agrupamento em Blocos Básicos
- Varre o vetor linear de $0$ a $N-1$.
- Cada instrução com `eh_lider == true` fecha o bloco anterior (se houver) e inicia um novo `BlocoBasico`.
- O ID do bloco preserva a numeração original indicada no código sempre que disponível (ex: `<bb 2>` gera bloco com ID 2), ou segue numeração sequencial crescente.
- Todas as instruções subsequentes até o próximo líder são associadas ao bloco aberto.

### 5.4 Etapa 3: Cálculo das Arestas de Sucessão (`succs`)
A determinação dos sucessores de um bloco $B$ depende exclusivamente de sua **última instrução**:
- **Se a última instrução for `goto L`:**
  - O único sucessor é o bloco que contém o líder apontado por $L$.
- **Se a última instrução for `if cond goto L`:**
  - Sucessor 1: o bloco alvo de $L$ (ramo tomado).
  - Sucessor 2: o bloco imediatamente seguinte na ordem textual $B_{seq}$ (*fallthrough* quando a condição é falsa).
- **Se a última instrução for `if cond goto L1 else goto L2`:**
  - Sucessor 1: bloco do alvo $L_1$.
  - Sucessor 2: bloco do alvo $L_2$.
- **Se a última instrução for uma instrução sequencial normal (atribuição, chamada, etc.):**
  - O bloco transfere o fluxo naturalmente para o bloco seguinte $B_{seq}$ (*fallthrough*).
  - Se for o último bloco do programa e não houver salto, a lista de sucessores permanece vazia.
- A função auxiliar `adiciona_sucessor()` verifica unicidade, impedindo arestas redundantes entre o mesmo par de blocos.

---

## 6. Módulo de Formatação e Saída (`src/io_formatter.c` e `include/io_formatter.h`)

1. **Gravação em Arquivo (`io_grava_saida_cfg`):**
   - Emite primeiro o bloco de conectividade:
     ```text
     Bloco 2: succs { 4 3 }
     Bloco 3: succs { 4 }
     Bloco 4: succs { }
     ```
   - Emite uma linha em branco.
   - Emite as seções individuais de cada bloco:
     ```text
     <bb 2>:
     if a>0 goto bb4

     <bb 3>:
     t0 = t0 +1
     goto bb4;

     <bb 4>:
     t1 = t0+1
     ```
2. **Impressão em Console (`io_imprime_cfg_console`):**
   - Apresenta o mesmo conteúdo com recuo e formatação amigável para inspeção imediata no terminal.

---

## 7. Gerenciamento de Memória e Ciclo de Vida

O ciclo de vida das estruturas é estritamente controlado para evitar vazamentos de memória (*memory leaks*):

```c
GrafoCFG cfg;
memset(&cfg, 0, sizeof(GrafoCFG));

// 1. Aloca e preenche cfg.instrucoes
parser_carrega_arquivo(entrada, &cfg);

// 2. Aloca cfg.blocos e seus vetores internos (indices_instrucoes e sucessores)
cfg_construir(&cfg);

// 3. Emite saída em arquivo
io_grava_saida_cfg(saida, &cfg);

// 4. Libera toda a hierarquia de memória alocada
cfg_liberar(&cfg);
```

A função `cfg_liberar()` percorre todos os blocos alocados, desaloca seus vetores internos e, em seguida, desaloca o vetor de blocos e o vetor de instruções, restaurando o ponteiro para `NULL`.
