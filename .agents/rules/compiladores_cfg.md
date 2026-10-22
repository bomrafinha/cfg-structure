---
trigger: always_on
description: Regras e padrões técnicos para a construção do analisador de CFG (C3E).
---

# Regras Técnicas: Analisador de Grafo de Fluxo de Controle (CFG)

## 0. Diretrizes Gerais e "Arquivos de Apoio"

1. **Definição de "Arquivos de Apoio":**
   - Quando o usuário ou a documentação utilizar o termo **"arquivos de apoio"**, ele se refere especificamente a este conjunto de arquivos de diretrizes, regras, habilidades e instruções de agentes (`AGENTS.md`, `.agents/rules/*`, `.agents/skills/*`, `.github/copilot-instructions.md`, etc.).
2. **Desacoplamento do Código-Fonte:**
   - O código-fonte em C (`cfg_engine/`) é um software profissional de engenharia independente.
   - **É estritamente proibido** incluir nos fontes (`.c` e `.h`), comentários, identificadores, banners de saída no terminal ou mensagens de log referências ao professor, ao usuário, ao curso/disciplina, ao livro-texto ("Livro do Dragão"), a se tratar de "trabalho de faculdade" / "TDE" ou a universidades.
3. **Qualidade e Extensão dos Comentários de Código:**
   - Todo o código fonte em C deve ser profusamente documentado, com cabeçalhos de arquivo Doxygen, especificações de parâmetros/retornos de funções, invariantes e explicação passo a passo dos branches e algoritmos.

---

## 1. Tratamento e Sintaxe de Código de Três Endereços (C3E)

O motor léxico e sintático deve aceitar com tolerância as variações comuns de representação intermediária:

1. **Rótulos (*Labels*):**
   - Rótulos padrão de compilador: `LB000:`, `LB001:`, `L1:`, `L2:`.
   - Rótulos numerados puros: `22:`, `6:`, `27:`.
   - Rótulos formato GCC Gimple: `<bb 2>:`, `<bb 3>:`, `<D.1397>:`.
   - O rótulo pode vir em sua própria linha (rótulo isolado) ou na mesma linha do comando subsequente.
2. **Desvios Incondicionais (*Unconditional Jumps*):**
   - Sintaxe: `goto <rotulo>[;]`
   - Exemplos: `goto bb4;`, `goto LB000`, `goto 6`, `goto <bb 4>;`
3. **Desvios Condicionais (*Conditional Jumps*):**
   - Sintaxe padrão: `if <op1> <oprel> <op2> goto <rotulo>[;]`
   - Sintaxe com parênteses: `if (<op1> <oprel> <op2>) goto <rotulo>[;]`
   - Sintaxe com else explícito: `if (<cond>) goto <rotulo1>; else goto <rotulo2>;`
   - Operadores relacionais válidos: `>`, `<`, `>=`, `<=`, `==` (ou `=`), `!=` (ou `<>`).
4. **Atribuições (*Assignments*):**
   - Atribuição simples / cópia: `var = op` ou `var := op`
   - Atribuição binária: `var = op1 [+, -, *, /, %, &, |, ^] op2` ou com `:=`
   - Acesso e escrita em vetores: `T3 = a[T2]`, `a[T2] = T4`
   - Operador unário: `T1 = -op`

---

## 2. Algoritmo de Identificação de Líderes e Blocos Básicos

1. **Vetor de Instruções Linear:**
   - Faça o parsing do arquivo de entrada gerando uma lista sequencial de instruções numeradas de $0$ a $N-1$.
   - Associe a cada instrução seus rótulos precedentes.
2. **Determinação de Líderes:**
   - Marque a instrução $0$ como líder.
   - Para cada instrução de salto (condicional ou incondicional):
     - Encontre a instrução alvo do salto e marque-a como líder.
     - Se houver uma instrução imediatamente seguinte ao salto (índice $i + 1 < N$), marque-a como líder.
3. **Agrupamento dos Blocos Básicos:**
   - Cada instrução marcada como líder inicia um novo bloco básico.
   - O bloco básico agrega todas as instruções seguintes até a instrução imediatamente anterior ao próximo líder (ou fim da lista).
   - Atribua um identificador sequencial amigável a cada bloco (ex: `Bloco 1`, `Bloco 2`, ou numeração `<bb N>` conforme o rótulo original quando aplicável).
4. **Cálculo dos Sucessores (`succs`):**
   - Para cada bloco básico $B$:
     - Obtenha a última instrução de $B$:
       - Se for `goto L`: Adicione o bloco cujo líder corresponde ao rótulo $L$ aos sucessores de $B$.
       - Se for `if cond goto L`: Adicione o bloco de $L$ e também o bloco seguinte na ordem sequencial (salto não tomado / *fallthrough*).
       - Se for `if cond goto L1 else goto L2`: Adicione o bloco de $L_1$ e o bloco de $L_2$.
       - Se não for instrução de salto (ex: atribuição final de bloco que precede outro bloco): Adicione o bloco seguinte na ordem sequencial como sucessor (*fallthrough*).
       - Se for a última instrução do programa e não há salto: sem sucessores.

---

## 3. Formatação da Saída

O arquivo de saída gerado deve seguir o formato padronizado:
```text
Bloco 2: succs { 4 3 }
Bloco 3: succs { 4 }
Bloco 4: succs { }

<bb 2>:
if a>0 goto bb4

<bb 3>:
t0 = t0 +1
goto bb4;

<bb 4>:
t1 = t0+1
```

---

## 4. Diretrizes de Qualidade em C
- Não utilize variáveis globais desnecessárias. Agrupe o estado da análise em structs alocadas de forma controlada (`GrafoCFG`).
- Garanta que todo `malloc`/`calloc` tenha seu correspondente `free` ao finalizar (`cfg_liberar()`).
- Preserve legibilidade máxima, ausência de warnings (`-Wall -Wextra -pedantic`) e compatibilidade estrita com C99 / C11.
