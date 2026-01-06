#include "aluno.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>

// -------------------- Funções utilitárias (Privadas) --------------------

static inline double ms(clock_t a, clock_t b)
{
    return 1000.0 * (double)(b - a) / CLOCKS_PER_SEC;
}

static float calcular_media(const float n[3])
{
    return (n[0] + n[1] + n[2]) / 3;
}

static void garantir_capacidade(Alunos *v)
{
    if (v->tamanho < v->capacidade)
        return;
    int nova_capacidade = (v->capacidade == 0 ? 4 : v->capacidade * 2);
    Aluno *novos_dados = realloc(v->dados, nova_capacidade * sizeof(Aluno));
    if (novos_dados == NULL)
    {
        fprintf(stderr, "Erro ao alocar memória.\n");
        exit(1);
    }
    v->dados = novos_dados;
    v->capacidade = nova_capacidade;
}

static void swap_alunos(Aluno *a, Aluno *b)
{
    Aluno tmp;
    memcpy(&tmp, a, sizeof tmp);
    memcpy(a, b, sizeof tmp);
    memcpy(b, &tmp, sizeof tmp);
}

// -------------------- Funções de Inicialização e Persistência --------------------

void inicializar_alunos(Alunos *v)
{
    v->dados = NULL;
    v->tamanho = 0;
    v->capacidade = 0;
    v->ordenarPor = DESORDENADO;
}

void liberar_alunos(Alunos *v)
{
    free(v->dados);
    v->dados = NULL;
    v->tamanho = 0;
    v->capacidade = 0;
}

void carregar_alunos(Alunos *v, const char *nome_arquivo)
{
    FILE *f = fopen(nome_arquivo, "r");
    if (!f)
        return;

    char linha[128];
    fgets(linha, sizeof(linha), f); // descartar cabeçalho

    while (fgets(linha, sizeof(linha), f))
    {
        garantir_capacidade(v);
        Aluno *a = &v->dados[v->tamanho];
        char nome[32];
        sscanf(linha, "%d,%31[^,],%lf", &a->rm, nome, &a->media);
        strcpy(a->nome, nome);
        v->tamanho++;
    }
    fclose(f);
    v->ordenarPor = DESORDENADO;
}

void salvar_alunos(Alunos *v, const char *nome_arquivo)
{
    FILE *f = fopen(nome_arquivo, "w");
    if (!f)
    {
        perror("Erro ao abrir arquivo.");
        return;
    }
    fprintf(f, "RM,Nome,Média\n");
    for (int i = 0; i < v->tamanho; i++)
        fprintf(f, "%d,%s,%.2f\n", v->dados[i].rm, v->dados[i].nome, v->dados[i].media);
    fclose(f);
}

// -------------------- CRUD --------------------

void inserir_aluno(Alunos *v)
{
    garantir_capacidade(v);
    Aluno *a = &v->dados[v->tamanho];
    printf("RM: ");
    scanf("%d", &a->rm);
    printf("Nome: ");
    scanf(" %31[^\n]", a->nome);
    for (int i = 0; i < 3; i++)
    {
        printf("Nota %d: ", i + 1);
        scanf("%f", &a->notas[i]);
    }
    a->media = calcular_media(a->notas);
    v->tamanho++;
    v->ordenarPor = DESORDENADO;
}

int remover_por_rm(Alunos *v, int alvo)
{
    for (int i = 0; i < v->tamanho; i++)
    {
        if (v->dados[i].rm == alvo) 
        {
            if (i < v->tamanho - 1) {
                memmove(&v->dados[i], &v->dados[i + 1], (v->tamanho - i - 1) * sizeof(Aluno));
            }
            v->tamanho--;
            v->ordenarPor = DESORDENADO;
            return 1;
        }
    }
    return 0;
}

// -------------------- Relatórios --------------------

void listar_alunos(const Alunos *v)
{
    if (v->tamanho == 0)
    {
        puts("Nenhum aluno cadastrado.");
        return;
    }
    // (Lógica de listar alunos...)
    printf("\n-----------Alunos com média >= 8.0-----------\n");
    for (int i = 0; i < v->tamanho; i++)
    {
        if (v->dados[i].media >= 8.0)
        {
            printf("RM: %d | Nome: %s | Média: %.2f\n", v->dados[i].rm, v->dados[i].nome, v->dados[i].media);
        }
    }

    printf("\n-----------Alunos com média >= 6.0 e < 8.0-----------\n");
    for (int i = 0; i < v->tamanho; i++)
    {
        if (v->dados[i].media >= 6.0 && v->dados[i].media < 8.0)
        {
            printf("RM: %d | Nome: %s | Média: %.2f\n", v->dados[i].rm, v->dados[i].nome, v->dados[i].media);
        }
    }

    printf("\n-----------Alunos com media < 6.0-----------\n");
    for (int i = 0; i < v->tamanho; i++)
    {
        if (v->dados[i].media < 6.0)
        {
            printf("RM: %d | Nome: %s | Média: %.2f\n", v->dados[i].rm, v->dados[i].nome, v->dados[i].media);
        }
    }
}

// -------------------- Funções de Comparação (Privadas) --------------------

