---
name: c-cross-platform
description: Práticas, configurações de build e orientações para compilação multiplataforma em C puro (Linux Ubuntu/Fedora e Windows 10+).
---

# Habilidade: Compilação e Portabilidade Multiplataforma em C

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

---

## 2. Estrutura do Makefile Multiplataforma

O Makefile do projeto deve detectar automaticamente se está rodando em ambiente Linux ou Windows (MSYS2/MinGW):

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

SRCS = $(wildcard $(SRC_DIR)/*.c) main.c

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
   valgrind --leak-check=full ./bin/cfg_engine examples/exemplo_definicao.c3e saida.txt
   ```
2. **No Windows (via MinGW):**
   ```cmd
   mingw32-make clean
   mingw32-make
   bin\cfg_engine.exe examples\exemplo_definicao.c3e saida.txt
   ```
