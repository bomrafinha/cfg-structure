---
name: cfg-analysis
description: Guia e procedimentos técnicos para analisar código de 3 endereços (C3E), identificar líderes, particionar blocos básicos e construir o Grafo de Fluxo de Controle (CFG).
---

# Habilidade: Análise de Código de Três Endereços e Construção de CFG

> **Nota sobre Arquivos de Apoio:** Este documento é parte integrante dos **arquivos de apoio** do projeto (diretrizes, regras, habilidades e instruções de agentes). Quando o usuário se referir a "arquivos de apoio", está se referindo a este e aos demais arquivos em `.agents/`, `AGENTS.md` e `.github/`.
>
> **Diretriz de Código-Fonte:** O código-fonte em C (`cfg_engine/`) é software independente de engenharia. Não insira no código referências a professores, usuários, disciplinas, nomes de livros-texto, trabalhos de faculdade ou universidades. Mantenha comentários técnicos abundantes e foco estrito no algoritmo.

Esta habilidade fornece instruções passo a passo para implementar, debugar e validar o processo de identificação de blocos básicos e montagem da estrutura de Grafo de Fluxo de Controle (CFG).

---

## 1. Pipeline de Execução do Analisador

A análise do código de três endereços deve ser estruturada no seguinte fluxo sequencial:

```text
Arquivo de Entrada (.c3e)
        │
        ▼
1. Leitura e Normalização (remover comentários, tratar \r\n, aparar espaços)
        │
        ▼
2. Análise Sintática de Instruções (classificação em rótulo, salto condicional/incondicional, atribuição)
        │
        ▼
3. Mapeamento de Rótulos para Índices de Instruções
        │
        ▼
4. Aplicação do Algoritmo de Líderes (3 Regras Canônicas)
        │
        ▼
5. Particionamento em Blocos Básicos (<bb 1>, <bb 2>, ...)
        │
        ▼
6. Construção das Arestas do Grafo (Cálculo de 'succs' para cada bloco)
        │
        ▼
7. Emissão do Arquivo de Saída Formatado
```

---

## 2. Passo a Passo do Algoritmo de Identificação de Líderes

Dado um vetor de instruções $I = [i_0, i_1, \dots, i_{N-1}]$:

1. **Passo 1 (Primeira Instrução):**
   - Marcar $i_0$ como líder: `eh_lider[0] = true`.

2. **Passo 2 (Alvos de Desvios):**
   - Para cada instrução $i_k$:
     - Se $i_k$ for `goto L`:
       - Encontrar o índice $target$ da instrução apontada pelo rótulo $L$.
       - Marcar: `eh_lider[target] = true`.
     - Se $i_k$ for `if <cond> goto L [else goto L2]`:
       - Encontrar o índice $target_1$ para o rótulo $L$.
       - Marcar: `eh_lider[target_1] = true`.
       - Se houver `else goto L2`, marcar também `eh_lider[target_2] = true`.

3. **Passo 3 (Instruções Subsequentes a Desvios):**
   - Para cada instrução $i_k$:
     - Se $i_k$ for um desvio (condicional ou incondicional) e $k + 1 < N$:
       - Marcar: `eh_lider[k + 1] = true`.

---

## 3. Passo a Passo da Partição em Blocos Básicos

1. Crie uma lista vazia de blocos básicos: `lista_blocos`.
2. Para cada índice $k$ de $0$ a $N-1$:
   - Se `eh_lider[k] == true`:
     - Finalize o bloco anterior (se houver).
     - Inicie um novo bloco $B_{novo}$.
     - Defina o ID do bloco e adicione $i_k$ como primeira instrução do bloco.
   - Caso contrário:
     - Adicione $i_k$ ao bloco atualmente aberto.
3. Finalize o último bloco.

---

## 4. Cálculo de Sucessores (`succs`)

Para cada bloco básico $B_m$ com última instrução $u$:

1. **Caso Desvio Incondicional (`goto L`):**
   - Localize o bloco básico $B_{alvo}$ que contém a instrução marcada pelo rótulo $L$.
   - Adicione $B_{alvo}$ à lista `succs` de $B_m$.
2. **Caso Desvio Condicional (`if <cond> goto L`):**
   - Localize o bloco básico $B_{alvo}$ do rótulo $L$.
   - Adicione $B_{alvo}$ à lista `succs` de $B_m$.
   - Se não houver `else` explícito e existir um bloco imediatamente seguinte $B_{m+1}$:
     - Adicione $B_{m+1}$ à lista `succs` de $B_m$ (*fallthrough* quando condição é falsa).
   - Se houver `else goto L2`:
     - Localize $B_{alvo2}$ do rótulo $L_2$ e adicione à lista `succs`.
3. **Caso Comando Normal (Sem Salto):**
   - Se existir um bloco seguinte $B_{m+1}$:
     - Adicione $B_{m+1}$ à lista `succs` de $B_m$ (*fallthrough*).
   - Se $B_m$ for o último bloco do programa, a lista `succs` permanece vazia.

---

## 5. Tratamento de Casos Especiais

- **Rótulos sem comandos subsequentes imediatos:** Se um rótulo vier sozinho em uma linha, ele deve ser associado ao próximo comando válido da sequência.
- **Rótulos repetidos ou múltiplos para o mesmo comando:** Mapear todos os nomes de rótulo para o mesmo índice de instrução.
- **Desvios para trás (Loops):** Comuns em laços de repetição. O algoritmo trata naturalmente desvios para instruções com índice menor que $k$, criando arestas de retorno (ciclos) no grafo.
- **Blocos inacessíveis (Código Morto):** O grafo de fluxo ainda pode conter blocos que não possuem predecessores exceto a entrada. Eles devem ser listados e seus sucessores devidamente identificados.
