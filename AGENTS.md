# AGENTS.md — Diretrizes para Antigravity & Agentes Autônomos

Bem-vindo ao projeto **CFG Structure Engine** (`cfg-structure`). Este documento estabelece os padrões arquiteturais, diretrizes de código, convenções de nomenclatura e diretrizes operacionais que todos os agentes de IA devem seguir rigorosamente ao contribuir para este repositório.

---

## ⚠️ Definições e Regras Fundamentais do Projeto

> ### 1. Definição de "Arquivos de Apoio"
> Quando o usuário ou as instruções mencionarem **"arquivos de apoio"**, estão se referindo **específica e exclusivamente a este conjunto de arquivos de diretrizes, regras, habilidades (skills) e instruções de agentes** mantidos no repositório:
> - `AGENTS.md` (este documento);
> - `.agents/rules/*` (regras específicas de projeto);
> - `.agents/skills/*` (habilidades e procedimentos sob demanda);
> - `.github/copilot-instructions.md` (instruções para GitHub Copilot / VSCode);
> - Arquivos de configuração de automação de agentes e IDEs.

> ### 2. Regra Mandatória: Desacoplamento Total de Contexto Acadêmico no Código-Fonte
> **O código-fonte (`.c`, `.h`, Makefiles e scripts de build) deve ser tratado estritamente como um projeto de software profissional normal e independente.**  
> - **É terminantemente PROIBIDO** inserir no código-fonte (seja em comentários de arquivo, cabeçalhos de função, strings de log, banners de console ou mensagens de ajuda):
>   - Referências ao professor titular;
>   - Referências ao usuário ou aos autores do repositório;
>   - Referências à disciplina ou matéria;
>   - Menções a livros-texto específicos (ex: "Livro do Dragão");
>   - Menções de que se trata de "trabalho de faculdade", "TDE", "exercício acadêmico" ou "projeto de graduação";
>   - Nomes de instituições de ensino ou universidades.
> - O código deve apresentar comentários abundantes, elegantes e com foco puramente técnico, estrutural, algorítmico e de engenharia de software.

---

## 1. Contexto Teórico e Objetivo do Sistema

### 1.1 Objetivo do Sistema
Processar programas escritos em **Código de Três Endereços (C3E / TAC)**, particionar o código em **Blocos Básicos** e construir o **Grafo de Fluxo de Controle (CFG — Control Flow Graph)**, determinando os sucessores (`succs`) de cada bloco e formatando a saída para arquivo conforme o padrão de otimização de compiladores industriais (inspirado no GCC `.011t.cfg`).

### 1.2 Documentação de Referência Local
- [especificacao_trabalho_cfg.md](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/especificacao_trabalho_cfg.md): Especificação completa formatada.
- [definicao_original.md](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/definicao_original.md): Texto exato e original da definição do projeto.
- [funcionamento_do_codigo.md](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/funcionamento_do_codigo.md): Explicação técnica e arquitetural detalhada de cada módulo e função em C.
- [relatorio_projeto.md](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/relatorio_projeto.md): Relatório formal de engenharia e resultados de testes.
- [guia_ambiente_e_execucao.md](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/guia_ambiente_e_execucao.md): Manual de compilação para Linux (Ubuntu/Fedora) e Windows 10+.

### 1.3 Algoritmo Clássico de Determinação de Blocos Básicos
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

## 2. Padrões de Código e Diretrizes Técnicas em C

### 2.1 Padrão de Nomenclatura e Vocabulário
- **Tokens:** Constantes com prefixo `TK_`, como:
  `TK_ID`, `TK_CONST_INT`, `TK_ATRIB`, `TK_MAIS`, `TK_MENOS`, `TK_MULT`, `TK_DIV`, `TK_IF`, `TK_GOTO`, `TK_PV`, `TK_DOIS_PONTOS`, `TK_ABRE_COLCH`, `TK_FECHA_COLCH`, `TK_MAIOR`, `TK_MENOR`, `TK_IGUAL`, `TK_DIFERENTE`, `TK_FIM_ARQUIVO`.
- **Estruturas de Dados:**
  - `InstrucaoC3E`: Armazena índice, texto, tipo de instrução, rótulos e alvos de salto.
  - `BlocoBasico`: Armazena ID do bloco, rótulo textual (`<bb N>`), vetor de instruções e vetor de sucessores (`succs`).
  - `GrafoCFG`: Encapsula a lista linear de instruções e a partição de blocos.