static int cmp_por_rm(const void *a, const void *b)
{
    const Aluno *x = (const Aluno *)a;
    const Aluno *y = (const Aluno *)b;
    return (x->rm > y->rm) - (x->rm < y->rm);
}

static int cmp_nome_case_insensitive(const void *a, const void *b)
{
    const Aluno *x = (const Aluno *)a;
    const Aluno *y = (const Aluno *)b;
    return strcasecmp(x->nome, y->nome);
}

static int cmp_por_media(const void *a, const void *b)
{
    const Aluno *x = (const Aluno *)a;
    const Aluno *y = (const Aluno *)b;
    if (x->media > y->media)
        return -1;
    if (x->media < y->media)
        return 1;
    return strcasecmp(x->nome, y->nome);
}

// -------------------- Ordenações --------------------

void ordenar_por_rm(Alunos *v)
{
    qsort(v->dados, (size_t)v->tamanho, sizeof(Aluno), cmp_por_rm);
    v->ordenarPor = ORDENADO_RM;
}

void ordenar_por_nome(Alunos *v)
{
    qsort(v->dados, (size_t)v->tamanho, sizeof(Aluno), cmp_nome_case_insensitive);
    v->ordenarPor = ORDENADO_NOME;
}

void ordenar_por_media(Alunos *v)
{
    qsort(v->dados, (size_t)v->tamanho, sizeof(Aluno), cmp_por_media);
    v->ordenarPor = ORDENADO_MEDIA;
}

void top3alunos(Alunos *v)
{
    if (v->tamanho == 0)
    {
        puts("Nenhum aluno cadastrado.");
        return;
    }
    qsort(v->dados, (size_t)v->tamanho, sizeof(Aluno), cmp_por_media);
    int limite = v->tamanho < 3 ? v->tamanho : 3;
    for (int i = 0; i < limite; i++)
    {
        printf("%dº lugar: %s | Média: %.2f\n", i + 1, v->dados[i].nome, v->dados[i].media);
    }
}

// -------------------- Ordenações didáticas (Privadas) --------------------

static void bubble_media_asc_metricas(Aluno *v, int n, Metricas *m)
{
    int trocou;
    do
    {
        trocou = 0;
        for (int i = 0; i < n - 1; i++)
        {
            m->comparacoes++;
            if (v[i].media > v[i + 1].media)
            {
                swap_alunos(&v[i], &v[i + 1]);
                m->trocas++;
                trocou = 1;
            }
        }
        n--;
    } while (trocou);
}

static void insertion_nome_desc_metricas(Aluno *v, int n, Metricas *m)
{
    for (int i = 1; i < n; i++)
    {
        Aluno chave = v[i];
        int j = i - 1;
        while (j >= 0 && (m->comparacoes++, strcmp(v[j].nome, chave.nome) < 0))
        {
            v[j + 1] = v[j];
            j--;
            m->trocas++;
        }
        v[j + 1] = chave;
    }
}

// -------------------- Busca --------------------

int BuscaBinariaPorRM(const Alunos *v, int rm)
{
    int inicio = 0;
    int fim = v->tamanho - 1;
    while (inicio <= fim)
    {
        int meio = (inicio + fim) / 2;
        if (v->dados[meio].rm == rm)
            return meio;
        if (v->dados[meio].rm > rm)
            fim = meio - 1;
        else
            inicio = meio + 1;
    }
    return -1;
}

int BuscaLinearPorRM(const Alunos *v, int rm)
{
    for (int i = 0; i < v->tamanho; i++)
    {
        if (v->dados[i].rm == rm)
            return i;
    }
    return -1;
}

// -------------------- Comparação de tempos --------------------

static Aluno *clone(const Alunos *v, int tamanho)
{
    Aluno *dst = malloc(tamanho * sizeof(Aluno));
    if (!dst)
    {
        perror("Erro ao alocar memória.");
        exit(1);
    }
    memcpy(dst, v->dados, tamanho * sizeof(Aluno));
    return dst;
}

void comparacao_tempos(Alunos *v, int tamanho)
{
    if (tamanho == 0 ) return;
    Aluno *arr;
    clock_t inicio, fim;
    Metricas m;

    arr = clone(v, tamanho);
    m.comparacoes = m.trocas = 0;
    inicio = clock();
    bubble_media_asc_metricas(arr, tamanho, &m);
    fim = clock();
    printf("Bubble sort: %.3f ms | Comp: %ld | Trocas: %ld\n", ms(inicio, fim), m.comparacoes, m.trocas);
    free(arr);

    arr = clone(v, tamanho);
    m.comparacoes = m.trocas = 0;
    inicio = clock();
    insertion_nome_desc_metricas(arr, tamanho, &m);
    fim = clock();
    printf("Insertion sort: %.3f ms | Comp: %ld | Movimentos: %ld\n", ms(inicio, fim), m.comparacoes, m.trocas);
    free(arr);

    arr = clone(v, tamanho);
    inicio = clock();
    qsort(arr, (size_t)tamanho, sizeof(Aluno), cmp_por_media); // usa qsort
    fim = clock();
    printf("Quick sort (qsort): %.3f ms\n", ms(inicio, fim));
    free(arr);
}