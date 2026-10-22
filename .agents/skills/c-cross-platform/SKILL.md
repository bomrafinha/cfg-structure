---
name: c-cross-platform
description: Práticas, configurações de build e orientações para compilação multiplataforma em C puro (Linux Ubuntu/Fedora e Windows 10+).
---

# Habilidade: Compilação e Portabilidade Multiplataforma em C

> **Nota sobre Arquivos de Apoio:** Este documento é parte integrante dos **arquivos de apoio** do projeto (diretrizes, regras, habilidades e instruções de agentes). Quando o usuário se referir a "arquivos de apoio", está se referindo a este e aos demais arquivos em `.agents/`, `AGENTS.md` e `.github/`.
>
> **Diretriz de Código-Fonte:** O código-fonte em C (`cfg_engine/`) é software independente de engenharia. Não insira no código referências a professores, usuários, disciplinas, nomes de livros-texto, trabalhos de faculdade ou universidades. Mantenha comentários técnicos abundantes e foco estrito no algoritmo.

Esta habilidade orienta como garantir que o código em C seja 100% portável entre distribuições Linux (Ubuntu, Fedora) e Windows (MinGW-w64, MSVC).

---

## 1. Princípios de Portabilidade em C

1. **Utilize Apenas Cabeçalhos Padrão ISO C:**
   - Permitidos: `<stdio.h>`, `<stdlib.h>`, `<string.h>`, `<stdbool.h>`, `<ctype.h>`, `<stdint.h>`, `<errno.h>`.
   - **Estritamente proibidos:** `<conio.h>`, `<windows.h>` (quando desnecessário), `<unistd.h>` (a menos que protegido com `#ifdef`).
2. **Tratamento de Quebras de Linha (CRLF vs LF):**
   - No Windows, arquivos texto frequentemente usam `\r\n` (CRLF), enquanto no Linux usam `\n` (LF).
   - Ao ler arquivos com `fgets` ou `fgetc`, sempre remova ou ignore o caractere `\r`:
     ```c
     void normaliza_linha(char *linha) {
         size_t len = strlen(linha);
         while (len > 0 && (linha[len - 1] == '\n' || linha[len - 1] == '\r')) {
             linha[--len] = '\0';
         }
     }
     ```
3. **Caminhos de Arquivo:**
   - Evite barras invertidas `\\` hardcoded.
   - O caractere `/` é aceito universalmente por APIs de runtime C tanto em Linux quanto no Windows moderno.
4. **Flags de Compilação Recomendadas:**
   - Padrão: `-std=c11 -Wall -Wextra -pedantic`
   - Debug: `-g3 -DDEBUG -fsanitize=address,undefined` (no GCC/Clang Linux).
5. **Comentários de Código Extensos:**
   - Todo arquivo e função deve conter comentários explicativos estruturados no padrão Doxygen, explicitando precondições, complexidade e funcionamento dos algoritmos.

---

## 2. Estrutura do Makefile Multiplataforma

O Makefile do projeto detecta automaticamente se está rodando em ambiente Linux ou Windows (MSYS2/MinGW):

```makefile
CC ?= gcc
CFLAGS = -std=c11 -Wall -Wextra -pedantic -Iinclude
SRC_DIR = src
INC_DIR = include
BIN_DIR = bin
TARGET = $(BIN_DIR)/cfg_engine

# Detecta Windows
ifeq ($(OS),Windows_NT)
    TARGET := $(TARGET).exe
    MKDIR = if not exist $(BIN_DIR) mkdir $(BIN_DIR)
    RM = del /Q /F
else
    MKDIR = mkdir -p $(BIN_DIR)
    RM = rm -rf
endif

SRCS = $(wildcard $(SRC_DIR)/*.c)

all: $(TARGET)

$(TARGET): $(SRCS)
	@$(MKDIR)
	$(CC) $(CFLAGS) $(SRCS) -o $(TARGET)

clean:
	$(RM) $(TARGET)
```

---

## 3. Validação Cruzada

1. **No Linux:**
   ```bash
   make clean && make
   valgrind --leak-check=full ./cfg_engine/bin/cfg_engine examples/exemplo_definicao.c3e output/saida.txt
   ```
2. **No Windows (via MinGW):**
   ```cmd
   make clean
   make
   cfg_engine\bin\cfg_engine.exe examples\exemplo_definicao.c3e output\saida.txt
   ```

---

## 4. Scripts de Automação Multiplataforma (`run.sh` e `run.cmd`)

Na raiz do repositório, encontram-se os scripts de orquestração de execução:
- `run.sh` (Bash para Linux):
  - Verifica se o diretório de destino `output/` existe; se não existir, cria-o automaticamente (`mkdir -p output`).
  - Verifica se o binário `cfg_engine/bin/cfg_engine` existe; se não, verifica `gcc` e `make` e compila automaticamente.
  - Caso falte compilador ou a compilação falhe, exibe mensagem explicativa e pausa a execução sem fechar o terminal.
  - Sem argumentos: executa em lote todos os arquivos de `examples/`, gerando relatórios em `output/<nome>.txt`.
  - Com 1 argumento: executa no arquivo indicado e salva em `output/<nome>.txt`.
  - Com 2 argumentos: executa no arquivo de entrada e salva no caminho de saída customizado.
- `run.cmd` (Batch para Windows):
  - Idêntico comportamento ao `run.sh`, adaptado para ambientes Windows (CMD/PowerShell ou duplo-clique), garantindo a criação de `output\` e saída de relatórios nessa pasta.
  - Emite `pause` interativo em caso de falha para garantir que a janela não feche subitamente.
