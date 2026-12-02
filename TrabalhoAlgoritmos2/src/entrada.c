#include "entrada.h"
#include <stdio.h>
#include <string.h>

void limparBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void lerTexto(const char *mensagem, char *destino, size_t tamanho)
{
    size_t posQuebra = 0;

    if (destino == NULL || tamanho == 0)
    {
        return;
    }

    do
    {
        printf("%s", mensagem);
        if (fgets(destino, (int)tamanho, stdin) == NULL)
        {
            destino[0] = '\0';
            return;
        }

        // Verifica se a quebra de linha coube no vetor para evitar sobra no buffer
        posQuebra = strcspn(destino, "\n");
        if (destino[posQuebra] != '\n')
        {
            limparBuffer();
            printf("Entrada invalida. Texto muito longo (maximo %zu caracteres).\n", tamanho - 1);
            destino[0] = '\0';
        }
        else
        {
            destino[posQuebra] = '\0';
            if (strlen(destino) == 0)
            {
                printf("Entrada invalida. Este campo nao pode ser vazio.\n");
            }
        }
    } while (strlen(destino) == 0);
}

int lerInteiro(const char *mensagem, int min, int max)
{
    int valor = 0;
    int entradaValida = 0;

    do
    {
        printf("%s", mensagem);
        entradaValida = scanf("%d", &valor);
        limparBuffer();

        if (entradaValida != 1 || valor < min || valor > max)
        {
            printf("Entrada invalida. Digite um inteiro entre %d e %d.\n", min, max);
        }
    } while (entradaValida != 1 || valor < min || valor > max);

    return valor;
}

double lerReal(const char *mensagem, double min, double max, int minInclusivo)
{
    double valor = 0.0;
    int entradaValida = 0;
    int foraDoLimite = 0;

    do
    {
        printf("%s", mensagem);
        entradaValida = scanf("%lf", &valor);
        limparBuffer();

        if (minInclusivo == 1)
        {
            foraDoLimite = (valor < min || valor > max);
        }
        else
        {
            foraDoLimite = (valor <= min || valor > max);
        }

        if (entradaValida != 1 || foraDoLimite)
        {
            if (minInclusivo == 1)
            {
                printf("Entrada invalida. Digite um valor entre %.2f e %.2f.\n", min, max);
            }
            else
            {
                printf("Entrada invalida. Digite um valor maior que %.2f e ate %.2f.\n", min, max);
            }
        }
    } while (entradaValida != 1 || foraDoLimite);

    return valor;
}

int lerConfirmacao(const char *mensagem)
{
    char resposta = '\0';
    int entradaValida = 0;

    do
    {
        printf("%s", mensagem);
        entradaValida = scanf(" %c", &resposta);
        limparBuffer();

        if (entradaValida != 1 ||
            (resposta != 'S' && resposta != 's' && resposta != 'N' && resposta != 'n'))
        {
            printf("Leitura invalida. Digite apenas S ou N.\n");
        }
    } while (entradaValida != 1 ||
             (resposta != 'S' && resposta != 's' && resposta != 'N' && resposta != 'n'));

    return (resposta == 'S' || resposta == 's');
}