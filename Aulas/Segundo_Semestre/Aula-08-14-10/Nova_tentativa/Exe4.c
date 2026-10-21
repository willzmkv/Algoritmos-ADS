#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

int tamanhoString(char *string)
{
    if (string == NULL)
    {
        return 0;
    }
    int contador = 0;
    while (*string != '\0')
    {
        contador++;
        string++;
    }
    return contador;
}

int contarVogais(char *string)

{
    if (string == NULL)
    {
        return 0;
    }
    int contador = 0;
    while (*string != '\0')
    {
        switch (*string)
        {
        case 'a':
        case 'A':
        case 'e':
        case 'E':
        case 'i':
        case 'I':
        case 'o':
        case 'O':
        case 'u':
        case 'U':
            contador++;
        }
        string++;
    }
    return contador;
}

void copiarTexto(char *string, char *copia)
{
    if (string == NULL || copia == NULL)
    {
        return;
    }
    while (*string != '\0')
    {
        *copia = *string;
        string++;
        copia++;
    }
    *copia = '\0';
}

void converterMaiusculas(char *copia)
{
    if (copia == NULL)
    {
        return;
    }
    while (*copia != '\0')
    {
        *copia = toupper(*copia);
        copia++;
    }
}

int main()
{
    char string[80];
    printf("Informe algo de até 79 caracteres: ");
    fgets(string, sizeof(string), stdin);
    string[strcspn(string, "\n")] = '\0';

    int tamanho = tamanhoString(string);
    printf("Quantidade de caracteres: %d.\n", tamanho);

    int qtdVogais = contarVogais(string);
    printf("Quantidade de vogais: %d.\n", qtdVogais);

    char *copia = malloc((tamanho + 1) * sizeof(char));
    if (copia == NULL)
    {
        printf("Erro ao alocar memória.\n");
        return 1;
    }
    copiarTexto(string, copia);
    converterMaiusculas(copia);
    printf("Texto original: %s.\n", string);
    printf("Texto da cópia: %s.\n", copia);
    free(copia);
    return 0;
}