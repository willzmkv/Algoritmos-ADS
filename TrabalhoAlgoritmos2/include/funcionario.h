#ifndef FUNCIONARIO_H
#define FUNCIONARIO_H

#include "config.h"
#include "contracheque.h"

typedef struct Funcionario
{
    int matricula;
    char nome[TAM_NOME];
    char dataNascimento[TAM_DATA];
    char cargo[TAM_CARGO];
    int dependentes;
    double valorHora;
    Contracheque *contracheques;
    int qtdContracheques;
    int capContracheques;
} Funcionario;

// Aloca o vetor inicial de funcionários
int inicializarFuncionarios(Funcionario **lista, int *quantidade, int *capacidade);

// Busca um funcionário pela matrícula e retorna o índice ou -1 se não existir
int buscarFuncionarioPorMatricula(const Funcionario *lista, int quantidade, int matricula);

// Cadastra um novo funcionário
void cadastrarFuncionario(Funcionario **lista, int *quantidade, int *capacidade);

// Lista todos os funcionários
void listarFuncionarios(const Funcionario *lista, int quantidade);

// Consulta um funcionário
void consultarFuncionario(const Funcionario *lista, int quantidade);

// Altera os dados de um funcionário
void alterarFuncionario(Funcionario *lista, int quantidade);

// Exclui um funcionário e libera seus contracheques
void excluirFuncionario(Funcionario *lista, int *quantidade);

// Libera todos os contracheques e o vetor de funcionários
void liberarTodosFuncionarios(Funcionario **lista, int *quantidade, int *capacidade);

#endif