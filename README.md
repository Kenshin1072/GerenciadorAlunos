## 🎓 Gerenciador de Alunos em C (Análise de Algoritmos)

Este projeto demonstra o uso de **Vetores Dinâmicos** e a comparação de desempenho entre diferentes algoritmos de ordenação e busca. Feito como um projeto durante a aula de Data Structures and Algorithms na FIAP.

---

## ⚙️ Destaques Técnicos

### 1. Estruturas de Dados
* **Vetor Dinâmico:** Implementação manual usando `malloc`, `realloc` e `free`.
* **Crescimento Exponencial:** A capacidade do vetor dobra sempre que o limite é atingido para garantir eficiência nas inserções.

### 2. Análise de Algoritmos
O sistema compara três algoritmos principais para medir tempo, comparações e trocas:
* **Bubble Sort:** Complexidade $O(n^2)$, ideal para fins didáticos.
* **Insertion Sort:** Complexidade $O(n^2)$, performa melhor que o Bubble em listas quase ordenadas.
* **Quick Sort (qsort):** Implementação da biblioteca padrão C, com complexidade média $O(n \log n)$.

### 3. Busca Otimizada
* **Busca Binária:** Utilizada automaticamente quando a lista está ordenada por RM ($O(\log n)$).
* [cite_start]**Busca Linear:** Utilizada como fallback quando a lista está desordenada ($O(n)$)[cite: 1].

---

## 🛠️ Como Compilar e Rodar

### Pré-requisitos
* Compilador GCC e GNU Make.

### Passos
1. **Compile o Projeto:**
   ```bash
   make
2.  **Execute a Aplicação:**
    ```bash
    make run
    ```
3.  **Limpeza:**
    ```bash
    make clean
    ```