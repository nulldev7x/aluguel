#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX 50

struct Imovel {
    int codigo;
    char endereco[100];
    int quartos;
    float valor;
};

int main()
{
    struct Imovel imoveis[MAX];
    int total = 0;
    int opcao;

    do {
        printf("\n==== CADASTRO DE IMOVEIS ====\n");
        printf("1 - Cadastrar imovel\n");
        printf("2 - Listar imoveis\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
        case 1:
            if (total >= MAX) {
                printf("Limite de imoveis atingido!\n");
                break;
            }

            imoveis[total].codigo = total + 1;

            printf("Endereco: ");
            scanf(" %99[^\n]", imoveis[total].endereco);

            printf("Quantidade de quartos: ");
            scanf("%d", &imoveis[total].quartos);

            printf("Valor do aluguel: ");
            scanf("%f", &imoveis[total].valor);

            total++;
            printf("Imovel cadastrado! Codigo: %d\n", total);
            break;

        case 2:
            printf("Listar imoveis\n");
            break;

        case 0:
            printf("Saindo...\n");
            break;

        default:
            printf("Opcao invalida!\n");
        }

    } while (opcao != 0);

    return 0;
}
