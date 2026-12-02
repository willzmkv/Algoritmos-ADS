#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void limparBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

typedef struct Pedido
{
    int numero;
    char *cliente;
    float valor;
} Pedido;

int criarCadastro(Pedido **pedido, int quantidade)
{
    if (pedido == NULL)
    {
        return 0;
    }
    if (quantidade <= 0)
    {
        printf("Erro, quantidade deve ser positiva.\n");
        return 0;
    }
    *pedido = malloc(quantidade * sizeof **pedido);
    if (*pedido == NULL)
    {
        printf("Erro ao alocar memória.\n");
        return 0;
    }
    return 1;
}

int cadastrarPedido(Pedido *pedido)
{
    if (pedido == NULL)
    {
        return 0;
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

    char nomeTemp[49];

    do
    {
        printf("Informe o nome do cliente: ");
        fgets(nomeTemp, sizeof(nomeTemp), stdin);
        nomeTemp[strcspn(nomeTemp, "\n")] = '\0';
        if (strlen(nomeTemp) == 0 || strlen(nomeTemp) >= 49)
        {
            printf("Erro, nome do cliente inválido.\n");
        }
    } while (strlen(nomeTemp) == 0 || strlen(nomeTemp) >= 49);

    size_t tamanho = strlen(nomeTemp) + 1;
    pedido->cliente = malloc(tamanho * sizeof *(pedido->cliente));
    if (pedido->cliente == NULL)
    {
        return 0;
    }

    strcpy(pedido->cliente, nomeTemp);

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

void analisarValores(const Pedido *pedido, int quantidade, float *menor, float *maior, float *media)
{
    if (pedido == NULL || menor == NULL || maior == NULL || media == NULL)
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

    *media = 0.0f;
    for (int i = 0; i < quantidade; i++)
    {
        *media += (pedido + i)->valor;
    }
    *media = (*media / quantidade);
    printf("A média dos pedidos é: R$ %.2f.\n", *media);
}

void liberarCadastro(Pedido *pedido, int quantidade)
{
    if (pedido == NULL)
    {
        return;
    }
    for (int i = 0; i < quantidade; i++)
    {
        free(pedido[i].cliente);
        pedido[i].cliente = NULL;
    }
    free(pedido);
    pedido = NULL;
}

void listarCliente(Pedido *pedido, int quantidade, const float *media)
{
    if (pedido == NULL || media == NULL)
    {
        return;
    }
    printf("\n==== Pedidos acima da média ====\n");
    for (int i = 0; i < quantidade; i++)
    {
        if ((pedido + i)->valor > *media)
        {
            printf("Número do pedido: %d.\n", (pedido + i)->numero);
            printf("Nome: %s.\n", (pedido + i)->cliente);
            printf("Valor do pedido: R$ %.2f.\n", (pedido + i)->valor);
            printf("\n");
        }
    }
}

int main()
{

    Pedido *pedido = NULL;
    int quantidade;
    float percentual;
    float menor;
    float maior;
    float media;

    {
        printf("Informe a quantidade de pedidos (1 a 50): ");
        scanf("%d", &quantidade);
        if (quantidade < 1 || quantidade > 50)
        {
            printf("Erro, quantidade deve ser entre 1 e 50.\n");
        }
    }
    while (quantidade < 1 || quantidade > 50)
        ;

    int cadastroOK = criarCadastro(&pedido, quantidade);
    if (cadastroOK == 1) {
        printf("Memória para cadastramento reservada com sucesso.\n");
    }

    int pedidoscadastrados = 0;
    for (int i = 0; i < quantidade; i++)
    {
        printf("\n==== %dº pedido ====\n", i + 1);
        cadastrarPedido(pedido + i);
        pedidoscadastrados++;
    }
    if (pedidoscadastrados == quantidade) {
        printf("Todos pedidos cadastrados!\n");
    }
    do
    {
        printf("Informe o percentual de acréscimo: ");
        scanf("%f", &percentual);
        if (percentual == 0 || percentual > 100)
        {
            printf("Erro, percentual deve ser entre 0 e 100.\n");
        }
    } while (percentual == 0 || percentual > 100);

    for (int i = 0; i < quantidade; i++)
    {
        aplicarAcrescimo(pedido + i, percentual);
    }

    for (int i = 0; i < quantidade; i++)
    {
        printf("\n==== %dº pedido ====\n", i + 1);
        printf("Número do pedido: %d.\n", (pedido + i)->numero);
        printf("Nome: %s.\n", (pedido + i)->cliente);
        printf("Valor do pedido: R$ %.2f.\n", (pedido + i)->valor);
    }
    printf("\n");

    analisarValores(pedido, quantidade, &menor, &maior, &media);
    listarCliente(pedido, quantidade, &media);
    liberarCadastro(pedido, quantidade);
    return 0;
}
