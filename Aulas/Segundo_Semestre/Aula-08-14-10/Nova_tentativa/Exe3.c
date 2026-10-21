#include <stdio.h>
#include <stdlib.h>

#define TAM 5

void passarValores(const int valores[], const int tamanho, int *somaTotal, int *menorValor, int *maiorValor)
{
    if (somaTotal == NULL || maiorValor == NULL || menorValor == NULL)
    {
        return;
    }
    *somaTotal = 0;
    for (int i = 0; i < tamanho; i++)
    {
        *somaTotal += *(valores + i);
    }
    printf("Valores somados: %d.\n", *somaTotal);
    *menorValor = *(valores);
    for (int i = 1; i < tamanho; i++)
    {
        if (*(valores + i) < *menorValor)
        {
            *menorValor = *(valores + i);
        }
    }
    *maiorValor = *(valores);
    for (int i = 1; i < tamanho; i++)
    {
        if (*(valores + i) > *maiorValor)
        {
            *maiorValor = *(valores + i);
        }
    }
    printf("Maior valor: %d.\n", *maiorValor);
    printf("Menor valor: %d.\n", *menorValor);
}

void inverterValores(int *valores, const int tamanho)
{
    if (valores == NULL)
    {
        return;
    }
    int *inicio = valores;
    int *fim = valores + (tamanho - 1);
    while (inicio < fim)
    {
        int auxiliar = *inicio;
        *inicio = *fim;
        *fim = auxiliar;
        inicio++;
        fim--;
    }
}
void exibirValores(int *valores, const int tamanho)
{
    if (valores == NULL)
    {
        return;
    }
    for (int i = 0; i < tamanho; i++)
    {
        printf("%dº valor: %d.\n", i + 1, *(valores + i));
    }
}
int main()
{
    int valores[TAM];
    int somaTotal = 0;
    int menorValor;
    int maiorValor;
    for (int i = 0; i < TAM; i++)
    {
        do
        {
            printf("Informe o %dº valor: ", i + 1);
            scanf("%d", &valores[i]);
            if (valores[i] < -100 || valores[i] > 100)
            {
                printf("Erro: Intervalo deve estar entre -100 e 100.\n");
            }
        } while (valores[i] < -100 || valores[i] > 100);
    }
    passarValores(valores, (sizeof(valores) / sizeof(valores[0])), &somaTotal, &menorValor, &maiorValor);
    inverterValores(valores, (sizeof(valores) / sizeof(valores[0])));
    exibirValores(valores, (sizeof(valores) / sizeof(valores[0])));

    return 0;
}