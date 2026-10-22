# Instruções para GitHub Copilot & VSCode AI Agents

## Visão Geral do Projeto
Você está trabalhando no repositório **CFG Structure Engine** (`cfg-structure`), um compilador/analisador sintático desenvolvido em **C puro (C99/C11)** para a disciplina de **Compiladores** ministrada pelo **Prof. Dr. Ricardo Vargas Dorneles**.

O objetivo central é ler arquivos contendo **Código de Três Endereços (C3E / TAC)**, particionar as instruções em **Blocos Básicos** e gerar o **Grafo de Fluxo de Controle (CFG)**, listando para cada bloco seus comandos e seus blocos sucessores (`succs`).

## Princípios de Projeto e Referências
1. **Bibliografia Oficial:** *Compilers: Principles, Techniques, and Tools* (Aho, Lam, Sethi, Ullman — "Livro do Dragão"), especialmente os algoritmos de identificação de líderes e particionamento de blocos básicos.
2. **Estilo do Professor:**
   - Funções em português/inglês descritivas: `le_token`, `le_char`, `marca_pos`, `restaura`, `lider`, `bloco`, `succs`.
   - Nomes de tokens com prefixo `TK_` (ex: `TK_id`, `TK_Const_Int`, `TK_if`, `TK_goto`, `TK_Atrib`).
   - Não utilizar bibliotecas legadas não-portáveis (como `<conio.h>` ou `system("pause")`).
3. **Portabilidade:**
   - O código deve compilar sem avisos e executar de forma idêntica em **Linux (Ubuntu, Fedora)** e **Windows 10 ou superior**.
   - Trate finais de linha CRLF (`\r\n`) e LF (`\n`).
   - Evite caminhos absolutos com barras invertidas no código C.

## Estrutura dos Módulos em C (`cfg_engine/`)
- `include/lexer.h` e `src/lexer.c`: Tokenização e varredura de C3E.
- `include/parser.h` e `src/parser.c`: Reconhecimento de instruções (labels, saltos, atribuições de 1 e 2 operandos).
- `include/cfg.h` e `src/cfg.c`: Identificação de líderes, particionamento de blocos básicos e cálculo de arestas de sucessores (`succs`).
- `include/io_formatter.h` e `src/io_formatter.c`: Formatação e gravação do relatório de saída em arquivo.
- `src/main.c`: Ponto de entrada CLI que processa `argv[1]` (arquivo de entrada) e `argv[2]` (arquivo de saída).

## Comandos de Build e Execução
```bash
cd cfg_engine
make
./bin/cfg_engine examples/exemplo_definicao.c3e saida.txt
```
