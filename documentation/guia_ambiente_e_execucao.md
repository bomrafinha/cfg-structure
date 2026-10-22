# Guia de Configuração de Ambiente e Execução

Este guia descreve como configurar as ferramentas necessárias, compilar e executar o analisador de Grafo de Fluxo de Controle (**CFG Engine**) em diferentes sistemas operacionais:
- **Linux Base Ubuntu/Debian**
- **Linux Base Fedora/RHEL**
- **Windows 10 ou superior**

O projeto é desenvolvido em **C puro (C99/C11)** e possui suporte a compilação via **Makefile** e **CMake**, garantindo total portabilidade sem dependências externas não-padronizadas (como `conio.h`).

---

## 1. Estrutura do Projeto

```text
cfg-structure/
├── documentation/               # Documentação técnica e especificações
│   ├── especificacao_trabalho_cfg.md
│   ├── ementa_e_notas_de_aula_compiladores.pdf
│   └── guia_ambiente_e_execucao.md
├── cfg_engine/                  # Código-fonte e binários do programa
│   ├── include/                 # Cabeçalhos (.h)
│   ├── src/                     # Implementação (.c)
│   ├── bin/                     # Executável gerado
│   ├── examples/                # Arquivos de teste (.c3e)
│   ├── Makefile                 # Automação de compilação POSIX / MinGW
│   └── CMakeLists.txt           # Build multiplataforma
├── .agents/                     # Configurações de agentes e regras (Antigravity)
│   ├── rules/
│   └── skills/
├── .github/                     # Instruções para GitHub Copilot / VSCode
│   └── copilot-instructions.md
└── .vscode/                     # Configurações para o VSCode
    ├── tasks.json
    ├── launch.json
    └── settings.json
```

---

## 2. Configuração de Ambiente

### 2.1 Linux — Base Ubuntu / Debian (e derivados: Pop!_OS, Linux Mint, Zorin)

Abra o terminal e instale os compiladores e ferramentas essenciais de desenvolvimento:

```bash
# Atualize a lista de pacotes
sudo apt update

# Instale o pacote build-essential (gcc, g++, make), cmake e gdb
sudo apt install -y build-essential gcc make cmake gdb
```

Para verificar se a instalação ocorreu com sucesso:
```bash
gcc --version
make --version
cmake --version
```

---

### 2.2 Linux — Base Fedora / RHEL (e derivados: Rocky Linux, AlmaLinux)

Abra o terminal e instale as ferramentas de compilação:

```bash
# Atualize os repositórios
sudo dnf check-update

# Instale o grupo de ferramentas de desenvolvimento e o CMake
sudo dnf groupinstall -y "Development Tools"
sudo dnf install -y gcc make cmake gdb
```

Para verificar se a instalação ocorreu com sucesso:
```bash
gcc --version
make --version
cmake --version
```

---

### 2.3 Windows 10 ou Superior

No Windows, existem duas maneiras recomendadas para compilar e executar o projeto:

