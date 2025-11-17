#ifndef ALUNO_H
#define ALUNO_H
#include <time.h>

typedef enum
{
    DESORDENADO = 0,
    ORDENADO_RM,
    ORDENADO_NOME,
    ORDENADO_MEDIA
} Ordenacao;

typedef struct
{
    int rm;
    char nome[32];
    float notas[3];
    double media;
} Aluno;

typedef struct
{
    Aluno *dados;
    int tamanho;
    int capacidade;
    Ordenacao ordenarPor;
} Alunos;

typedef struct
{
    long comparacoes;
    long trocas;
} Metricas;

// -------------------- Inicialização e Limpeza --------------------
void inicializar_alunos(Alunos *v);
void liberar_alunos(Alunos *v);

// -------------------- Persistência --------------------
void carregar_alunos(Alunos *v, const char *nome_arquivo);
void salvar_alunos(Alunos *v, const char *nome_arquivo);

// -------------------- CRUD --------------------
void inserir_aluno(Alunos *v);
int remover_por_rm(Alunos *v, int alvo);

// -------------------- Relatórios --------------------
void listar_alunos(const Alunos *v);
void top3alunos(Alunos *v);

// -------------------- Ordenações --------------------
void ordenar_por_rm(Alunos *v);
void ordenar_por_nome(Alunos *v);
void ordenar_por_media(Alunos *v);

// -------------------- Buscas --------------------
int BuscaLinearPorRM(const Alunos *v, int alvo);
int BuscaBinariaPorRM(const Alunos *v, int alvo);

// -------------------- Análise --------------------
void comparacao_tempos(Alunos *v, int n);

#endif // ALUNO_H