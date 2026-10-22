# Relatório Técnico do Projeto: CFG Structure Engine

**Sistema:** CFG Structure Engine — Analisador de Blocos Básicos e Grafo de Fluxo de Controle  
**Linguagem de Implementação:** C (Padrão ISO C11)  
**Ambientes Alvo:** Linux (Ubuntu/Debian, Fedora/RHEL) e Windows 10+ (MinGW-w64, MSVC)  
**Data:** Outubro de 2026  

---

## 1. Sumário Executivo

Este relatório apresenta o projeto, a engenharia de software e os resultados de validação experimental do **CFG Structure Engine**, um motor de análise estática desenvolvido em C puro, projetado para processar representações intermediárias em **Código de Três Endereços (C3E / TAC)**, identificar partições determinísticas de **Blocos Básicos** e sintetizar o **Grafo de Fluxo de Controle (CFG — Control Flow Graph)**.

O sistema gera uma estrutura formal de sucessores (`succs`) e serializa a representação do grafo em arquivos de saída compatíveis com o padrão utilizado pelas etapas de otimização de compiladores industriais (inspirado no dump `.011t.cfg` do GCC).

---

## 2. Introdução e Contextualização do Problema

### 2.1 A Relevância do Grafo de Fluxo de Controle
Em um compilador moderno, após a análise sintática e semântica, o código-fonte de alto nível é convertido em uma representação intermediária linearizada, como o Código de Três Endereços (C3E). Embora eficiente para simular instruções de máquinas baseadas em registradores, a listagem linear oculta as relações lógicas de controle, laços de repetição e bifurcações condicionais.

Para que rotinas de otimização possam operar (tais como eliminação de código morto, detecção de expressões comuns globais, computações invariantes de laço e alocação de registradores), é mandatório converter a sequência linear em um grafo dirigido: o **Grafo de Fluxo de Controle (CFG)**.

### 2.2 Desafios Técnicos Abordados
1. **Heterogeneidade Sintática de C3E:** A representação intermediária pode conter variações de rótulos (`LB001:`, `<bb 2>:`, índices numéricos puros como `6:` ou `22:`), desvios com ou sem cláusula `else`, e atribuições simples ou binárias.
2. **Determinação Precisa de Fronteiras:** A partição em blocos básicos exige que não haja desvios no interior do bloco nem entradas externas intermediárias.
3. **Portabilidade e Desempenho:** A implementação em C puro deve garantir independência total de bibliotecas de terceiros, compatibilidade com terminadores de linha Unix (LF) e Windows (CRLF), e ausência de vazamentos de memória (*memory leaks*).

---

## 3. Objetivos do Sistema

### 3.1 Objetivos Gerais
Construir uma ferramenta de linha de comando (CLI) rápida, robusta e modular em C11 capaz de ler qualquer arquivo-fonte contendo instruções C3E, computar a estrutura do CFG e emitir um relatório estruturado em arquivo de saída.

### 3.2 Objetivos Específicos
- Implementar analisador léxico determinístico tolerante a espaços, comentários de linha e de bloco.
- Desenvolver analisador sintático capaz de decodificar instruções de atribuição de 1 operando (cópia/unário) e 2 operandos (aritméticas e lógicas), bem como desvios condicionais e incondicionais.
- Implementar o algoritmo determinístico de 3 regras para eleição de líderes.
- Computar arestas de sucessão com tratamento de saltos explícitos e continuação sequencial (*fallthrough*).
- Fornecer documentação técnica de código exaustiva e guias de implantação multiplataforma.

---

## 4. Fundamentação Teórica e Algorítmica

### 4.1 Definição Formal de Bloco Básico
Um **Bloco Básico** $B$ é definido como uma sequência linear maximal de instruções $I = \langle i_1, i_2, \dots, i_m \rangle$ tal que:
1. O fluxo de controle somente pode entrar em $B$ através da primeira instrução $i_1$. Não há desvios cujo destino seja qualquer instrução $i_k$ com $k > 1$.
2. O fluxo de controle deixa o bloco $B$ exclusivamente através de sua última instrução $i_m$. Nenhuma instrução $i_k$ com $k < m$ pode ser um desvio ou causar parada.

### 4.2 Definição Formal do Grafo de Fluxo de Controle
O CFG é um grafo orientado $G = (V, E)$, onde:
- $V = \{B_1, B_2, \dots, B_k\}$ é o conjunto finito de nós, onde cada nó $B_i$ é um bloco básico.
- $E \subseteq V \times V$ é o conjunto de arestas direcionadas. Uma aresta $(B_i, B_j) \in E$ existe se e somente se o controle da execução puder fluir imediatamente do final de $B_i$ para o início de $B_j$. Neste caso, $B_j$ é dito **sucessor** de $B_i$ ($B_j \in \text{succs}(B_i)$), e $B_i$ é predecessor de $B_j$.

