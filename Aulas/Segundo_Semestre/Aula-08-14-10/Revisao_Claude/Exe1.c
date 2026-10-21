#include <stdio.h>
#include <stdlib.h>

typedef enum Status
{
    DISPONIVEL = 1,
    EMPRESTADO = 2
} Status;

typedef struct Data
{
    int dia;
    int mes;
    int ano;
} Data;

typedef struct Livro
{
    int codigo;
    Status status;
    Data devolucao;
} Livro;

int main()
{
    Livro livro = {5, DISPONIVEL, 10, 12, 2026};
    Livro copia = livro;
    int opcao;

    do
    {
        printf("Informe o status do livro:\n");
        printf("1 - Disponível\n");
        printf("2 - Emprestado\n");
        printf("Sua escolha: ");
        scanf("%d", &opcao);
        if (opcao < 1 || opcao > 2)
        {
            printf("Erro, opção inválida.\n");
        }
    } while (opcao < 1 || opcao > 2);

    copia.status = opcao;

    printf("Informe a data da devolução:\n");
    printf("Dia: ");
    scanf("%d", &copia.devolucao.dia);
    printf("Mês: ");
    scanf("%d", &copia.devolucao.mes);
    printf("Ano: ");
    scanf("%d", &copia.devolucao.ano);

    printf("\n==== REGISTRO ORIGINAL ====\n");
    switch (livro.status)
    {
    case DISPONIVEL:
        printf("Livro disponível.\n");
        break;
    case EMPRESTADO:
        printf("Livro emprestado.\n");
        break;
    default:
        printf("Erro.\n");
        break;
    }
    printf("Data de verificação: %.2d/%.2d/%.4d.\n", livro.devolucao.dia, livro.devolucao.mes, livro.devolucao.ano);
    printf("Código: %d.\n", livro.codigo);

    printf("\n==== REGISTRO COPIA ====\n");
    switch (copia.status)
    {
    case DISPONIVEL:
        printf("Livro disponível.\n");
        printf("Data de verificação: %.2d/%.2d/%.4d.\n", copia.devolucao.dia, copia.devolucao.mes, copia.devolucao.ano);
        break;
    case EMPRESTADO:
        printf("Livro emprestado.\n");
        printf("Data de devolução: %.2d/%.2d/%.4d.\n", copia.devolucao.dia, copia.devolucao.mes, copia.devolucao.ano);
        break;
    default:
        printf("Erro.\n");
        break;
    }
    printf("Código: %d.\n", copia.codigo);

    if (livro.status == copia.status && livro.codigo == copia.codigo &&
        livro.devolucao.dia == copia.devolucao.dia && livro.devolucao.mes == copia.devolucao.mes &&
        livro.devolucao.ano == copia.devolucao.ano)
    {
        printf("Os registros são iguais.\n");
    }
    else
    {
        printf("Os registros são diferentes.\n");
    }

    return 0;
}