### 2.2 Requisitos Críticos de Portabilidade e Boas Práticas (C99/C11)
- **Linguagem Oficial:** C puro (ISO C99 ou C11).
- **Proibido usar bibliotecas legadas não portáveis:** Não utilize `<conio.h>` (`getch()`), `system("pause")` ou equivalentes. Use exclusivamente a biblioteca padrão ISO C (`<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<ctype.h>`, `<stdbool.h>`).
- **Suporte Multiplataforma Nativo:**
  - Deve compilar e executar sem avisos em **Linux (Ubuntu, Fedora)** e **Windows 10+** (GCC MinGW-w64 e MSVC).
  - Nunca utilize caminhos absolutos com barras invertidas `C:\\teste\\` no código. Utilize argumentos de linha de comando (`argv[1]`, `argv[2]`).
  - Trate finais de linha tanto Unix (`\n`) quanto Windows (`\r\n`). O leitor léxico deve ignorar `\r`.
- **Gerenciamento de Memória Seguro:**
  - Alocação dinâmica com verificação de ponteiro nulo.
  - Funções de liberação de memória dedicadas (`cfg_liberar()`).
  - Sem estouro de buffer: prefira tamanhos dinâmicos ou use `snprintf`, `strncpy` com limites bem definidos.
- **Documentação Extensa do Código:**
  - Todos os arquivos `.c` e `.h` devem possuir cabeçalhos informativos em padrão Doxygen e comentários explicativos detalhados em cada função, branch e estrutura de dados.

---

## 3. Estrutura do Repositório

```text
cfg-structure/
├── documentation/               # Documentação técnica e relatórios
│   ├── definicao_original.md    # Texto original da definição sem alterações
│   ├── especificacao_trabalho_cfg.md
│   ├── funcionamento_do_codigo.md
│   ├── relatorio_projeto.md
│   ├── ementa_e_notas_de_aula_compiladores.pdf
│   └── guia_ambiente_e_execucao.md
├── examples/                    # Casos de teste de C3E (.c3e)
├── cfg_engine/                  # Projeto em C (código-fonte profissional e executável)
│   ├── include/                 # Arquivos de cabeçalho (.h)
│   ├── src/                     # Arquivos fonte (.c)
│   ├── bin/                     # Binário executável compilado
│   ├── Makefile                 # Makefile portátil (Linux e Windows MinGW)
│   └── CMakeLists.txt           # Build CMake multiplataforma
├── output/                      # Relatórios gerados (.txt)
├── run.sh                       # Script de execução e automação para Linux
├── run.cmd                      # Script de execução e automação para Windows
├── Makefile                     # Atalho de compilação na raiz
├── .agents/                     # Arquivos de apoio (Customizações Antigravity)
│   ├── rules/                   # Regras de projeto (.md)
│   └── skills/                  # Habilidades sob demanda (.md)
├── .github/                     # Arquivo de apoio (GitHub Copilot / VSCode)
│   └── copilot-instructions.md
└── .vscode/                     # Configurações do VSCode
    ├── tasks.json
    ├── launch.json
    └── settings.json
```

---

## 4. Comandos Essenciais

### Execução Automatizada (Scripts)
Os scripts geram automaticamente os relatórios na pasta `output/` (criada caso não exista):
```bash
# No Linux (lote ou arquivo específico - saídas geradas em output/)
./run.sh
./run.sh examples/exemplo_definicao.c3e

# No Windows (lote ou arquivo específico - saídas geradas em output\)
run.cmd
run.cmd examples\exemplo_definicao.c3e
```

### Compilação Manual
```bash
# Na raiz do workspace
make

# Ou dentro de cfg_engine
cd cfg_engine && make
```

### Execução Direta via CLI
```bash
make run

# Execução direta do binário
./cfg_engine/bin/cfg_engine examples/exemplo_definicao.c3e output/saida_definicao.txt
./cfg_engine/bin/cfg_engine examples/exemplo_quicksort_slides.c3e output/saida_quicksort.txt
```

---

## 5. Regras para Agentes Autônomos
1. **Preserve a Integridade de Documentação:** Não altere especificações já homologadas a menos que explicitamente solicitado pelo usuário.
2. **Separação Rígida:** Não polua o código-fonte de `cfg_engine` com menções a contexto acadêmico, notas de aula ou professores. Concentre essas contextualizações apenas na pasta `documentation` e nos arquivos de apoio.
3. **Qualidade e Comentários:** Todo código adicionado deve ser amplamente comentado e testado contra compilação limpa com `-Wall -Wextra -pedantic`.