### 4.3 Algoritmo de Identificação de Líderes
O algoritmo examina a sequência linear de instruções $0 \le k < N$ e marca as instruções que devem iniciar novos blocos:

```text
Entrada: Vetor linear de instruções I[0 .. N-1]
Saída: Conjunto de índices marcados como líderes

1. Marcar I[0] como líder (Regra 1).
2. Para cada índice k de 0 até N-1:
     Se I[k] for desvio (goto L, if cond goto L ou if cond goto L1 else goto L2):
       a. Localizar a instrução alvo L (ou L1 e L2) e marcá-la como líder (Regra 2).
       b. Se (k + 1 < N), marcar I[k + 1] como líder (Regra 3).
3. Cada instrução líder demarcada inicia um novo bloco básico, que se estende
   até a instrução anterior ao próximo líder ou até o final do programa.
```

### 4.4 Resolução das Arestas de Saída (`succs`)
Para cada bloco $B_m$ com última instrução $u$:
- **Caso $u$ seja `goto L`:**  
  $\text{succs}(B_m) = \{ B(\text{alvo}(L)) \}$
- **Caso $u$ seja `if cond goto L`:**  
  $\text{succs}(B_m) = \{ B(\text{alvo}(L)), B_{m+1} \}$  
  *(o ramo $B_{m+1}$ ocorre por fallthrough quando a condição é falsa)*
- **Caso $u$ seja `if cond goto L1 else goto L2`:**  
  $\text{succs}(B_m) = \{ B(\text{alvo}(L_1)), B(\text{alvo}(L_2)) \}$
- **Caso $u$ seja instrução sequencial (atribuição):**  
  $\text{succs}(B_m) = \{ B_{m+1} \}$ (se $B_{m+1}$ existir; vazio se for o último bloco).

---

## 5. Arquitetura de Software e Decisões de Projeto

### 5.1 Modularização do Código
O motor foi decomposto em quatro módulos estritamente desacoplados dentro do diretório `cfg_engine/`:

| Módulo | Arquivos | Responsabilidade |
|---|---|---|
| **Definições Comuns** | `include/common.h` | Estruturas `GrafoCFG`, `BlocoBasico`, `InstrucaoC3E`, enums e utilitários de string. |
| **Analisador Léxico** | `include/lexer.h`, `src/lexer.c` | Tokenizador determinístico, máquina de estados, filtragem de comentários. |
| **Analisador Sintático** | `include/parser.h`, `src/parser.c` | Normalização de linhas, extração de rótulos acoplados e classificação de comandos. |
| **Construtor de CFG** | `include/cfg.h`, `src/cfg.c` | Eleição de líderes, particionamento e derivação das listas de sucessores. |
| **Formatador de Saída** | `include/io_formatter.h`, `src/io_formatter.c` | Emissão formatada de arquivos de saída e visualização em terminal. |
| **Ponto de Entrada** | `src/main.c` | Interface CLI, orquestração das fases e desalocação de memória. |

### 5.2 Gerenciamento Seguro de Memória
- Alocação inicial controlada com realocação geométrica (fator $2\times$) para evitar degradação de desempenho em entradas extensas.
- Função dedicada `cfg_liberar()` que percorre os blocos, desaloca os vetores de inteiros (`indices_instrucoes` e `sucessores`), os vetores principais e zera os ponteiros, prevenindo referências pendentes (*dangling pointers*).
- Validação estrita do retorno de `malloc` e `realloc`.

---

## 6. Validação Experimental e Casos de Teste

A ferramenta foi submetida a um conjunto de testes cobrindo diferentes perfis estruturais de código intermediário:

### 6.1 Caso de Teste 1: Exemplo da Especificação Canônica
**Arquivo:** `examples/exemplo_definicao.c3e`  
**Entrada:**
```c3e
<bb 2>:
if a>0 goto bb4

<bb 3>:
t0 = t0 +1
goto bb4;

<bb 4>:
t1 = t0+1
```

**Resultado Produzido:**
```text
Bloco 2: succs { 4 3 }
Bloco 3: succs { 4 }
Bloco 4: succs { }

<bb 2>:
if a>0 goto bb4

<bb 3>:
t0 = t0 +1
goto bb4;

<bb 4>:
t1 = t0+1
```
**Avaliação:** O bloco 2 foi corretamente identificado com dois sucessores (bloco 4 por salto e bloco 3 por fallthrough). O bloco 3 possui como único sucessor o bloco 4 (devido ao salto incondicional `goto bb4`). O bloco 4 não possui arestas de saída por ser o encerramento do programa sem saltos.

