#include <stdio.h>
#include <stdlib.h>

#define TAM 5

void operacoes(const int *array, int tamanho, int *soma, int *menor, int *maior)
{
    if (array == NULL || soma == NULL || menor == NULL || maior == NULL)
    {
        return;
    }
    *soma = 0;
    for (int i = 0; i < tamanho; i++)
    {
        *soma += *(array + i);
    }
    printf("Valor somado: %d.\n", *soma);
    *menor = *(array);

    for (int i = 1; i < tamanho; i++)
    {
        if (*(array + i) < *menor)
        {
            *menor = *(array + i);
        }
    }
    printf("Menor valor: %d.\n", *menor);
    *maior = *(array);

    for (int i = 1; i < tamanho; i++)
    {
        if (*(array + i) > *maior)
        {
            *maior = *(array + i);
        }
    }
    printf("Maior valor: %d.\n", *maior);
}

void inverter(int *array, int tamanho)
{
    if (array == NULL) {
        return;
    }
    int *inicio = array;
    int *fim = array + (tamanho - 1);
    while (inicio < fim)
    {
        int auxiliar = *inicio;
        *inicio = *fim;
        *fim = auxiliar;
        inicio++;
        fim--;
    }
    for (int i = 0; i < tamanho; i++)
    {
        printf("%dº invertido: %d.\n", i + 1, *(array + i));
    }
}

int main()
{
    int vetor[TAM];
    int soma;
    int menor;
    int maior;

    for (int i = 0; i < TAM; i++)
    {
        do
        {
            printf("Informe o %dº valor entre -100 e 100: ", i + 1);
            scanf("%d", (vetor + i));
            if (*(vetor + i) < -100 || *(vetor + i) > 100)
            {
                printf("Erro, precisa estar entre -100 e 100.\n");
            }
        } while (*(vetor + i) < -100 || *(vetor + i) > 100);
    }

    operacoes(vetor, sizeof(vetor) / sizeof(vetor[0]), &soma, &menor, &maior);
    inverter(vetor, sizeof(vetor) / sizeof(vetor[0]));

    return 0;
}
