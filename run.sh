#!/usr/bin/env bash
# ==============================================================================
# CFG Structure Engine - Script de Execução e Automação (Linux / Unix)
# ==============================================================================

set -e

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
CFG_DIR="$SCRIPT_DIR/cfg_engine"
BIN_DIR="$CFG_DIR/bin"
BIN_EXE="$BIN_DIR/cfg_engine"
EXAMPLES_DIR="$SCRIPT_DIR/examples"
OUTPUT_DIR="$SCRIPT_DIR/output"

pausar_se_necessario() {
    # Exibe pausa sem fechar a janela em caso de erro
    echo ""
    if [ -t 0 ]; then
        read -r -p "Pressione [Enter] para continuar..." _unused || true
    fi
}

# 1. Garantir que a pasta de saída (output) exista
if [ ! -d "$OUTPUT_DIR" ]; then
    mkdir -p "$OUTPUT_DIR"
fi

# 2. Verificar se o binário compilado existe
if [ ! -f "$BIN_EXE" ]; then
    echo "===================================================================="
    echo " Executavel nao encontrado em: $BIN_EXE"
    echo " Tentando compilar o projeto automaticamente..."
    echo "===================================================================="

    FALTA_FERRAMENTA=0
    if ! command -v gcc >/dev/null 2>&1; then
        echo "[ERRO] O compilador 'gcc' nao foi encontrado no sistema."
        FALTA_FERRAMENTA=1
    fi
    if ! command -v make >/dev/null 2>&1; then
        echo "[ERRO] A ferramenta 'make' nao foi encontrada no sistema."
        FALTA_FERRAMENTA=1
    fi

    if [ "$FALTA_FERRAMENTA" -eq 1 ]; then
        echo ""
        echo "Para instalar as ferramentas necessarias:"
        echo "  - Ubuntu/Debian: sudo apt update && sudo apt install -y build-essential gcc make"
        echo "  - Fedora/RHEL:   sudo dnf groupinstall -y 'Development Tools' && sudo dnf install -y gcc make"
        echo "Consulte a documentacao em: documentation/guia_ambiente_e_execucao.md"
        pausar_se_necessario
        exit 1
    fi

    echo "Compilando projeto em $CFG_DIR..."
    if ! make -C "$CFG_DIR"; then
        echo ""
        echo "[ERRO] A compilacao falhou com codigo de erro."
        pausar_se_necessario
        exit 1
    fi

    if [ ! -f "$BIN_EXE" ]; then
        echo ""
        echo "[ERRO] A compilacao terminou, mas o executavel nao foi gerado em: $BIN_EXE"
        pausar_se_necessario
        exit 1
    fi

    echo "Compilacao concluida com sucesso!"
    echo ""
fi

chmod +x "$BIN_EXE" 2>/dev/null || true

# 3. Execução do programa
if [ -n "$1" ]; then
    # Caso 1: Arquivo de entrada fornecido
    INPUT_FILE="$1"

    if [ ! -f "$INPUT_FILE" ]; then
        echo "[ERRO] Arquivo de entrada nao encontrado: $INPUT_FILE"
        pausar_se_necessario
        exit 1
    fi

    if [ -n "$2" ]; then
        OUTPUT_FILE="$2"
        mkdir -p "$(dirname "$OUTPUT_FILE")"
    else
        FILENAME="$(basename -- "$INPUT_FILE")"
        BASENAME="${FILENAME%.*}"
        OUTPUT_FILE="$OUTPUT_DIR/${BASENAME}.txt"
    fi

    echo "Processando: $INPUT_FILE -> $OUTPUT_FILE"
    "$BIN_EXE" "$INPUT_FILE" "$OUTPUT_FILE"
else
    # Caso 2: Nenhum arquivo informado -> processamento em lote em examples/
    echo "===================================================================="
    echo " Modo em lote: Nenhum arquivo de entrada informado."
    echo " Processando todos os arquivos de exemplo em: $EXAMPLES_DIR"
    echo " Destino dos relatorios: $OUTPUT_DIR"
    echo "===================================================================="

    TOTAL=0
    for F in "$EXAMPLES_DIR"/*; do
        [ -f "$F" ] || continue
        FILENAME="$(basename -- "$F")"
        BASENAME="${FILENAME%.*}"
        OUTPUT_FILE="$OUTPUT_DIR/${BASENAME}.txt"

        echo ""
        echo ">>> [$((TOTAL + 1))] Processando: $FILENAME -> output/$(basename "$OUTPUT_FILE")"
        "$BIN_EXE" "$F" "$OUTPUT_FILE"
        TOTAL=$((TOTAL + 1))
    done

    echo ""
    echo "===================================================================="
    echo " Processamento em lote concluido com sucesso ($TOTAL arquivos processados)."
    echo " Arquivos de saida gerados na pasta: $OUTPUT_DIR"
    echo "===================================================================="
fi
