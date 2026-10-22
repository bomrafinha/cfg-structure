---
trigger: always_on
description: Regras e padrões técnicos de compiladores para a construção do analisador de CFG (C3E).
---

# Regras Técnicas: Analisador de Grafo de Fluxo de Controle (CFG)

## 1. Tratamento e Sintaxe de Código de Três Endereços (C3E)

O motor léxico e sintático deve aceitar com tolerância as variações comuns encontradas no material do Prof. Dorneles:

1. **Rótulos (*Labels*):**
   - Rótulos padrão de compilador: `LB000:`, `LB001:`, `L1:`, `L2:`.
   - Rótulos numerados puros: `22:`, `6:`, `27:` (muito comuns nos exemplos de sala de aula).
   - Rótulos formato GCC Gimple: `<bb 2>:`, `<bb 3>:`, `<D.1397>:`.
   - O rótulo pode vir em sua própria linha ou na mesma linha do comando subsequente.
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

## 3. Formatação da Saída

O arquivo de saída gerado deve seguir o formato estabelecido na especificação:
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

## 4. Diretrizes de Qualidade em C
- Não utilize variáveis globais desnecessárias. Agrupe o estado da análise em structs alocadas de forma controlada.
- Garanta que todo `malloc`/`calloc` tenha seu correspondente `free` ao finalizar.
- Preserve legibilidade máxima e compatibilidade com C99 / C11.
