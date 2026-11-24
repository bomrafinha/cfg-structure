@echo off
setlocal enabledelayedexpansion

:: ==============================================================================
:: CFG Structure Engine - Script de Execucao e Automacao (Windows)
:: ==============================================================================

set "SCRIPT_DIR=%~dp0"
set "CFG_DIR=%SCRIPT_DIR%cfg_engine"
set "BIN_DIR=%CFG_DIR%\bin"
set "BIN_EXE=%BIN_DIR%\cfg_engine.exe"
set "EXAMPLES_DIR=%SCRIPT_DIR%examples"
set "OUTPUT_DIR=%SCRIPT_DIR%output"

:: 1. Garantir que a pasta de saida (output) exista
if not exist "%OUTPUT_DIR%" mkdir "%OUTPUT_DIR%"

:: 2. Verificar se o binario compilado existe
if not exist "%BIN_EXE%" (
    echo ====================================================================
    echo  Executavel nao encontrado em: %BIN_EXE%
    echo  Tentando compilar o projeto automaticamente...
    echo ====================================================================

    :: Verificar ferramentas de compilacao no PATH
    set "HAS_GCC=0"
    set "MAKE_CMD="

    where gcc >nul 2>nul
    if !errorlevel! equ 0 set "HAS_GCC=1"

    where mingw32-make >nul 2>nul
    if !errorlevel! equ 0 (
        set "MAKE_CMD=mingw32-make"
    ) else (
        where make >nul 2>nul
        if !errorlevel! equ 0 (
            make --version 2>nul | findstr /I "GNU" >nul
            if !errorlevel! equ 0 set "MAKE_CMD=make"
        )
    )

    if "!HAS_GCC!"=="0" (
        echo.
        echo [ERRO] O compilador 'gcc' nao foi encontrado no PATH do sistema.
        echo Para executar e compilar o projeto no Windows, instale o MinGW-w64 ou MSYS2.
        echo Consulte o guia em: documentation\guia_ambiente_e_execucao.md
        echo.
        pause
        exit /b 1
    )

    if not exist "%BIN_DIR%" mkdir "%BIN_DIR%"

    if defined MAKE_CMD (
        echo Executando !MAKE_CMD! em %CFG_DIR%...
        pushd "%CFG_DIR%"
        !MAKE_CMD!
        set "BUILD_STATUS=!errorlevel!"
        popd
        if !BUILD_STATUS! neq 0 (
            echo.
            echo [ERRO] A compilacao via !MAKE_CMD! falhou com codigo de erro !BUILD_STATUS!.
            pause
            exit /b 1
        )
    ) else (
        echo Compilador gcc encontrado, compilando fontes diretamente...
        gcc -std=c11 -Wall -Wextra -pedantic -O2 -static -I"%CFG_DIR%\include" "%CFG_DIR%\src\*.c" -o "%BIN_EXE%"
        if !errorlevel! neq 0 (
            echo.
            echo [ERRO] A compilacao direta via gcc falhou.
            pause
            exit /b 1
        )
    )

    if not exist "%BIN_EXE%" (
        echo.
        echo [ERRO] A compilacao finalizou mas o executavel nao foi encontrado em: %BIN_EXE%
        pause
        exit /b 1
    )

    echo Compilacao concluida com sucesso!
    echo.
)

:: 3. Execucao do programa
if not "%~1"=="" (
    :: Caso 1: Arquivo de entrada fornecido
    set "INPUT_FILE=%~1"
    if not exist "!INPUT_FILE!" (
        echo [ERRO] Arquivo de entrada nao encontrado: !INPUT_FILE!
        pause
        exit /b 1
    )

    if not "%~2"=="" (
        set "OUTPUT_FILE=%~2"
    ) else (
        set "OUTPUT_FILE=%OUTPUT_DIR%\%~n1.txt"
    )

    echo Processando: !INPUT_FILE! -^> !OUTPUT_FILE!
    "%BIN_EXE%" "!INPUT_FILE!" "!OUTPUT_FILE!"
) else (
    :: Caso 2: Nenhum arquivo fornecido -> processamento em lote em examples\
    echo ====================================================================
    echo  Modo em lote: Nenhum arquivo de entrada informado.
    echo  Processando todos os arquivos de exemplo em: %EXAMPLES_DIR%
    echo  Destino dos relatorios: %OUTPUT_DIR%
    echo ====================================================================

    set "TOTAL=0"
    for %%F in ("%EXAMPLES_DIR%\*") do (
        set "IN_F=%%~fF"
        set "OUT_F=%OUTPUT_DIR%\%%~nF.txt"
        set /a TOTAL+=1
        echo.
        echo ^>^>^> [!TOTAL!] Processando: %%~nxF -^> output\%%~nF.txt
        "%BIN_EXE%" "!IN_F!" "!OUT_F!"
    )

    echo.
    echo ====================================================================
    echo  Processamento em lote concluido com sucesso ^(!TOTAL! arquivos^).
    echo  Arquivos de saida gerados na pasta: %OUTPUT_DIR%
    echo ====================================================================
)
