#ifndef EMPRESA_H
#define EMPRESA_H

#include "config.h"

typedef struct Empresa
{
    char razaoSocial[TAM_RAZAO_SOCIAL];
    char cnpj[TAM_CNPJ];
    char endereco[TAM_ENDERECO];
    int cadastrada;
} Empresa;

typedef enum OpcaoEmpresa
{
    EMP_VOLTAR = 0,
    EMP_CADASTRAR,
    EMP_CONSULTAR,
    EMP_ATUALIZAR
} OpcaoEmpresa;

// Zera os dados iniciais
void inicializarEmpresa(Empresa *empresa);

// Faz o primeiro cadastro
void cadastrarEmpresa(Empresa *empresa);

// Exibe os dados da empresa
void consultarEmpresa(const Empresa *empresa);

// Atualiza os dados de uma empresa já cadastrada
void atualizarEmpresa(Empresa *empresa);

// Controla o submenu
void gerenciarEmpresa(Empresa *empresa);

#endif