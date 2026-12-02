#include "config.h"
#include "empresa.h"
#include "entrada.h"
#include "funcionario.h"
#include "relatorios.h"
#include <stdio.h>

typedef enum OpcaoMenu
{
    OP_SAIR = 0,
    OP_EMPRESA,
    OP_CADASTRAR_FUNC,
    OP_LISTAR_FUNC,
    OP_CONSULTAR_FUNC,
    OP_ALTERAR_FUNC,
    OP_EXCLUIR_FUNC,
    OP_PROCESSAR_FOLHA,
    OP_EMITIR_CONTRACHEQUE,
    OP_RELATORIO_MENSAL
} OpcaoMenu;

static int exibirMenuPrincipal(void)
{
    printf("\n============================================================\n");
    printf("                 PROGRAMA FOLHA DE PAGAMENTO\n");
    printf("============================================================\n");
    printf("1 - Gerenciar empresa\n");
    printf("2 - Cadastrar funcionário\n");
    printf("3 - Listar funcionários\n");
    printf("4 - Consultar funcionário\n");
    printf("5 - Alterar funcionário\n");
    printf("6 - Excluir funcionário\n");
    printf("7 - Processar folha de pagamento\n");
    printf("8 - Emitir contracheque\n");
    printf("9 - Relatório geral mensal\n");
    printf("0 - Sair\n");

    return lerInteiro("Selecione a opção desejada: ", OP_SAIR, OP_RELATORIO_MENSAL);
}

int main(void)
{
    Empresa empresa;
    Funcionario *funcionarios = NULL;
    int qtdFuncionarios = 0;
    int capFuncionarios = 0;
    int opcao = OP_SAIR;

    inicializarEmpresa(&empresa);
    if (!inicializarFuncionarios(&funcionarios, &qtdFuncionarios, &capFuncionarios))
    {
        return 1;
    }

    do
    {
        opcao = exibirMenuPrincipal();

        switch ((OpcaoMenu)opcao)
        {
        case OP_EMPRESA:
            gerenciarEmpresa(&empresa);
            break;

        case OP_CADASTRAR_FUNC:
            cadastrarFuncionario(&funcionarios, &qtdFuncionarios, &capFuncionarios);
            break;

        case OP_LISTAR_FUNC:
            listarFuncionarios(funcionarios, qtdFuncionarios);
            break;

        case OP_CONSULTAR_FUNC:
            consultarFuncionario(funcionarios, qtdFuncionarios);
            break;

        case OP_ALTERAR_FUNC:
            alterarFuncionario(funcionarios, qtdFuncionarios);
            break;

        case OP_EXCLUIR_FUNC:
            excluirFuncionario(funcionarios, &qtdFuncionarios);
            break;

        case OP_PROCESSAR_FOLHA:
            processarFolha(&empresa, funcionarios, qtdFuncionarios);
            break;

        case OP_EMITIR_CONTRACHEQUE:
            emitirContracheque(&empresa, funcionarios, qtdFuncionarios);
            break;

        case OP_RELATORIO_MENSAL:
            gerarRelatorioMensal(&empresa, funcionarios, qtdFuncionarios);
            break;

        case OP_SAIR:
            if (!lerConfirmacao("\nDeseja realmente sair? (S/N): ")) {
                opcao = -1;
            }
            else {
                printf("\nEncerrando o programa...\n");
            }
            break;

        default:
            printf("\nOpção inválida.\n");
            break;
        }
    } while (opcao != OP_SAIR);

    liberarTodosFuncionarios(&funcionarios, &qtdFuncionarios, &capFuncionarios);

    return 0;
}