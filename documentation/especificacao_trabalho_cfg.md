# TDE 2 — Identificação da Estrutura do Grafo de Fluxo de Controle (CFG)

> **Disciplina:** Compiladores  
> **Professor:** Dr. Ricardo Vargas Dorneles  
> **Prazo de Envio:** 28/10/2026 às 23:30  
> **Pontuação:** 10,0 pontos  
> **Formato:** Individual ou em duplas  
> **Linguagem Oficial do Projeto:** C (padrão ISO C99 / C11, compatível com Linux e Windows)

---

## 1. Descrição Geral do Trabalho

Desenvolver um programa na linguagem **C** que identifique, a partir de um arquivo-fonte contendo **Código de Três Endereços (C3E / TAC)**, os **blocos básicos** e a estrutura do **Grafo de Fluxo de Controle (CFG — Control Flow Graph)**.

O programa deve processar o código intermediário e gerar um arquivo de saída listando:
1. Para cada bloco básico identificado, a lista de seus **blocos sucessores** (`succs`).
2. Os comandos de três endereços que compõem cada bloco básico sob seus respectivos rótulos/identificadores (`<bb N>`).

---

## 2. Requisitos de Reconhecimento Sintático (C3E)

O analisador deve ser capaz de reconhecer os seguintes tipos de instruções de 3 endereços:

1. **Rótulos (*Labels*):**
   - Identificadores de ponto de desvio ou bloco, tais como: `LB001:`, `<bb 2>:`, `L1:`, `bb4:`, `22:`, etc.
2. **Comandos de Desvio Condicional:**
   - Saltos dependentes de condição relacional, por exemplo:
     - `if a > 0 goto bb4`
     - `if (i <= 0) goto <bb 4>; else goto <bb 3>;`
     - `if T3 < v goto 6`
     - `if a == b goto LB01`
3. **Comandos de Desvio Incondicional:**
   - Saltos diretos para um rótulo, por exemplo:
     - `goto bb4;`
     - `goto LB000`
     - `goto 6`
4. **Comandos de Atribuição de 1 Operando (Cópia / Unário):**
   - Atribuições diretas ou com operador unário:
     - `t1 = t0`
     - `x = -y`
     - `a = 5`
     - `a := x`
5. **Comandos de Atribuição de 2 Operandos (Operações Binárias):**
   - Atribuições aritméticas ou lógicas com dois operandos:
     - `t0 = t0 + 1`
     - `T1 = n * 4`
     - `T3 = a[T2]`
     - `a[T2] = T4`
     - `T5 = T2 - T4`

---

## 3. Fundamentação Teórica (Livro do Dragão e Notas de Aula)

A partição de instruções em blocos básicos segue o algoritmo clássico do **Livro do Dragão** (*Compilers: Principles, Techniques, and Tools* — Aho, Lam, Sethi & Ullman), também detalhado nas notas de aula do Prof. Dorneles:

### 3.1 Algoritmo de Identificação de Líderes
1. O **primeiro comando** de três endereços é um líder.
2. Qualquer comando que seja o **alvo de um desvio condicional ou incondicional** (destino de um `goto` ou `if ... goto`) é um líder.
3. Qualquer comando que **segue imediatamente um desvio condicional ou incondicional** é um líder.

### 3.2 Construção dos Blocos Básicos
- O bloco básico correspondente a um líder consiste no líder e em todos os comandos subsequentes até, mas não incluindo, o próximo líder ou o fim do programa.

### 3.3 Construção do Grafo (Arestas de Sucessão — `succs`)
Existe uma aresta direcionada do bloco $B_i$ para o bloco $B_j$ ($B_j \in \text{succs}(B_i)$) se:
- A última instrução de $B_i$ for um `goto L` e $L$ for o início de $B_j$.
- A última instrução de $B_i$ for um desvio condicional `if (cond) goto L1 [else goto L2]`, onde $B_j$ é o alvo $L_1$ ou $L_2$ (ou o bloco imediatamente subsequente por *fallthrough*).
- $B_i$ não termina com um salto incondicional e a execução segue naturalmente (*fallthrough*) para o bloco subsequente imediato $B_j$.

---

## 4. Formato de Saída Sugerido

A saída deve ser gravada em arquivo texto. O padrão solicitado é inspirado na saída das etapas de otimização do GCC (como no passo `teste.c.011t.cfg` visto em aula):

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

*(Pequenas variações no formato da saída são aceitas, desde que a lista de sucessores e os comandos de cada bloco fiquem claros e corretos).*

---

## 5. Requisitos Não Funcionais e de Entrega

- **Linguagem:** C (compilável via `gcc` ou `clang`).
- **Portabilidade:** Deve compilar e executar nativamente tanto em **Linux** (Ubuntu e Fedora) quanto em **Windows 10 ou superior**.
- **Interface de Execução:** Receber caminhos de arquivo via linha de comando:
  ```bash
  ./cfg_engine <arquivo_c3e_entrada> <arquivo_saida>
  ```
- **Robustez:** Tratamento adequado de erros de abertura de arquivo, linhas em branco, comentários e variações de espaçamento/terminadores de linha (CRLF e LF).
