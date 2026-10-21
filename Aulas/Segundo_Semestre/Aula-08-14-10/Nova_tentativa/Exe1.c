#include <stdio.h>
#include <stdlib.h>

typedef enum Estado
{
    DESLIGADO = 1,
    LIGADO = 2
} Estado;

typedef struct Data
{
    int dia;
    int mes;
    int ano;
} Data;

typedef struct Equipamento
{
    int codigo;
    Estado estado;
    Data data;
} Equipamento;

int main()
{
    Equipamento original = {10, DESLIGADO, 01, 10, 2026};
    Equipamento copia = original;
    int opcao;

    do
    {
        printf("Informe o estado do equipamento:\n");
        printf("1 - Desligado.\n");
        printf("2 - Ligado.\n");
        printf("Sua escolha: ");
        scanf("%d", &opcao);
        if (opcao < 1 || opcao > 2)
        {
            printf("Erro, opção inválida!\n");
        }
    } while (opcao < 1 || opcao > 2);

    switch (opcao)
    {
    case DESLIGADO:
        copia.estado = DESLIGADO;
        break;
    case LIGADO:
        copia.estado = LIGADO;
        break;
    default:
        printf("Erro, opção inválida!\n");
        break;
    }

    printf("Informe a última data de revisão:\n");
    printf("Dia: ");
    scanf("%d", &copia.data.dia);
    printf("Mês: ");
    scanf("%d", &copia.data.mes);
    printf("Ano: ");
    scanf("%d", &copia.data.ano);

    printf("\n=== DADOS ORIGINAIS ===\n");
    printf("Código: %d.\n", original.codigo);
    switch (original.estado)
    {
    case 1:
        printf("Estado: %d, desligado.\n", DESLIGADO);
        break;
    case 2:
        printf("Estado: %d, ligado.\n", LIGADO);
        break;
    }
    printf("Data de revisão:\n");
    printf("Dia: %.2d.\n", original.data.dia);
    printf("Mês: %.2d.\n", original.data.mes);
    printf("Ano: %d.\n", original.data.ano);
    printf("\n");

    printf("=== NOVOS DADOS ===\n");
    printf("Código: %d.\n",copia.codigo);
    switch (copia.estado)
    {
    case 1:
        printf("Estado: %d, desligado.\n", DESLIGADO);
        break;
    case 2:
        printf("Estado: %d, ligado.\n", LIGADO);
        break;
    }
    printf("Data de revisão:\n");
    printf("Dia: %.2d.\n", copia.data.dia);
    printf("Mês: %.2d.\n", copia.data.mes);
    printf("Ano: %d.\n", copia.data.ano);
    printf("\n");

    if (original.codigo == copia.codigo && original.estado == copia.estado && original.data.dia == copia.data.dia && original.data.mes == copia.data.mes && original.data.ano == copia.data.ano)
    {
        printf("Os dados são iguais.\n");
    }

    return 0;
}