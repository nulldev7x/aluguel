#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX 50

struct Imovel {
    int codigo;
    char endereco[100];
    int quartos;
    float valor;
    int alugado;
};

void mostrar(struct Imovel im)
{
    printf("\nCodigo: %d\n", im.codigo);
    printf("Endereco: %s\n", im.endereco);
    printf("Quartos: %d\n", im.quartos);
    printf("Aluguel: R$ %.2f\n", im.valor);

    if (im.alugado == 1) {
        printf("Situacao: Alugado\n");
    } else {
        printf("Situacao: Disponivel\n");
    }
}

int buscar(struct Imovel imoveis[], int total, int codigo)
{
    int i;

    for (i = 0; i < total; i++) {
        if (imoveis[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

int main()
{
    struct Imovel imoveis[MAX];
    int total = 0;
    int proximoCodigo = 1;
    int opcao;
    int i;
    int codigo;
    int pos;

    do {
        printf("\n==== CADASTRO DE IMOVEIS ====\n");
        printf("1 - Cadastrar imovel\n");
        printf("2 - Listar imoveis\n");
        printf("3 - Buscar imovel\n");
        printf("4 - Alugar / devolver imovel\n");
        printf("5 - Remover imovel\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {
        case 1:
            if (total >= MAX) {
                printf("Limite de imoveis atingido!\n");
                break;
            }

            imoveis[total].codigo = proximoCodigo;

            printf("Endereco: ");
            scanf(" %99[^\n]", imoveis[total].endereco);

            printf("Quantidade de quartos: ");
            scanf("%d", &imoveis[total].quartos);

            printf("Valor do aluguel: ");
            scanf("%f", &imoveis[total].valor);

            imoveis[total].alugado = 0;
            total++;
            printf("Imovel cadastrado! Codigo: %d\n", proximoCodigo);
            proximoCodigo++;
            break;

        case 2:
            if (total == 0) {
                printf("Nenhum imovel cadastrado.\n");
                break;
            }

            for (i = 0; i < total; i++) {
                mostrar(imoveis[i]);
            }
            break;

        case 3:
            printf("Codigo do imovel: ");
            scanf("%d", &codigo);

            pos = buscar(imoveis, total, codigo);
            if (pos == -1) {
                printf("Imovel nao encontrado.\n");
            } else {
                mostrar(imoveis[pos]);
            }
            break;

        case 4:
            printf("Codigo do imovel: ");
            scanf("%d", &codigo);

            pos = buscar(imoveis, total, codigo);
            if (pos == -1) {
                printf("Imovel nao encontrado.\n");
            } else if (imoveis[pos].alugado == 0) {
                imoveis[pos].alugado = 1;
                printf("Imovel alugado!\n");
            } else {
                imoveis[pos].alugado = 0;
                printf("Imovel devolvido, agora esta disponivel.\n");
            }
            break;

        case 5:
            printf("Codigo do imovel: ");
            scanf("%d", &codigo);

            pos = buscar(imoveis, total, codigo);
            if (pos == -1) {
                printf("Imovel nao encontrado.\n");
                break;
            }

            for (i = pos; i < total - 1; i++) {
                imoveis[i] = imoveis[i + 1];
            }
            total--;
            printf("Imovel removido!\n");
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
