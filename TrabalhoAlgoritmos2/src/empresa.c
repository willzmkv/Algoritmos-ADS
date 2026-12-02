#include "empresa.h"
#include "entrada.h"
#include <stdio.h>

void inicializarEmpresa(Empresa *empresa)
{
    if (empresa == NULL)
    {
        return;
    }

    empresa->razaoSocial[0] = '\0';
    empresa->cnpj[0] = '\0';
    empresa->endereco[0] = '\0';
    empresa->cadastrada = 0;
}

// Lê os dados da empresa para evitar repetição entre cadastro e atualização
static void lerDadosEmpresa(Empresa *empresa)
{
    lerTexto("\nDigite a razão social da empresa: ", empresa->razaoSocial, sizeof(empresa->razaoSocial));
    lerTexto("Digite o CNPJ da empresa: ", empresa->cnpj, sizeof(empresa->cnpj));
    lerTexto("Digite o endereço completo da empresa: ", empresa->endereco, sizeof(empresa->endereco));
    empresa->cadastrada = 1;
}

void cadastrarEmpresa(Empresa *empresa)
{
    if (empresa == NULL)
    {
        return;
    }

    if (empresa->cadastrada == 1)
    {
        printf("\nA empresa já está cadastrada. Utilize a opção de atualizar.\n");
        return;
    }

    lerDadosEmpresa(empresa);
    DEBUG_LOG("Empresa cadastrada: %s (%s)", empresa->razaoSocial, empresa->cnpj);
    printf("\nDados da empresa configurados com sucesso!\n");
}

void consultarEmpresa(const Empresa *empresa)
{
    if (empresa == NULL || empresa->cadastrada == 0)
    {
        printf("\nNenhuma empresa cadastrada até o momento.\n");
        return;
    }

    printf("\n--- Dados da Empresa ---\n");
    printf("Razão Social: %s\n", empresa->razaoSocial);
    printf("CNPJ: %s\n", empresa->cnpj);
    printf("Endereço: %s\n", empresa->endereco);
}

void atualizarEmpresa(Empresa *empresa)
{
    if (empresa == NULL)
    {
        return;
    }

    if (empresa->cadastrada == 0)
    {
        printf("\nNenhuma empresa cadastrada. Realize o cadastro primeiro.\n");
        return;
    }

    printf("\n--- Atualizar Dados da Empresa ---\n");
    lerDadosEmpresa(empresa);
    DEBUG_LOG("Empresa atualizada: %s (%s)", empresa->razaoSocial, empresa->cnpj);
    printf("\nDados da empresa atualizados com sucesso!\n");
}

void gerenciarEmpresa(Empresa *empresa)
{
    int escolha = 0;

    if (empresa == NULL)
    {
        return;
    }

    do
    {
        printf("\n=== GERENCIAR EMPRESA ===\n");
        printf("1 - Cadastrar empresa\n");
        printf("2 - Consultar empresa\n");
        printf("3 - Atualizar dados da empresa\n");
        printf("0 - Voltar ao menu principal\n");

        escolha = lerInteiro("Selecione a opção desejada: ", EMP_VOLTAR, EMP_ATUALIZAR);

        switch ((OpcaoEmpresa)escolha)
        {
            case EMP_CADASTRAR:
                cadastrarEmpresa(empresa);
                break;

            case EMP_CONSULTAR:
                consultarEmpresa(empresa);
                break;

            case EMP_ATUALIZAR:
                atualizarEmpresa(empresa);
                break;

            case EMP_VOLTAR:
                break;

            default:
                printf("\nOpção inválida.\n");
                break;
        }
    } while (escolha != EMP_VOLTAR);
}