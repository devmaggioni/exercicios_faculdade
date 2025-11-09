#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definição do limite máximo de livros no acervo
#define TAMANHO_ACERVO 20

// Estrutura representando um livro no acervo
struct Livro
{
    int codigo;
    char titulo[50];
    char autor[30];
    char area[30];
    int ano;
    char editora[30];
};

// Protótipos das funções para organização
void cadastrarLivros(struct Livro acervo[], int *qtdLivros);
void imprimirLivros(struct Livro acervo[], int qtdLivros);
void pesquisarLivro(struct Livro acervo[], int qtdLivros);
void ordenarLivros(struct Livro acervo[], int qtdLivros);

int main()
{
    int option;
    int qtdLivros = 0;
    struct Livro acervo[TAMANHO_ACERVO];

    // Loop principal do menu
    do
    {
        printf("\n----------------\n");
        printf("SELECIONE UMA OPÇÃO ABAIXO:\n");
        printf("1 - Cadastrar Livro\n");
        printf("2 - Mostrar Todos os Livros\n");
        printf("3 - Pesquisar Livro por Código\n");
        printf("4 - Ordenar Livros por Ano\n");
        printf("5 - Sair\n");

        scanf("%d", &option);
        getchar(); // limpeza do buffer para evitar problemas com fgets

        switch (option)
        {
        case 1:
            // Usa ponteiro para permitir alteração da quantidade original de livros
            cadastrarLivros(acervo, &qtdLivros);
            break;
        case 2:
            imprimirLivros(acervo, qtdLivros);
            break;
        case 3:
            pesquisarLivro(acervo, qtdLivros);
            break;
        case 4:
            ordenarLivros(acervo, qtdLivros);
            break;
        case 5:
            printf("\nSaindo...\n");
            return 0;
        default:
            printf("Opção inválida! Tente novamente.\n");
        }
    } while (option != 5);

    return 0;
}

// Cadastra novos livros no acervo
void cadastrarLivros(struct Livro acervo[], int *qtdLivros)
{
    int qtd;

    if (*qtdLivros >= TAMANHO_ACERVO)
    {
        printf("Ops... O acervo já está cheio!\n");
        return;
    }

    printf("Quantos livros você deseja adicionar ao acervo? ");
    scanf("%d", &qtd);
    getchar();

    int disponivel = TAMANHO_ACERVO - *qtdLivros;

    // Garante que não ultrapasse o limite máximo
    if (qtd > disponivel)
    {
        printf("Ops... você tentou adicionar %d, mas só há espaço para %d. Adicionando o máximo possível.\n", qtd, disponivel);
        qtd = disponivel;
    }

    for (int i = 0; i < qtd; i++)
    {
        printf("\n----------------\n");
        printf("Cadastrando Livro %d/%d\n", i + 1, qtd);

        printf("Código do Livro: ");
        scanf("%d", &acervo[*qtdLivros].codigo);
        getchar();

        printf("Título do Livro: ");
        fgets(acervo[*qtdLivros].titulo, 50, stdin);
        acervo[*qtdLivros].titulo[strcspn(acervo[*qtdLivros].titulo, "\n")] = 0;

        printf("Área/Categoria do Livro: ");
        fgets(acervo[*qtdLivros].area, 30, stdin);
        acervo[*qtdLivros].area[strcspn(acervo[*qtdLivros].area, "\n")] = 0;

        printf("Autor do Livro: ");
        fgets(acervo[*qtdLivros].autor, 30, stdin);
        acervo[*qtdLivros].autor[strcspn(acervo[*qtdLivros].autor, "\n")] = 0;

        printf("Editora do Livro: ");
        fgets(acervo[*qtdLivros].editora, 30, stdin);
        acervo[*qtdLivros].editora[strcspn(acervo[*qtdLivros].editora, "\n")] = 0;

        printf("Ano do Livro: ");
        scanf("%d", &acervo[*qtdLivros].ano);
        getchar();

        (*qtdLivros)++;
        printf("\nLivro adicionado com sucesso!\n");
    }
}

// Mostra todos os livros cadastrados
void imprimirLivros(struct Livro acervo[], int qtdLivros)
{
    if (qtdLivros == 0)
    {
        printf("\nNenhum livro cadastrado!\n");
        return;
    }

    printf("\n----------------\n");
    for (int i = 0; i < qtdLivros; i++)
    {
        printf("\n>>>>>>>>> LIVRO %d <<<<<<<<<\n", i + 1);
        printf("Código: %d\n", acervo[i].codigo);
        printf("Título: %s\n", acervo[i].titulo);
        printf("Categoria: %s\n", acervo[i].area);
        printf("Autor: %s\n", acervo[i].autor);
        printf("Editora: %s\n", acervo[i].editora);
        printf("Ano: %d\n", acervo[i].ano);
    }
    printf("\n----------------\n");
}

// Pesquisa um livro pelo código
void pesquisarLivro(struct Livro acervo[], int qtdLivros)
{
    int codigoBusca;
    int encontrado = 0;

    if (qtdLivros == 0)
    {
        printf("\nNão há livros cadastrados para pesquisar.\n");
        return;
    }

    printf("\nDigite o código do livro que deseja pesquisar: ");
    scanf("%d", &codigoBusca);
    getchar();

    for (int i = 0; i < qtdLivros; i++)
    {
        // Comparação direta do campo 'codigo'
        if (acervo[i].codigo == codigoBusca)
        {
            printf("\nLivro encontrado!\n");
            printf("\nCódigo: %d\n", acervo[i].codigo);
            printf("Título: %s\n", acervo[i].titulo);
            printf("Área: %s\n", acervo[i].area);
            printf("Autor: %s\n", acervo[i].autor);
            printf("Editora: %s\n", acervo[i].editora);
            printf("Ano: %d\n", acervo[i].ano);
            encontrado = 1;
            break;
        }
    }

    if (!encontrado)
        printf("\nLivro com código %d não encontrado!\n", codigoBusca);
}

// Ordena os livros por ano usando Bubble Sort
void ordenarLivros(struct Livro acervo[], int qtdLivros)
{
    struct Livro temp;

    if (qtdLivros < 2)
    {
        printf("\nPoucos livros para ordenar.\n");
        return;
    }

    for (int i = 0; i < qtdLivros - 1; i++)
    {
        for (int j = 0; j < qtdLivros - i - 1; j++)
        {
            if (acervo[j].ano > acervo[j + 1].ano)
            {
                temp = acervo[j];
                acervo[j] = acervo[j + 1];
                acervo[j + 1] = temp;
            }
        }
    }

    printf("\nLivros ordenados por ano com sucesso!\n");
}
