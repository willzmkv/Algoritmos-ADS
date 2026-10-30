#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAM 5

typedef enum StatusPedido
{
    RECEBIDO = 1,
    EM_PREPARACAO,
    ENVIADO,
    ENTREGUE,
    CANCELADO
} StatusPedido;

typedef struct Pedido
{
    int numero;
    char cliente[50];
    char telefone[20];
    float valor;
    StatusPedido status;
} Pedido;

void limparBuffer()
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

int main()
{
    Pedido pedido[TAM];
    int opcao;
    StatusPedido status;
    float somaTotal;

    for (int i = 0; i < TAM; i++)
    {
        do
        {
            printf("Informe o número do %dº pedido: ", i + 1);
            scanf("%d", &pedido[i].numero);
            if (pedido[i].numero <= 0)
            {
                printf("Erro, número do pedido deve ser positivo.\n");
            }
        } while (pedido[i].numero <= 0);
        limparBuffer();

        do
        {
            printf("Informe o nome do %dº cliente: ", i + 1);
            fgets(pedido[i].cliente, (sizeof(pedido[i].cliente)), stdin);
            pedido[i].cliente[strcspn(pedido[i].cliente, "\n")] = '\0';
            if (strlen(pedido[i].cliente) == 0 || strlen(pedido[i].cliente) > 49)
            {
                printf("Erro, nome deve possuir até 49 caracteres.\n");
            }
        } while (strlen(pedido[i].cliente) == 0 || strlen(pedido[i].cliente) > 49);

        do
        {
            printf("Informe o telefone do %dº cliente: ", i + 1);
            fgets(pedido[i].telefone, (sizeof(pedido[i].telefone)), stdin);
            pedido[i].telefone[strcspn(pedido[i].telefone, "\n")] = '\0';
            if (strlen(pedido[i].telefone) == 0 || strlen(pedido[i].telefone) > 19)
            {
                printf("Erro, telefone deve possuir até 19 caracteres.\n");
            }
        } while (strlen(pedido[i].telefone) == 0 || strlen(pedido[i].telefone) > 19);

        do
        {
            printf("Informe o valor do %dº pedido: ", i + 1);
            scanf("%f", &pedido[i].valor);
            if (pedido[i].valor <= 0.0f)
            {
                printf("Erro, valor deve ser superior a zero.\n");
            }
        } while (pedido[i].valor <= 0.0f);
        limparBuffer();

        do
        {
            printf("Informe o status do %dº pedido:\n", i + 1);
            printf("1 - Recebido\n");
            printf("2 - Em preparação\n");
            printf("3 - Enviado\n");
            printf("4 - Entregue\n");
            printf("5 - Cancelado\n");
            printf("Sua escolha: ");
            scanf("%d", &opcao);
            if (opcao < 1 || opcao > 5)
            {
                printf("Erro, opção inválida.\n");
            }
        } while (opcao < 1 || opcao > 5);
        pedido[i].status = opcao;
        limparBuffer();
    }

    printf("\n==== PEDIDOS CADASTRADOS ====\n");
    for (int i = 0; i < TAM; i++)
    {
        printf("\n");
        printf("Número do %dº pedido: %d.\n", i + 1, pedido[i].numero);
        printf("Nome do %dº cliente: %s.\n", i + 1, pedido[i].cliente);
        printf("Telefone do %dº cliente: %s.\n", i + 1, pedido[i].telefone);
        printf("Valor do %dº pedido: R$ %.2f.\n", i + 1, pedido[i].valor);
        printf("Status do %dº pedido:\n", i + 1);
        switch (pedido[i].status)
        {
        case RECEBIDO:
            printf("Pedido recebido.\n");
            break;
        case EM_PREPARACAO:
            printf("Pedido em preparação.\n");
            break;
        case ENVIADO:
            printf("Pedido enviado.\n");
            break;
        case ENTREGUE:
            printf("Pedido entregue.\n");
            break;
        case CANCELADO:
            printf("Pedido cancelado.\n");
            break;
        default:
            printf("Erro.\n");
        }
    }
    somaTotal = 0;
    for (int i = 0; i < TAM; i++)
    {
        if (pedido[i].status == ENTREGUE)
        {
            somaTotal += pedido[i].valor;
        }
    }
    printf("Valores somados: R$ %.2f.\n", somaTotal);

    return 0;
}