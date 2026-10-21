#include <stdio.h>
#include <stdlib.h>

void tentarAlterar(int valor)
{
    valor = 999;
    printf("Valor da cópia: %d.\n", valor);
}

void ordernar(int *a, int *b)
{
    if (a == NULL || b == NULL)
    {
        return;
    }

    if (*a > *b)
    {
        int aux = *b;
        *b = *a;
        *a = aux;
    }
    printf("Valores ordenados.\n");
    printf("%d, %d.\n", *a, *b);
}

void calcular(int a, int b, int *soma, int *produto)
{
    if (soma == NULL || produto == NULL)
    {
        return;
    }
    *soma = a + b;
    *produto = a * b;
    printf("Soma dos valores: %d.\n", *soma);
    printf("Produto dos valores: %d.\n", *produto);
}

int main()
{
    int v1;
    int v2;
    int soma = 0;
    int produto = 0;

    do
    {
        printf("Informe o primeiro valor: ");
        scanf("%d", &v1);
        if (v1 < -100 || v1 > 100)
        {
            printf("Erro, deve ser entre -100 e 100.\n");
        }
    } while (v1 < -100 || v1 > 100);

    do
    {
        printf("Informe o segundo valor: ");
        scanf("%d", &v2);
        if (v2 < -100 || v2 > 100)
        {
            printf("Erro, deve ser entre -100 e 100.\n");
        }
    } while (v2 < -100 || v2 > 100);
    tentarAlterar(v1);
    ordernar(&v1, &v2);
    calcular(v1, v2, &soma, &produto);
    int *p = &v1;
    printf("Endereço de a: %p.\n", (void *)&v1);
    printf("Endereço de p para a: %p.\n", (void *)p);
    printf("Endereço de p: %p.\n", (void *)&p);
    printf("Tamanho de A: %zu btyes.\n", sizeof(v1));
    printf("Tamanho de P: %zu bytes.\n", sizeof(p));

    return 0;
}