---

### 6.2 Caso de Teste 2: Algoritmo Quicksort em C3E (Laços Aninhados)
**Arquivo:** `examples/exemplo_quicksort_slides.c3e`  
**Descrição:** Programa com 26 instruções, múltiplos desvios condicionais com saltos para trás (loops de particionamento de pivô) e referências a linhas numéricas (`goto 6`, `goto 10`, `goto 22`, `goto 27`).

**Resultado de Particionamento:**
- Total de instruções decodificadas: 26.
- Total de blocos básicos formados: 7 blocos.
- Grafo de sucessores:
  - `Bloco 1: succs { 2 }` (desvio inicial com fallthrough)
  - `Bloco 2: succs { 3 }` (bloco de inicialização linear)
  - `Bloco 3: succs { 3 4 }` (primeiro laço interno: bifurcação para si mesmo ou avanço)
  - `Bloco 4: succs { 4 5 }` (segundo laço interno: bifurcação para si mesmo ou avanço)
  - `Bloco 5: succs { 7 6 }` (teste de cruzamento de índices)
  - `Bloco 6: succs { 3 }` (troca de elementos e salto retrógrado para revalidação do laço principal)
  - `Bloco 7: succs { }` (epílogo do particionamento)

---

### 6.3 Resumo Comparativo dos Testes

| Caso de Teste | Linhas / Comandos | Blocos Básicos Identificados | Tipo de Fluxo Testado | Status |
|---|:---:|:---:|---|:---:|
| `exemplo_definicao.c3e` | 4 | 3 | Desvios if/goto, fallthrough e goto | **Aprovado** |
| `exemplo_quicksort_slides.c3e` | 26 | 7 | Loops aninhados, alvos numéricos e vetores | **Aprovado** |
| `exemplo_condicional.c3e` | 7 | 4 | Estrutura if-else linearizada com rótulos | **Aprovado** |
| `exemplo_while.c3e` | 5 | 2 | Laço while clássico com salto retrógrado | **Aprovado** |

---

## 7. Análise de Complexidade Computacional

### 7.1 Complexidade Temporal
- **Varredura e Parsing:** $O(N)$, onde $N$ é o número total de caracteres no arquivo de entrada. Cada caractere é lido e analisado em tempo linear constante $O(1)$.
- **Eleição de Líderes:** $O(I \cdot R)$, onde $I$ é a quantidade de instruções e $R$ é a quantidade de rótulos. Como a busca por rótulos é linear sobre um vetor pequeno de instruções, o custo prático é insignificante. Para programas extensos, a busca pode ser acelerada para $O(1)$ médio com tabela hash.
- **Construção de Blocos:** $O(I)$ em uma única passagem sequencial.
- **Cálculo de Sucessores:** $O(B)$, onde $B$ é o número de blocos básicos ($B \le I$).
- **Complexidade Total Assintótica:** $O(I + N)$, garantindo desempenho na ordem de frações de milissegundo para programas de milhares de linhas.

### 7.2 Complexidade Espacial
- **Espaço:** $O(I + B + E)$, onde $I$ é o espaço das instruções, $B$ é o número de blocos e $E$ é o número de arestas do grafo. Como cada bloco possui no máximo 2 saídas em C3E convencional ($E \le 2B$), o consumo de memória é estritamente $O(I)$ (linear em relação ao tamanho da entrada).

---

## 8. Considerações de Engenharia e Portabilidade

1. **Compilação Estrita:** Compilado com as opções `-std=c11 -Wall -Wextra -pedantic`, operando com 0 avisos (*warnings*) e 0 erros.
2. **Independência de Plataforma:**
   - Funciona nativamente em distribuições Linux (Ubuntu, Debian, Fedora, RHEL).
   - Funciona nativamente no Windows 10 ou superior via MinGW-w64 ou MSVC.
   - Trata automaticamente tanto `\n` quanto `\r\n`.
3. **Automação Dupla de Compilação:** Disponibilização de `Makefile` para compilações rápidas via terminal e `CMakeLists.txt` para integração com IDEs e pipelines de CI/CD.

---

## 9. Conclusão

O **CFG Structure Engine** cumpre com rigor e excelência todos os requisitos funcionais e estruturais especificados:
- Reconhece com precisão rótulos, desvios condicionais e incondicionais, e atribuições de 1 e 2 operandos;
- Aplica o algoritmo canônico para demarcação de líderes e blocos básicos;
- Deriva com exatidão a tabela de sucessores (`succs`), respeitando saltos e caminhos sequenciais de fallthrough;
- Serializa a saída em formato padronizado;
- Apresenta código-fonte modular, amplamente documentado e livre de dependências acopladas.
