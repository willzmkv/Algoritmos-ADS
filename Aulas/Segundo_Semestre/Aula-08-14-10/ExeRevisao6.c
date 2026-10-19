#include <stdio.h>
#include <stdlib.h>

int criarVetor(int **v, const int n)
{
    if (v == NULL)
    {
        printf("Erro ao alocar memória.\n");
        return 1;
    }
    *v = malloc(n * (sizeof(int)));
    if (*v == NULL)
    {
        printf("Erro ao alocar memória.\n");
        return 1;
    }
    return 0;
}

int main()
{
    int *v = NULL;
    int n = 0;
    int k = 0;

    do
    {
        printf("Informe a quantidade inicial (Entre 1 a 20): ");
        scanf("%d", &n);
        if (n < 1 || n > 20)
        {
            printf("Erro: Precisa ser de 1 a 20.\n");
        }
    } while (n < 1 || n > 20);

    if (criarVetor(&v, n) == 1)
    {
        printf("Erro na operação.\n");
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        do
        {
            printf("Informe o %dº valor: ", i + 1);
            scanf("%d", (v + i));
            if (*(v + i) < -100 || *(v + i) > 100)
            {
                printf("Erro: Deve estar entre -100 e 100.\n");
            }
        } while (*(v + i) < -100 || *(v + i) > 100);
    }
    do
    {
        printf("Informe um valor complementar de 1 a 20: ");
        scanf("%d", &k);
        if (k < 1 || k > 20)
        {
            printf("Erro: Valor deve ser entre 1 a 20.\n");
        }
    } while (k < 1 || k > 20);

    int *vetorTemp = realloc(v, (n + k) * sizeof(int));
    if (vetorTemp == NULL)
    {
        printf("Erro ao redimensionar.\n");
        free(v);
        return 1;
    }
    v = vetorTemp;

    for (int i = n; i < (n + k); i++)
    {
        do
        {
            printf("Informe o %dº valor: ", i + 1);
            scanf("%d", (v + i));
            if (*(v + i) < -100 || *(v + i) > 100)
            {
                printf("Erro: Deve estar entre -100 e 100.\n");
            }
        } while (*(v + i) < -100 || *(v + i) > 100);
    }

    for (int i = 0; i < (n + k); i++)
    {
        printf("%dº valor: %d.\n", i + 1, *(v + i));
    }

    int soma = 0;
    for (int i = 0; i < (n + k); i++)
    {
        soma += *(v + i);
    }
    float media = soma / (n + k);
    printf("A média é de %.2f.\n", media);
    free(v);
    
    return 0;
}
