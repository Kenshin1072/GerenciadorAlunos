## 🎓 Gerenciador de Alunos em C (Análise de Algoritmos e Estruturas de Dados)

[![Linguagem](https://img.shields.io/badge/Linguagem-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))
[![Status](https://img.shields.io/badge/Status-Completo-green)](https://github.com/SeuUserDoGitHub/NomeDoSeuRepositorio)

Este projeto é uma aplicação de console em **C puro** para gerenciamento de dados de alunos. Foi desenvolvido com foco na implementação de **Estruturas de Dados** fundamentais (Vetores Dinâmicos) e na **Análise de Algoritmos** de busca e ordenação, incluindo a comparação de desempenho (tempo e métricas).

---

## ⚙️ Destaques Técnicos

O valor central deste projeto reside na sua profundidade técnica, demonstrando os seguintes conceitos de **Ciência da Computação**:

### 1. Estruturas de Dados
* **Vetor Dinâmico (`struct Alunos`):** Implementação *do zero* de um Array Dinâmico. O código gerencia explicitamente a memória para crescer e diminuir o vetor de alunos (similar ao `std::vector` do C++).
    * Uso de `malloc`, `realloc` e `free` para gerenciamento manual de memória.
    * Implementação de crescimento **exponencial** da capacidade (`capacidade * 2`) para garantir a eficiência $O(1)$ na maioria das inserções.

### 2. Análise de Algoritmos (Ordenação)
O projeto inclui uma função de **comparação de desempenho** que mede o tempo, o número de comparações e o número de trocas entre diferentes algoritmos, provando as diferenças de complexidade:
* **Algoritmos Didáticos:** Implementação de **Bubble Sort** e **Insertion Sort** (com coleta de métricas de $O(n^2)$).
* **Algoritmo Otimizado:** Uso da função padrão **`qsort`** (geralmente Quick Sort otimizado, complexidade $O(n \log n)$).

### 3. Busca Inteligente
* **Busca Binária:** Utilizada para pesquisa de alunos por RM (Registro de Matrícula) quando a lista está **ordenada** por RM (complexidade $O(\log n)$).
* **Busca Linear:** Utilizada quando a lista está **desordenada** ou ordenada por outro campo (complexidade $O(n)$).
* **Design de Código:** O sistema escolhe automaticamente o algoritmo de busca mais eficiente para o estado atual da lista.

### 4. Modularidade e Encapsulamento
* O código está refatorado em múltiplos arquivos (`aluno.h`, `aluno.c`, `main.c`) para separar a lógica principal da interface.
* Utilização de **`static`** nas funções internas (ex: `garantir_capacidade`) em `aluno.c` para garantir o **encapsulamento** e esconder a complexidade interna do módulo.

---

## 🛠️ Como Compilar e Rodar

O projeto utiliza um `Makefile` para automatizar o processo de compilação.

### Pré-requisitos
* Compilador C (GCC)
* GNU Make

### Passos
1.  **Clone o Repositório:**
    ```bash
    git clone https://github.com/SeuUserDoGitHub/NomeDoSeuRepositorio.git
    cd NomeDoSeuRepositorio
    ```
2.  **Compile o Projeto:**
    ```bash
    make
    ```
    *(Isso criará o executável `gerenciador` na pasta `build/`)*
3.  **Execute a Aplicação:**
    ```bash
    make run
    ```
    *(Ou execute diretamente: `./build/gerenciador`)*

### Limpeza
Para remover os arquivos compilados (`.o` e o executável):
```bash
make clean