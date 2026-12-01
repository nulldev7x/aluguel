#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>

#define MAX 50
#define ARQUIVO "imoveis.txt"

struct Imovel {
    int codigo;
    char endereco[100];
    int quartos;
    float valor;
    int alugado;
};

void limparBuffer()
{
    int c;

    do {
        c = getchar();
    } while (c != '\n' && c != EOF);
}

int lerInteiro()
{
    int n;

    while (scanf("%d", &n) != 1) {
        limparBuffer();
        printf("Digite um numero: ");
    }
    return n;
}

float lerValor()
{
    float v;

    while (scanf("%f", &v) != 1) {
        limparBuffer();
        printf("Digite um valor: ");
    }
    return v;
}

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

void salvar(struct Imovel imoveis[], int total)
{
    FILE* arq;
    int i;

    arq = fopen(ARQUIVO, "w");
    if (arq == NULL) {
        printf("Erro ao salvar o arquivo!\n");
        return;
    }

    for (i = 0; i < total; i++) {
        fprintf(arq, "%d;%d;%.2f;%d;%s\n", imoveis[i].codigo, imoveis[i].quartos,
            imoveis[i].valor, imoveis[i].alugado, imoveis[i].endereco);
    }

    fclose(arq);
}

int carregar(struct Imovel imoveis[], int* proximoCodigo)
{
    FILE* arq;
    int total = 0;

    arq = fopen(ARQUIVO, "r");
    if (arq == NULL) {
        return 0;
    }

    while (total < MAX && fscanf(arq, "%d;%d;%f;%d;%99[^\n]\n", &imoveis[total].codigo,
        &imoveis[total].quartos, &imoveis[total].valor, &imoveis[total].alugado,
        imoveis[total].endereco) == 5) {

        if (imoveis[total].codigo >= *proximoCodigo) {
            *proximoCodigo = imoveis[total].codigo + 1;
        }
        total++;
    }

    fclose(arq);
    return total;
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

    total = carregar(imoveis, &proximoCodigo);

    do {
        printf("\n==== CADASTRO DE IMOVEIS ====\n");
        printf("1 - Cadastrar imovel\n");
        printf("2 - Listar imoveis\n");
        printf("3 - Buscar imovel\n");
        printf("4 - Alugar / devolver imovel\n");
        printf("5 - Remover imovel\n");
        printf("0 - Sair\n");
        printf("Opcao: ");
        opcao = lerInteiro();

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
            imoveis[total].quartos = lerInteiro();
            while (imoveis[total].quartos < 0) {
                printf("Quantidade invalida, digite de novo: ");
                imoveis[total].quartos = lerInteiro();
            }

            printf("Valor do aluguel: ");
            imoveis[total].valor = lerValor();
            while (imoveis[total].valor <= 0) {
                printf("Valor invalido, digite de novo: ");
                imoveis[total].valor = lerValor();
            }

            imoveis[total].alugado = 0;
            total++;
            salvar(imoveis, total);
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
            codigo = lerInteiro();

            pos = buscar(imoveis, total, codigo);
            if (pos == -1) {
                printf("Imovel nao encontrado.\n");
            } else {
                mostrar(imoveis[pos]);
            }
            break;

        case 4:
            printf("Codigo do imovel: ");
            codigo = lerInteiro();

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
            salvar(imoveis, total);
            break;

        case 5:
            printf("Codigo do imovel: ");
            codigo = lerInteiro();

            pos = buscar(imoveis, total, codigo);
            if (pos == -1) {
                printf("Imovel nao encontrado.\n");
                break;
            }

            for (i = pos; i < total - 1; i++) {
                imoveis[i] = imoveis[i + 1];
            }
            total--;
            salvar(imoveis, total);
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
