# AGENTS.md — Diretrizes para Antigravity & Agentes Autônomos

Bem-vindo ao projeto **CFG Structure Engine** (`cfg-structure`). Este documento estabelece os padrões arquiteturais, diretrizes de código, convenções de nomenclatura e fundamentos teóricos que todos os agentes de IA devem seguir rigorosamente ao contribuir para este repositório.

---

## 1. Contexto e Fundamentação Teórica

### 1.1 Disciplina e Bibliografia
- **Disciplina:** Compiladores — Ciência da Computação.
- **Professor Titular:** Dr. Ricardo Vargas Dorneles.
- **Bibliografia Oficial:** *Compilers: Principles, Techniques, and Tools* (Aho, Lam, Sethi, Ullman — conhecido como "O Livro do Dragão").
- **Material de Referência Local:** [especificacao_trabalho_cfg.md](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/especificacao_trabalho_cfg.md) e [ementa_e_notas_de_aula_compiladores.pdf](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/ementa_e_notas_de_aula_compiladores.pdf).

### 1.2 Objetivo do Sistema
Processar programas escritos em **Código de Três Endereços (C3E / TAC)**, particionar o código em **Blocos Básicos** e construir o **Grafo de Fluxo de Controle (CFG — Control Flow Graph)**, determinando os sucessores (`succs`) de cada bloco e formatando a saída para arquivo conforme o padrão de otimização de compiladores (inspirado no GCC `.011t.cfg`).

### 1.3 Algoritmo Clássico de Determinação de Blocos Básicos (Dragon Book)
1. **Identificação dos Líderes:**
   - **Líder 1:** O primeiro comando de 3 endereços do programa.
   - **Líder 2:** Qualquer comando que seja o alvo de um desvio condicional ou incondicional (destino de `goto` ou `if ... goto`).
   - **Líder 3:** Qualquer comando que segue imediatamente um comando de desvio condicional ou incondicional.
2. **Formação dos Blocos:**
   - Cada bloco básico se inicia em um líder e se estende até (mas não inclui) o próximo comando líder ou até o final do programa.
3. **Cálculo de Sucessores (`succs`):**
   - Se um bloco termina com `goto L`, seu único sucessor é o bloco que contém o comando alvo $L$.
   - Se termina com `if cond goto L1 [else goto L2]`:
     - O bloco do alvo $L_1$ é sucessor.
     - Se houver `else goto L2`, o bloco do alvo $L_2$ é sucessor; se não houver `else` explícito, a execução continua em sequência (*fallthrough*), logo o bloco imediatamente seguinte é sucessor.
   - Se o bloco termina com comando sem desvio (ex: atribuição), a execução continua em sequência (*fallthrough*), logo o bloco seguinte é sucessor.

---

## 2. Padrões de Código e Estilo do Professor

Ao analisar os fontes das aulas do Prof. Dorneles (`Aula_01` a `Aula_07`), observam-se padrões fundamentais que devem ser respeitados, aliados às melhores práticas modernas de C:

### 2.1 Padrão de Nomenclatura e Vocabulário
- **Tokens:** Constantes ou enumerações com prefixo `TK_`, como:
  `TK_id`, `TK_Const_Int`, `TK_Atrib`, `TK_Mais`, `TK_Menos`, `TK_Mult`, `TK_Div`, `TK_if`, `TK_goto`, `TK_pv`, `TK_dois_pontos`, `TK_Abre_Colch`, `TK_Fecha_Colch`, `TK_Maior`, `TK_Menor`, `TK_Igual`, `TK_Diferente`, `TK_Fim_Arquivo`.
- **Funções Léxicas e Parser:**
  - `le_char()`: Leitura de caracteres gerenciando linha e coluna.
  - `le_token()`: Máquina de estados léxica que consome caracteres e popula variáveis de token.
  - `pal_res()`: Verificação de palavras reservadas (`if`, `goto`, `else`).
  - `marca_pos()` e `restaura()`: Funções para controle de backtracking quando necessário.
