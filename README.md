# CFG Structure Engine

Motor de identificação de blocos básicos e construção do **Grafo de Fluxo de Controle (CFG — Control Flow Graph)** a partir de arquivos de Código de Três Endereços (C3E / TAC).

Desenvolvido para a disciplina de **Compiladores** do **Prof. Dr. Ricardo Vargas Dorneles**, fundamentado no clássico **Livro do Dragão** (*Compilers: Principles, Techniques, and Tools* — Aho, Lam, Sethi, Ullman).

---

## 🚀 Início Rápido com Scripts Automatizados

O repositório disponibiliza scripts prontos para uso que verificam ferramentas, compilam se necessário e executam de forma transparente:

### No Linux:
```bash
# Execução em lote (processa todos os exemplos e salva relatórios em output/<nome>.txt)
./run.sh

# Execução de um arquivo específico (salva em output/<nome>.txt)
./run.sh examples/exemplo_definicao.c3e

# Execução com arquivo de saída personalizado
./run.sh examples/exemplo_definicao.c3e output/meu_resultado.txt
```

### No Windows (CMD, PowerShell ou duplo-clique):
```cmd
:: Execução em lote (processa todos os exemplos e salva em output\<nome>.txt)
run.cmd

:: Execução de um arquivo específico (salva em output\<nome>.txt)
run.cmd examples\exemplo_definicao.c3e

:: Execução com arquivo de saída personalizado
run.cmd examples\exemplo_definicao.c3e output\meu_resultado.txt
```

---

## 🛠️ Compilação Manual (Make)

```bash
make       # Compila o binário em cfg_engine/bin/cfg_engine
make run   # Executa com o caso de teste padrão
make clean # Limpa artefatos compilados
```

---

## 📁 Estrutura do Workspace

- **[documentation/](file:///home/rafael.rossa/Projetos/cfg-structure/documentation)**:
  - [definicao_original.md](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/definicao_original.md): Texto original da definição do projeto com formatação preservada.
  - [especificacao_trabalho_cfg.md](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/especificacao_trabalho_cfg.md): Especificação completa do projeto com requisitos, teoria e formato de saída.
  - [funcionamento_do_codigo.md](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/funcionamento_do_codigo.md): Explicação técnica minuciosa da arquitetura e funcionamento interno do código em C.
  - [relatorio_projeto.md](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/relatorio_projeto.md): Relatório formal de engenharia, algoritmos, complexidade e validação experimental.
  - [guia_ambiente_e_execucao.md](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/guia_ambiente_e_execucao.md): Passo a passo para configurar e rodar em Ubuntu/Debian, Fedora/RHEL e Windows 10+.
  - [ementa_e_notas_de_aula_compiladores.pdf](file:///home/rafael.rossa/Projetos/cfg-structure/documentation/ementa_e_notas_de_aula_compiladores.pdf): Notas de aula oficiais de referência.
- **[examples/](file:///home/rafael.rossa/Projetos/cfg-structure/examples)**: Casos de teste em C3E (exemplo da definição, quicksort dos slides, laços e condicionais).
- **[cfg_engine/](file:///home/rafael.rossa/Projetos/cfg-structure/cfg_engine)**:
  - `src/` e `include/`: Código-fonte em C padrão ISO C11 (lexer, parser, construtor de CFG, formatador de I/O).
  - `bin/`: Diretório do binário compilado.
  - `Makefile` e `CMakeLists.txt`: Automação de compilação multiplataforma.
- **[output/](file:///home/rafael.rossa/Projetos/cfg-structure/output)**: Diretório onde os relatórios gerados (`.txt`) são salvos automaticamente pelos scripts.
- **[run.sh](file:///home/rafael.rossa/Projetos/cfg-structure/run.sh)** e **[run.cmd](file:///home/rafael.rossa/Projetos/cfg-structure/run.cmd)**: Scripts de automação e execução para Linux e Windows.
- **Makefile**: Atalho de compilação na raiz do repositório.
- **Configurações de Agentes e IDEs**:
  - [AGENTS.md](file:///home/rafael.rossa/Projetos/cfg-structure/AGENTS.md): Guia mestre para Antigravity e agentes autônomos.
  - [.agents/rules/compiladores_cfg.md](file:///home/rafael.rossa/Projetos/cfg-structure/.agents/rules/compiladores_cfg.md): Regras de análise e sintaxe C3E.
  - [.agents/skills/cfg-analysis/SKILL.md](file:///home/rafael.rossa/Projetos/cfg-structure/.agents/skills/cfg-analysis/SKILL.md): Algoritmo de líderes e particionamento de blocos.
  - [.agents/skills/c-cross-platform/SKILL.md](file:///home/rafael.rossa/Projetos/cfg-structure/.agents/skills/c-cross-platform/SKILL.md): Práticas de portabilidade em C.
  - [.github/copilot-instructions.md](file:///home/rafael.rossa/Projetos/cfg-structure/.github/copilot-instructions.md): Instruções para GitHub Copilot e VSCode.
  - `.vscode/`: Arquivos `tasks.json`, `launch.json` e `settings.json` prontos para desenvolvimento e debug.