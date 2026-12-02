#include "funcionario.h"
#include "entrada.h"
#include <stdio.h>
#include <stdlib.h>

int inicializarFuncionarios(Funcionario **lista, int *quantidade, int *capacidade)
{
    if (lista == NULL || quantidade == NULL || capacidade == NULL)
    {
        return 0;
    }

    *lista = calloc(CAPACIDADE_INICIAL_FUNC, sizeof(Funcionario));
    if (*lista == NULL)
    {
        printf("Erro: falha ao alocar memória inicial para funcionários.\n");
        return 0;
    }

    *quantidade = 0;
    *capacidade = CAPACIDADE_INICIAL_FUNC;
    DEBUG_LOG("Vetor de funcionários inicializado com capacidade %d", *capacidade);
    return 1;
}

int buscarFuncionarioPorMatricula(const Funcionario *lista, int quantidade, int matricula)
{
    if (lista == NULL)
    {
        return -1;
    }

    for (int i = 0; i < quantidade; i++)
    {
        if (lista[i].matricula == matricula)
        {
            return i;
        }
    }

    return -1;
}

static void exibirDadosFuncionario(const Funcionario *f)
{
    printf("Matrícula: %d\n", f->matricula);
    printf("Nome: %s\n", f->nome);
    printf("Data de Nascimento: %s\n", f->dataNascimento);
    printf("Cargo: %s\n", f->cargo);
    printf("Dependentes: %d\n", f->dependentes);
    printf("Valor da Hora: R$ %.2f\n", f->valorHora);
    printf("Contracheques processados: %d\n", f->qtdContracheques);
}

void cadastrarFuncionario(Funcionario **lista, int *quantidade, int *capacidade)
{
    Funcionario novo;
    int matricula = 0;

    if (lista == NULL || quantidade == NULL || capacidade == NULL)
    {
        return;
    }

    printf("\n--- Cadastrar Funcionário ---\n");

    do
    {
        matricula = lerInteiro("Digite a matrícula do funcionário: ", 1, 999999);
        if (buscarFuncionarioPorMatricula(*lista, *quantidade, matricula) >= 0)
        {
            printf("Erro: já existe um funcionário cadastrado com a matrícula %d.\n", matricula);
            if (!lerConfirmacao("Deseja tentar outra matrícula? (S/N): "))
            {
                return;
            }
            matricula = -1;
        }
    } while (matricula < 1);

    if (*quantidade == *capacidade)
    {
        int novaCapacidade = PROXIMA_CAPACIDADE(*capacidade);
        Funcionario *temporario = realloc(*lista, (size_t)novaCapacidade * sizeof(Funcionario));
        if (temporario == NULL)
        {
            printf("Erro: falha ao expandir memória para funcionários.\n");
            return;
        }
        *lista = temporario;
        *capacidade = novaCapacidade;
        DEBUG_LOG("Capacidade de funcionários expandida para %d", *capacidade);
    }

    novo.matricula = matricula;
    lerTexto("Digite o nome completo do funcionário: ", novo.nome, sizeof(novo.nome));
    lerTexto("Digite a data de nascimento: ", novo.dataNascimento, sizeof(novo.dataNascimento));
    lerTexto("Digite o cargo do funcionário: ", novo.cargo, sizeof(novo.cargo));
    novo.dependentes = lerInteiro("Digite o número de dependentes: ", 0, MAX_DEPENDENTES);
    novo.valorHora = lerReal("Digite o valor da hora trabalhada: R$ ", 0.0, MAX_VALOR_HORA, 0);
    novo.contracheques = NULL;
    novo.qtdContracheques = 0;
    novo.capContracheques = 0;

    (*lista)[*quantidade] = novo;
    (*quantidade)++;
    DEBUG_LOG("Funcionário matrícula %d cadastrado (total=%d)", novo.matricula, *quantidade);
    printf("\nFuncionário cadastrado com sucesso!\n");
}

void listarFuncionarios(const Funcionario *lista, int quantidade)
{
    if (lista == NULL || quantidade == 0)
    {
        printf("\nNenhum funcionário cadastrado até o momento.\n");
        return;
    }

    printf("\n--- Lista de Funcionários (%d) ---\n", quantidade);
    for (int i = 0; i < quantidade; i++)
    {
        printf("----------------------------------------\n");
        exibirDadosFuncionario(&lista[i]);
    }
    printf("----------------------------------------\n");
}

void consultarFuncionario(const Funcionario *lista, int quantidade)
{
    int matricula = 0;
    int indice = -1;

    if (lista == NULL || quantidade == 0)
    {
        printf("\nNenhum funcionário cadastrado até o momento.\n");
        return;
    }

    matricula = lerInteiro("\nDigite a matrícula do funcionário para consulta: ", 1, 999999);
    indice = buscarFuncionarioPorMatricula(lista, quantidade, matricula);

    if (indice < 0)
    {
        printf("\nFuncionário com matrícula %d não encontrado.\n", matricula);
        return;
    }

    printf("\n--- Dados do Funcionário ---\n");
    exibirDadosFuncionario(&lista[indice]);
}

