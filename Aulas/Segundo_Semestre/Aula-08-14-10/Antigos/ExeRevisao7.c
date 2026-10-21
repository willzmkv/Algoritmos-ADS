#include <stdio.h>
#include <stdlib.h>

void limparBuffer(void)
{
    int c;

    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

int main()
{
    int qtdLinhas = 0;
    int qtdColunas = 0;
    int **matriz = NULL;
    int *somaPorLinha = NULL;

    do
    {
        printf("Informe a quantidade de linhas (1 a 5): ");
        scanf("%d", &qtdLinhas);
        if (qtdLinhas < 1 || qtdLinhas > 5)
        {
            printf("Precisa ser de 1 a 5.\n");
        }
    } while (qtdLinhas < 1 || qtdLinhas > 5);
    limparBuffer();

    do
    {
        printf("Informe a quantidade de colunas (1 a 5): ");
        scanf("%d", &qtdColunas);
        if (qtdColunas < 1 || qtdColunas > 5)
        {
            printf("Precisa ser de 1 a 5.\n");
        }
    } while (qtdColunas < 1 || qtdColunas > 5);
    limparBuffer();
    matriz = malloc(qtdLinhas * sizeof(int *));
    if (matriz == NULL)
    {
        printf("Erro ao alocar memória.\n");
        return 1;
    }
    for (int i = 0; i < qtdLinhas; i++)
    {
        matriz[i] = calloc(qtdColunas, sizeof *matriz[i]);
        if (matriz[i] == NULL)
        {
            pprintf("Erro ao alocar memória.\n");
            for (int linhaCriada = 0; linhaCriada < i; linhaCriada++)
            {
                free(matriz[linhaCriada]);
            }
            free(matriz);
            return 1;
        }
    }
    somaPorLinha = calloc(qtdLinhas, sizeof *somaPorLinha);
    if (somaPorLinha == NULL)
    {
        for (int linhaCriada = 0; linhaCriada < qtdLinhas; linhaCriada++)
        {
            free(matriz[linhaCriada]);
        }
        free(matriz);
        return 1;
    }

    printf("Matriz zerada:\n");
    for (int i = 0; i < qtdLinhas; i++)
    {
        for (int j = 0; j < qtdColunas; j++)
        {
            printf("%d", matriz[i][j]);
        }
        printf("\n");
    }
    for (int i = 0; i < qtdLinhas; i++)
    {
        for (int j = 0; j < qtdColunas; j++)
        {
            printf("Valor [%d][%d] entre -100 e 100: ", i, j);
            scanf("%d", &matriz[i][j]);

            if (matriz[i][j] < -100 || matriz[i][j] > 100)
            {
                printf("Valor fora do intervalo permitido.\n");
                free(matriz);
                free(qtdLinhas);
                free(somaPorLinha);
                return 1;
            }
            somaPorLinha[i] += matriz[i][j];
        }
    }
}