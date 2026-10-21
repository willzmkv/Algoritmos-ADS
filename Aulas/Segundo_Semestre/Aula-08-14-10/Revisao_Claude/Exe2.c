#include <stdio.h>
#include <stdlib.h>

void tentarAlterar(int valor)
{
    valor = 999;
    printf("Valor alterado na cópia: %d.\n", valor);
}

void ordenar(int *a, int *b)
{
    if (a == NULL || b == NULL)
    {
        return;
    }
    if (*a > *b)
    {
        int aux = *a;
        *a = *b;
        *b = aux;
    }
    printf("Valores ordenados: %d, %d.\n", *a, *b);
}

void calcular(int a, int b, int *soma, int *produto)
{
    if (soma == NULL || produto == NULL)
    {
        return;
    }
    *soma = a + b;
    *produto = a * b;
}

int main()
{
    int a;
    int b;
    int soma;
    int produto;

    do
    {
        printf("Informe o primeiro valor (Entre -100 e 100): ");
        scanf("%d", &a);
        if (a < -100 || a > 100)
        {
            printf("Erro, intervalo deve ser de -100 a 100.\n");
        }
    } while (a < -100 || a > 100);

    do
    {
        printf("Informe o segundo valor (Entre -100 e 100): ");
        scanf("%d", &b);
        if (b < -100 || b > 100)
        {
            printf("Erro, intervalo deve ser de -100 a 100.\n");
        }
    } while (b < -100 || b > 100);

    tentarAlterar(a);
    printf("Valor original: %d.\n", a);
    ordenar(&a, &b);
    calcular(a, b, &soma, &produto);
    printf("Valores somados de %d e %d: %d.\n", a, b, soma);
    printf("Produto dos valores %d e %d: %d.\n", a, b, produto);
    printf("Endereço de &a: %p.\n", (void *)&a);
    int *p = &a;
    printf("Conteúdo do ponteiro P para A: %p.\n", (void *)p);
    printf("Endereço de P: %p.\n", (void *)&p);
    printf("Tamanho de A: %zu bytes.\n", sizeof(a));
    printf("Tamanho de P: %zu bytes.\n", sizeof(p));
    return 0;
}

//&a coincide com p, porque p guarda o endereço de a.