void alterarFuncionario(Funcionario *lista, int quantidade)
{
    int matricula = 0;
    int indice = -1;
    int escolha = 0;
    Funcionario *f = NULL;

    if (lista == NULL || quantidade == 0)
    {
        printf("\nNenhum funcionário cadastrado até o momento.\n");
        return;
    }

    matricula = lerInteiro("\nDigite a matrícula do funcionário para alterar: ", 1, 999999);
    indice = buscarFuncionarioPorMatricula(lista, quantidade, matricula);

    if (indice < 0)
    {
        printf("\nFuncionário com matrícula %d não encontrado.\n", matricula);
        return;
    }

    f = &lista[indice];

    do
    {
        printf("\n--- Alterar Funcionário (Matrícula %d) ---\n", f->matricula);
        exibirDadosFuncionario(f);
        printf("\nO que deseja alterar?\n");
        printf("1 - Nome completo\n");
        printf("2 - Data de nascimento\n");
        printf("3 - Cargo\n");
        printf("4 - Número de dependentes\n");
        printf("5 - Valor da hora\n");
        printf("6 - Todos os dados\n");
        printf("0 - Voltar\n");

        escolha = lerInteiro("Selecione a opção desejada: ", 0, 6);

        switch (escolha)
        {
        case 1:
            lerTexto("Digite o novo nome completo: ", f->nome, sizeof(f->nome));
            printf("\nNome atualizado com sucesso!\n");
            break;
        case 2:
            lerTexto("Digite a nova data de nascimento: ", f->dataNascimento, sizeof(f->dataNascimento));
            printf("\nData de nascimento atualizada com sucesso!\n");
            break;
        case 3:
            lerTexto("Digite o novo cargo: ", f->cargo, sizeof(f->cargo));
            printf("\nCargo atualizado com sucesso!\n");
            break;
        case 4:
            f->dependentes = lerInteiro("Digite o novo número de dependentes: ", 0, MAX_DEPENDENTES);
            printf("\nNúmero de dependentes atualizado com sucesso!\n");
            break;
        case 5:
            f->valorHora = lerReal("Digite o novo valor da hora trabalhada: R$ ", 0.0, MAX_VALOR_HORA, 0);
            printf("\nValor da hora atualizado com sucesso!\n");
            break;
        case 6:
            lerTexto("Digite o novo nome completo: ", f->nome, sizeof(f->nome));
            lerTexto("Digite a nova data de nascimento: ", f->dataNascimento, sizeof(f->dataNascimento));
            lerTexto("Digite o novo cargo: ", f->cargo, sizeof(f->cargo));
            f->dependentes = lerInteiro("Digite o novo número de dependentes: ", 0, MAX_DEPENDENTES);
            f->valorHora = lerReal("Digite o novo valor da hora trabalhada: R$ ", 0.0, MAX_VALOR_HORA, 0);
            printf("\nTodos os dados foram atualizados com sucesso!\n");
            break;
        case 0:
            break;
        default:
            printf("\nOpção inválida.\n");
            break;
        }
    } while (escolha != 0);

    DEBUG_LOG("Dados do funcionário matrícula %d alterados", f->matricula);
}

void excluirFuncionario(Funcionario *lista, int *quantidade)
{
    int matricula = 0;
    int indice = -1;

    if (lista == NULL || quantidade == NULL || *quantidade == 0)
    {
        printf("\nNenhum funcionário cadastrado até o momento.\n");
        return;
    }

    matricula = lerInteiro("\nDigite a matrícula do funcionário para excluir: ", 1, 999999);
    indice = buscarFuncionarioPorMatricula(lista, *quantidade, matricula);

    if (indice < 0)
    {
        printf("\nFuncionário com matrícula %d não encontrado.\n", matricula);
        return;
    }

    printf("\n--- Dados do Funcionário Selecionado ---\n");
    exibirDadosFuncionario(&lista[indice]);

    if (!lerConfirmacao("\nConfirma a exclusão deste funcionário e de seus contracheques? (S/N): "))
    {
        printf("\nExclusão cancelada.\n");
        return;
    }

    liberarContracheques(&lista[indice].contracheques, &lista[indice].qtdContracheques, &lista[indice].capContracheques);

    for (int i = indice; i < *quantidade - 1; i++)
    {
        lista[i] = lista[i + 1];
    }

    (*quantidade)--;
    lista[*quantidade].contracheques = NULL;
    lista[*quantidade].qtdContracheques = 0;
    lista[*quantidade].capContracheques = 0;

    DEBUG_LOG("Funcionário matrícula %d excluído (restantes=%d)", matricula, *quantidade);
    printf("\nFuncionário excluído com sucesso!\n");
}

void liberarTodosFuncionarios(Funcionario **lista, int *quantidade, int *capacidade)
{
    if (lista == NULL || quantidade == NULL || capacidade == NULL)
    {
        return;
    }

    if (*lista != NULL)
    {
        for (int i = 0; i < *quantidade; i++)
        {
            liberarContracheques(&(*lista)[i].contracheques, &(*lista)[i].qtdContracheques, &(*lista)[i].capContracheques);
        }

        DEBUG_LOG("Liberando vetor de funcionários (quantidade=%d, capacidade=%d)", *quantidade, *capacidade);
        free(*lista);
        *lista = NULL;
    }

    *quantidade = 0;
    *capacidade = 0;
}