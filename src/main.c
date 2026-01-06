#include <stdio.h>
#include <stdlib.h>
#include "aluno.h"

static const char *ARQUIVO_DADOS = "data/alunos.csv";

void menu()
{
    printf("\n--- Gerenciador de Alunos ---\n");
    printf("1. Inserir aluno\n");
    printf("2. Listar alunos\n");
    printf("3. Remover aluno\n");
    printf("4. Ordenar por RM\n");
    printf("5. Ordenar por nome\n");
    printf("6. Ordenar por media\n");
    printf("7. Buscar por RM\n");
    printf("8. Top 3 alunos\n");
    printf("9. Comparação de tempos\n");
    printf("0. Sair\n");
    printf("Escolha uma opcao: ");
}

int main()
{
    Alunos v;
    inicializar_alunos(&v); // Importante!

    carregar_alunos(&v, ARQUIVO_DADOS);

    int opcao;
    do
    {
        menu();
        if (scanf("%d", &opcao) != 1) {
            printf("Opção Inválida! Digite apenas números.\n");

            while (getchar() != '\n');

            opcao = -1;
            continue;
        }
        switch (opcao)
        {
        default:
            printf("Opção inváilda! Digite uma opção entre 0 e 9.\n");
            break;
        case 1:
            inserir_aluno(&v);
            break;
        case 2:
            listar_alunos(&v);
            break;
        case 3:
        {
            int rm;
            printf("Digite o RM do aluno a ser removido: ");
            scanf("%d", &rm);
            if (remover_por_rm(&v, rm))
                printf("Aluno removido com sucesso.\n");
            else
                printf("Aluno não encontrado.\n");
            break;
        }
        case 4:
            ordenar_por_rm(&v);
            puts("Alunos ordenados por RM.");
            break;
        case 5:
            ordenar_por_nome(&v);
            puts("Alunos ordenados por nome.");
            break;
        case 6:
            ordenar_por_media(&v);
            puts("Alunos ordenados por média.");
            break;
        case 7:
        {
            int rm_busca;
            int idx;
            printf("Digite o RM do aluno a ser buscado: ");
            scanf("%d", &rm_busca);
            if (v.ordenarPor == ORDENADO_RM)
            {
                printf("(Usando Busca Binária)\n");
                idx = BuscaBinariaPorRM(&v, rm_busca);
            }
            else
            {
                printf("(Usando Busca Linear)\n");
                idx = BuscaLinearPorRM(&v, rm_busca);
            }

            if (idx >= 0)
                printf("Aluno encontrado: %s\n", v.dados[idx].nome);
            else
                puts("Aluno nao encontrado.");
            break;
        }
        case 8:
            top3alunos(&v);
            break;
        case 9:
            comparacao_tempos(&v, v.tamanho);
            break;
        case 0:
            salvar_alunos(&v, ARQUIVO_DADOS);
            puts("Saindo... Dados salvos.");
            break;
        }
    } while (opcao != 0);

    liberar_alunos(&v); // Limpa a memória!
    return 0;
}