- **Estruturas de Dados:**
  - Prefixadas com `T` ou `t_` ou tipos claros: `t_instrucao`, `t_bloco`, `t_grafo_cfg`, `t_token`.
  - Terminologia conceitual aderente às notas de aula: `lider`, `bloco`, `sucessores` (`succs`), `predecessores` (`preds`), `rotulo`, `alvo`.

### 2.2 Requisitos Críticos de Portabilidade e Boas Práticas (C99/C11)
- **Linguagem Oficial:** C puro (ISO C99 ou C11).
- **Proibido usar `<conio.h>`:** O código do professor usava bibliotecas exclusivas de MS-DOS/Windows como `<conio.h>` (`getch()`) e `system("pause")`. **Não utilize essas dependências!** Use exclusivamente a biblioteca padrão ISO C (`<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<ctype.h>`, `<stdbool.h>`).
- **Suporte Multiplataforma Nativo:**
  - Deve compilar e executar sem avisos em **Linux (Ubuntu, Fedora)** e **Windows 10+** (GCC MinGW-w64 e MSVC).
  - Nunca utilize caminhos absolutos com barras invertidas `C:\\teste\\` no código. Utilize argumentos de linha de comando (`argv[1]`, `argv[2]`).
  - Trate finais de linha tanto Unix (`\n`) quanto Windows (`\r\n`). O leitor léxico deve ignorar `\r`.
- **Gerenciamento de Memória Seguro:**
  - Alocação dinâmica com verificação de ponteiro nulo.
  - Funções de liberação de memória dedicadas (`libera_cfg()`, `libera_instrucoes()`).
  - Sem estouro de buffer: prefira tamanhos dinâmicos ou use `snprintf`, `strncpy` com limites bem definidos.

---

## 3. Estrutura do Repositório

```text
cfg-structure/
├── documentation/               # Documentos de apoio, guias e especificações
│   ├── especificacao_trabalho_cfg.md
│   ├── ementa_e_notas_de_aula_compiladores.pdf
│   └── guia_ambiente_e_execucao.md
├── cfg_engine/                  # Projeto C do analisador de CFG
│   ├── include/                 # Arquivos de cabeçalho (.h)
│   ├── src/                     # Arquivos fonte (.c)
│   ├── bin/                     # Binário executável compilado
│   ├── examples/                # Casos de teste de C3E (.c3e)
│   ├── Makefile                 # Makefile portátil (Linux e Windows MinGW)
│   └── CMakeLists.txt           # Build CMake multiplataforma
├── .agents/                     # Customizações Antigravity
│   ├── rules/                   # Regras de projeto (.md)
│   └── skills/                  # Habilidades sob demanda (.md)
├── .github/                     # Instruções para GitHub Copilot / VSCode
│   └── copilot-instructions.md
└── .vscode/                     # Configurações do VSCode
    ├── tasks.json
    ├── launch.json
    └── settings.json
```

---

## 4. Comandos Essenciais

### Compilação
```bash
# Via Makefile
cd cfg_engine && make

# Via CMake
cd cfg_engine && cmake -B build -S . && cmake --build build
```

### Execução de Testes
```bash
cd cfg_engine
./bin/cfg_engine examples/exemplo_definicao.c3e saida_definicao.txt
./bin/cfg_engine examples/exemplo_quicksort_slides.c3e saida_quicksort.txt
```

---

## 5. Regras para Agentes Autônomos
1. **Preserve a Integridade de Documentação:** Não altere especificações já homologadas a menos que explicitamente solicitado pelo usuário.
2. **Modularização e Clareza:** Mantenha separação clara de responsabilidades:
   - `lexer`: Reconhece tokens C3E.
   - `parser`: Reconhece instruções (labels, atribuições, saltos).
   - `cfg`: Identifica líderes, particiona blocos básicos e calcula grafo de sucessores.
   - `io`: Formata saída conforme o padrão exigido.
3. **Não introduza dependências externas:** O projeto deve ser compilável com compilador C padrão (`gcc main.c ...`) sem necessidade de bibliotecas de terceiros.
