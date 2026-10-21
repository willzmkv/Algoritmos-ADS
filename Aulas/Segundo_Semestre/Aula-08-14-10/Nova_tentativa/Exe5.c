#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TAM 3

typedef struct Aluno
{
    int matricula;
    char nome[50];
    float media;
} Aluno;

void limparBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

int checarMatricula(Aluno *aluno, int tamanho, int matricula)
{
    if (aluno == NULL)
    {
        return 0;
    }
    for (int i = 0; i < tamanho; i++)
    {

        if (aluno[i].matricula == matricula)
        {
            return 1;
        }
    }
    return 0;
}

void cadastrarAlunos(Aluno *aluno, Aluno *turma, int quantidade)
{
    if (aluno == NULL)
    {
        return;
    }
    do
    {
        printf("Informe a matrícula do aluno: ");
        scanf("%d", &aluno->matricula);
        if (aluno->matricula <= 0)
        {
            printf("Erro, matrícula deve ser positiva.\n");
        }
        if (checarMatricula(turma, quantidade, aluno->matricula) == 1)
        {
            printf("Erro: Matrícula já existente.\n");
        }
    } while ((aluno->matricula < 0) || (checarMatricula(turma, quantidade, aluno->matricula) == 1));

    limparBuffer();

    printf("Informe o nome do aluno: ");
    fgets(aluno->nome, sizeof(aluno->nome), stdin);
    aluno->nome[strcspn(aluno->nome, "\n")] = '\0';

    do
    {
        printf("Informe a média do aluno: ");
        scanf("%f", &aluno->media);
        if (aluno->media < 0 || aluno->media > 10.0f)
        {
            printf("Erro, média deve estar entre 0 e 10.\n");
        }
    } while (aluno->media < 0 || aluno->media > 10.0f);

    limparBuffer();
}

void exibirAluno(Aluno aluno)
{
    printf("Matrícula: %d.\n", aluno.matricula);
    printf("Nome: %s.\n", aluno.nome);
    printf("Média: %.2f.\n", aluno.media);
}

void exibirTurma(const Aluno *turma, int quantidade)
{
    for (int i = 0; i < quantidade; i++)
    {
        exibirAluno(turma[i]);
    }
}

float mediaTurma(const Aluno *turma, int quantidade)
{
    if (turma == NULL)
    {
        return 0;
    }
    if (quantidade == 0)
    {
        return 0;
    }
    float soma = 0;
    for (int i = 0; i < (quantidade - 1); i++)
    {
        soma += turma[i].media;
    }
    return (soma / quantidade);
}

int contarAprovados(const Aluno *turma, int quantidade)
{
    if (turma == NULL)
    {
        return 0;
    }
    int contador = 0;
    for (int i = 0; i < quantidade; i++)
    {
        if (turma[i].media >= 7.0f)
        {
            contador++;
        }
    }
    return contador;
}

void listarAprovados(const Aluno *turma, int quantidade)
{
    if (turma == NULL)
    {
        return;
    }
    for (int i = 0; i < quantidade; i++)
    {
        if (turma[i].media >= 7.0f)
        {
            exibirAluno(turma[i]);
        }
    }
}

int pesquisarMatricula(const Aluno *turma, int quantidade, int matricula)
{
    if (turma == NULL)
    {
        return -1;
    }
    for (int i = 0; i < quantidade; i++)
    {
        if (turma[i].matricula == matricula)
        {
            return i;
        }
    }
    return -1;
}

int indiceMaiorMedia(const Aluno *turma, int quantidade)
{
    if (turma == NULL || quantidade <= 0)
    {
        return -1;
    }
    int indiceMaior = 0;
    for (int i = 1; i < quantidade; i++)
    {
        if (turma[i].media > turma[indiceMaior].media)
        {
            indiceMaior = i;
        }
    }
    return indiceMaior;
}

int main()
{
    Aluno turma[TAM];

    for (int i = 0; i < TAM; i++)
    {
        printf("Cadastro do %d aluno:\n", i + 1);
        cadastrarAlunos(&turma[i], turma, i);
    }
    exibirTurma(turma, TAM);
    printf("Média da turma: %.2f\n", mediaTurma(turma, TAM));

    printf("Aprovados: %d\n", contarAprovados(turma, TAM));
    listarAprovados(turma, TAM);

    int indiceMaior = indiceMaiorMedia(turma, TAM);
    printf("Aluno com maior média:\n");
    exibirAluno(turma[indiceMaior]);

    int matriculaBuscada;
    printf("Informe a matrícula a pesquisar: ");
    scanf("%d", &matriculaBuscada);
    limparBuffer();

    int indice = pesquisarMatricula(turma, TAM, matriculaBuscada);
    if (indice == -1)
    {
        printf("Matrícula não encontrada.\n");
    }
    else
    {
        exibirAluno(turma[indice]);
    }

    return 0;
}