#### Opção A: MSYS2 com MinGW-w64 (Recomendado para GCC nativo)
1. Baixe o instalador do MSYS2 em [msys2.org](https://www.msys2.org/) e execute a instalação padrão.
2. Abra o terminal **MSYS2 UCRT64** (ou MINGW64) e execute o comando:
   ```bash
   pacman -Syu
   pacman -S mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-make mingw-w64-ucrt-x86_64-cmake mingw-w64-ucrt-x86_64-gdb
   ```
3. Adicione o diretório de binários do MinGW à variável de ambiente `PATH` do Windows:
   - Exemplo: `C:\msys64\ucrt64\bin`
4. No Prompt de Comando (`cmd.exe`) ou PowerShell, verifique com:
   ```cmd
   gcc --version
   mingw32-make --version
   cmake --version
   ```

#### Opção B: Visual Studio 2022 (MSVC / CMake)
1. Instale o **Visual Studio Community** (versão 2019 ou 2022).
2. Durante a instalação, marque a carga de trabalho **Desenvolvimento para Desktop com C++** (inclui suporte nativo a CMake e compilador MSVC `cl.exe`).
3. Abra a pasta do projeto diretamente no Visual Studio ou no VSCode com a extensão *C/C++ Tools* e *CMake Tools*.

#### Opção C: WSL2 (Windows Subsystem for Linux)
Se preferir usar o ambiente Linux diretamente de dentro do Windows:
1. Abra o PowerShell como Administrador e execute:
   ```powershell
   wsl --install
   ```
2. Após reiniciar, acesse a distribuição (Ubuntu padrão) e siga o passo a passo da **Seção 2.1 (Ubuntu/Debian)**.

---

## 3. Como Compilar o Projeto

O projeto pode ser compilado de duas formas: usando **Make** ou **CMake**.

### 3.1 Compilação com Makefile (Mais Rápido e Direto)

Navegue até a pasta `cfg_engine`:
```bash
cd cfg_engine
```

#### No Linux (Ubuntu / Fedora):
```bash
# Compilar o executável
make

# Limpar arquivos de build
make clean
```
O executável binário será gerado em `cfg_engine/bin/cfg_engine`.

#### No Windows (com MinGW / MSYS2):
```cmd
mingw32-make
```
O executável binário será gerado em `cfg_engine/bin/cfg_engine.exe`.

---

### 3.2 Compilação com CMake (Padrão Multiplataforma / IDEs)

Navegue até a pasta `cfg_engine`:
```bash
cd cfg_engine
```

#### Comandos universais (Linux e Windows):
```bash
# Cria o diretório de build e configura o projeto
cmake -B build -S .

# Compila o projeto em modo Release (ou Debug)
cmake --build build --config Release
```
O executável estará localizado em:
- Linux: `cfg_engine/bin/cfg_engine` (ou `cfg_engine/build/cfg_engine`)
- Windows: `cfg_engine/bin/Release/cfg_engine.exe` (ou `cfg_engine/bin/cfg_engine.exe`)

---

## 4. Como Executar o Programa

O programa recebe como argumentos o caminho do arquivo de entrada com as instruções em C3E e o caminho do arquivo de saída onde o resultado do CFG será gravado.

### 4.1 Sintaxe de Execução

```bash
# Sintaxe geral
./bin/cfg_engine <caminho_arquivo_entrada.c3e> <caminho_arquivo_saida.txt>
```

### 4.2 Exemplos Práticos de Execução

#### No Linux:
```bash
cd cfg_engine

# Executar com o exemplo da definição do trabalho
./bin/cfg_engine examples/exemplo_definicao.c3e saida_definicao.txt

# Executar com o exemplo do algoritmo Quicksort (slides da aula)
./bin/cfg_engine examples/exemplo_quicksort_slides.c3e saida_quicksort.txt

# Conferir o resultado gerado
cat saida_definicao.txt
```

#### No Windows (PowerShell ou CMD):
```powershell
cd cfg_engine

# Executar com o exemplo da definição
.\bin\cfg_engine.exe .\examples\exemplo_definicao.c3e saida_definicao.txt

# Conferir o resultado
type saida_definicao.txt
```

---

## 5. Formato de Entrada e Saída

### Arquivo de Entrada (`.c3e`)
Contém instruções de código de três endereços, como desvios condicionais (`if`), incondicionais (`goto`), rótulos (`LB01:`, `<bb 2>:`) e atribuições de 1 e 2 operandos (`t0 = t0 + 1`).

### Arquivo de Saída
Estruturado de acordo com o padrão exigido:
```text
Bloco 2: succs { 4 3 }
Bloco 3: succs { 4 6 }

<bb 2>:
if a>0 goto bb4

<bb 3>:
t0 = t0 +1
goto bb4;

<bb 4>:
t1 = t0+1
```

---

## 6. Diagnóstico e Resolução de Problemas Comuns

1. **Problema com caracteres e quebras de linha (CRLF vs LF):**
   - O leitor léxico do projeto foi projetado para ignorar `\r` e tratar tanto quebras de linha Windows (`\r\n`) quanto Unix (`\n`), além de suportar arquivos em UTF-8 e Latin-1/ISO-8859-1.
2. **Erro `command not found: make` no Windows:**
   - Utilize `mingw32-make` ou adicione o MinGW ao `PATH`.
3. **Ausência da pasta `bin/`:**
   - O Makefile e o CMake criam a pasta `bin/` automaticamente antes de linkar o executável.
