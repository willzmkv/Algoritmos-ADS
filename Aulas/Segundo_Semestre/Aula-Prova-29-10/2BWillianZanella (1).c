#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAM 5

typedef struct Pedido
{
    int numero;
    char cliente[50];
    float valor;
} Pedido;

void limparBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void cadastrarPedido(Pedido *pedido)
{
    if (pedido == NULL)
    {
        return;
    }
    do
    {
        printf("Informe o número do pedido: ");
        scanf("%d", &pedido->numero);
        if (pedido->numero <= 0)
        {
            printf("Erro, número do pedido deve ser positivo.\n");
        }
    } while (pedido->numero <= 0);

    limparBuffer();

    do
    {
        printf("Informe o nome do cliente: ");
        fgets(pedido->cliente, sizeof(pedido->cliente), stdin);
        pedido->cliente[strcspn(pedido->cliente, "\n")] = '\0';
        if (strlen(pedido->cliente) == 0 || strlen(pedido->cliente) >= 49)
        {
            printf("Erro, nome do cliente inválido.\n");
        }
    } while (strlen(pedido->cliente) == 0 || strlen(pedido->cliente) >= 49);

    printf("Informe o valor do pedido: R$ ");
    scanf("%f", &pedido->valor);
    limparBuffer();
    printf("Seguindo...\n\n");
}

void aplicarAcrescimo(Pedido *pedido, float percentual)
{
    if (pedido == NULL)
    {
        return;
    }
    float valorTemp = (pedido->valor * (percentual / 100) + pedido->valor);
    pedido->valor = valorTemp;
}

void analisarValores(const Pedido *pedido, int quantidade, float *menor, float *maior)
{
    if (pedido == NULL || menor == NULL || maior == NULL)
    {
        return;
    }
    *menor = pedido->valor;
    for (int i = 0; i < quantidade; i++)
    {
        if ((pedido + i)->valor < *menor)
        {
            *menor = (pedido + i)->valor;
        }
    }
    printf("O menor valor é: R$ %.2f.\n", *menor);

    *maior = pedido->valor;
    for (int i = 0; i < quantidade; i++)
    {
        if ((pedido + i)->valor > *maior)
        {
            *maior = (pedido + i)->valor;
        }
    }
    printf("O maior valor é: R$ %.2f.\n", *maior);
}

int contarCaracteres(const char *texto)
{
    int contador = 0;
    while (*texto != '\0')
    {
        contador++;
        texto++;
    }
    return contador;
}

int main()
{
    Pedido pedido[TAM];
    float percentual;
    float menor;
    float maior;

    for (int i = 0; i < TAM; i++)
    {
        printf("\n==== %dº pedido ====\n", i + 1);
        cadastrarPedido(pedido + i);
    }
    printf("Todos pedidos cadastrados!\n");

    do
    {
        printf("Informe o percentual de acréscimo: ");
        scanf("%f", &percentual);
        if (percentual == 0 || percentual > 100)
        {
            printf("Erro, percentual deve ser entre 0 e 100.\n");
        }
    } while (percentual == 0 || percentual > 100);

    for (int i = 0; i < TAM; i++)
    {
        aplicarAcrescimo(pedido + i, percentual);
    }

    for (int i = 0; i < TAM; i++)
    {
        printf("\n==== %dº pedido ====\n", i + 1);
        printf("Número do pedido: %d.\n", (pedido + i)->numero);
        printf("Nome: %s.\n", (pedido + i)->cliente);
        printf("Valor do pedido: R$ %.2f.\n", (pedido + i)->valor);
        printf("Quantidade de caracteres: %d.\n", contarCaracteres((pedido + i)->cliente));
    }
    printf("\n");
    analisarValores(pedido, TAM, &menor, &maior);

    return 0;
}