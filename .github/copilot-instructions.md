# Instruções para GitHub Copilot & VSCode AI Agents

> **Definição de "Arquivos de Apoio":**
> Quando o usuário ou a documentação fizer referência a **"arquivos de apoio"**, está se referindo especificamente ao conjunto de arquivos de diretrizes, regras, habilidades e instruções de agentes (tais como `AGENTS.md`, `.agents/rules/*`, `.agents/skills/*`, `.github/copilot-instructions.md` e congêneres).
>
> **Diretriz de Código-Fonte:**
> O código-fonte em C (`cfg_engine/`) deve ser tratado estritamente como um projeto de software profissional normal e independente. **É expressamente PROIBIDO** inserir nos comentários de código, banners de saída ou strings referências ao professor, ao usuário, à disciplina acadêmica, a livros-texto específicos ("Livro do Dragão"), a "trabalho de faculdade" / "TDE" ou a universidades. O código deve ter aspecto estritamente industrial e profissional de engenharia de software, com comentários técnicos extensos e precisos.

---

## 1. Visão Geral do Projeto
Você está trabalhando no repositório **CFG Structure Engine** (`cfg-structure`), um motor de análise estática desenvolvido em **C puro (C99/C11)**.

O objetivo central é processar arquivos contendo **Código de Três Endereços (C3E / TAC)**, particionar as instruções em **Blocos Básicos** e gerar o **Grafo de Fluxo de Controle (CFG)**, listando para cada bloco seus comandos e seus blocos sucessores (`succs`).

---

## 2. Princípios de Projeto e Algoritmos

1. **Algoritmo Clássico de Líderes:**
   - **Regra 1:** Primeira instrução do programa é líder.
   - **Regra 2:** Alvo de qualquer desvio (condicional ou incondicional) é líder.
   - **Regra 3:** Comando imediatamente após qualquer desvio é líder.
2. **Formação de Blocos e Sucessores:**
   - Cada líder inicia um bloco que vai até antes do próximo líder.
   - Desvios incondicionais (`goto L`) geram aresta única para o bloco de $L$.
   - Desvios condicionais (`if cond goto L`) geram aresta para $L$ e para o bloco seguinte por *fallthrough*.
   - Desvios com `else` (`if cond goto L1 else goto L2`) geram arestas para $L_1$ e $L_2$.
   - Comandos normais sequenciais transferem fluxo por *fallthrough* para o bloco seguinte.
3. **Padrões de Nomenclatura em C:**
   - Prefixos `TK_` para tokens (`TK_ID`, `TK_CONST_INT`, `TK_IF`, `TK_GOTO`, `TK_ATRIB`).
   - Funções descritivas em português/inglês no lexer e parser.
   - Não utilizar bibliotecas legadas não portáveis (como `<conio.h>` ou `system("pause")`).
4. **Portabilidade Multiplataforma:**
   - Deve compilar com zero avisos (`-Wall -Wextra -pedantic`) em **Linux (Ubuntu, Fedora)** e **Windows 10 ou superior**.
   - Trate finais de linha CRLF (`\r\n`) e LF (`\n`).
   - Evite caminhos absolutos com barras invertidas.
5. **Documentação Extensa de Código:**
   - Todo arquivo `.c` e `.h` deve conter cabeçalhos em padrão Doxygen e comentários explicativos para cada rotina, branch e estrutura de dados.

---

## 3. Estrutura dos Módulos em C (`cfg_engine/`)
- `include/common.h`: Definições globais, estruturas `GrafoCFG`, `BlocoBasico`, `InstrucaoC3E` e utilitários.
- `include/lexer.h` e `src/lexer.c`: Tokenização, máquina de estados e varredura de C3E.
- `include/parser.h` e `src/parser.c`: Reconhecimento de instruções (labels, saltos, atribuições de 1 e 2 operandos).
- `include/cfg.h` e `src/cfg.c`: Identificação de líderes, particionamento de blocos básicos e cálculo de sucessores (`succs`).
- `include/io_formatter.h` e `src/io_formatter.c`: Formatação e gravação do relatório de saída em arquivo.
- `src/main.c`: Ponto de entrada CLI que processa `argv[1]` (arquivo de entrada) e `argv[2]` (arquivo de saída).

---

## 4. Comandos de Build e Execução
```bash
# Execução automatizada (compila se necessário e salva relatórios na pasta output/)
./run.sh                                      # Linux (em lote -> output/*.txt)
./run.sh examples/exemplo_definicao.c3e       # Linux (arquivo específico -> output/exemplo_definicao.txt)
run.cmd                                       # Windows (em lote -> output\*.txt)
run.cmd examples\exemplo_definicao.c3e        # Windows (arquivo específico -> output\exemplo_definicao.txt)

# Compilação manual via Make
make
make run

# Execução direta via CLI
./cfg_engine/bin/cfg_engine examples/exemplo_definicao.c3e output/saida.txt
```
