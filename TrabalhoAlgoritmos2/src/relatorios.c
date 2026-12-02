#include "relatorios.h"
#include "entrada.h"
#include <stdio.h>

void processarFolha(const Empresa *empresa, Funcionario *funcionarios, int qtdFuncionarios)
{
    int continuar = 1;

    if (empresa == NULL || empresa->cadastrada == 0)
    {
        printf("\nAntes de calcular o salário, configure os dados da empresa.\n");
        return;
    }

    if (funcionarios == NULL || qtdFuncionarios == 0)
    {
        printf("\nNenhum funcionário cadastrado. Cadastre um funcionário primeiro.\n");
        return;
    }

    do
    {
        int matricula = 0;
        int indice = -1;
        char mes[TAM_MES];
        int horasTrabalhadas = 0;
        Contracheque novo;
        int resultado = 0;

        matricula = lerInteiro("\nDigite a matrícula do funcionário: ", 1, 999999);
        indice = buscarFuncionarioPorMatricula(funcionarios, qtdFuncionarios, matricula);

        if (indice < 0)
        {
            printf("\nFuncionário com matrícula %d não encontrado.\n", matricula);
        }
        else
        {
            Funcionario *f = &funcionarios[indice];

            printf("\nFuncionário selecionado: %s (%s)\n", f->nome, f->cargo);
            lerTexto("Digite o mês de referência: ", mes, sizeof(mes));
            horasTrabalhadas = lerInteiro("Digite o número de horas trabalhadas no mês: ", 0, MAX_HORAS_MES);

            calcularContracheque(&novo, mes, horasTrabalhadas, f->dependentes, f->valorHora);
            resultado = salvarContracheque(&f->contracheques, &f->qtdContracheques, &f->capContracheques, &novo);

            if (resultado == 1)
            {
                imprimirContracheque(empresa, f->nome, f->dataNascimento, f->cargo, &novo);
                printf("\nFolha processada e armazenada com sucesso!\n");
            }
            else if (resultado == 0)
            {
                printf("\nOperação cancelada. Registro existente mantido.\n");
            }
        }

        continuar = lerConfirmacao("\nDeseja calcular outro salário? (S/N): ");
    } while (continuar == 1);
}

void emitirContracheque(const Empresa *empresa, const Funcionario *funcionarios, int qtdFuncionarios)
{
    int matricula = 0;
    int indiceFunc = -1;
    int indiceMes = -1;
    char mes[TAM_MES];
    const Funcionario *f = NULL;

    if (empresa == NULL || empresa->cadastrada == 0)
    {
        printf("\nAntes de emitir o contracheque, configure os dados da empresa.\n");
        return;
    }

    if (funcionarios == NULL || qtdFuncionarios == 0)
    {
        printf("\nNenhum funcionário cadastrado até o momento.\n");
        return;
    }

    matricula = lerInteiro("\nDigite a matrícula do funcionário: ", 1, 999999);
    indiceFunc = buscarFuncionarioPorMatricula(funcionarios, qtdFuncionarios, matricula);

    if (indiceFunc < 0)
    {
        printf("\nFuncionário com matrícula %d não encontrado.\n", matricula);
        return;
    }

    f = &funcionarios[indiceFunc];
    if (f->qtdContracheques == 0)
    {
        printf("\nEste funcionário ainda não possui contracheques processados.\n");
        return;
    }

    lerTexto("Digite o mês de referência: ", mes, sizeof(mes));
    indiceMes = buscarContrachequePorMes(f->contracheques, f->qtdContracheques, mes);

    if (indiceMes < 0)
    {
        printf("\nNenhum contracheque encontrado para o mês %s.\n", mes);
        return;
    }

    imprimirContracheque(empresa, f->nome, f->dataNascimento, f->cargo, &f->contracheques[indiceMes]);
}

void gerarRelatorioMensal(const Empresa *empresa, const Funcionario *funcionarios, int qtdFuncionarios)
{
    char mes[TAM_MES];
    int qtdProcessados = 0;
    int totalHorasTrabalhadas = 0;
    int totalHorasExtrasQtd = 0;
    double totalSalariosBase = 0.0;
    double totalValoresHorasExtras = 0.0;
    double totalSalariosBrutos = 0.0;
    double totalINSS = 0.0;
    double totalIRPF = 0.0;
    double totalDescontos = 0.0;
    double totalSalariosLiquidos = 0.0;
    double maiorLiquido = 0.0;
    double menorLiquido = 0.0;
    double mediaLiquido = 0.0;
    const char *nomeMaior = NULL;
    const char *nomeMenor = NULL;

    if (funcionarios == NULL || qtdFuncionarios == 0)
    {
        printf("\nNenhum funcionário cadastrado até o momento.\n");
        return;
    }

    lerTexto("\nDigite o mês de referência para o relatório: ", mes, sizeof(mes));

    for (int i = 0; i < qtdFuncionarios; i++)
    {
        int indiceMes = buscarContrachequePorMes(funcionarios[i].contracheques, funcionarios[i].qtdContracheques, mes);
        if (indiceMes >= 0)
        {
            const Contracheque *c = &funcionarios[i].contracheques[indiceMes];

            totalHorasTrabalhadas += c->horasTrabalhadas;
            totalHorasExtrasQtd += c->horasExtras;
            totalSalariosBase += c->salarioBase;
            totalValoresHorasExtras += c->totalHorasExtras;
            totalSalariosBrutos += c->salarioBruto;
            totalINSS += c->inss;
            totalIRPF += c->irpf;
            totalDescontos += c->totalDescontos;
            totalSalariosLiquidos += c->salarioLiquido;

            if (qtdProcessados == 0)
            {
                maiorLiquido = c->salarioLiquido;
                menorLiquido = c->salarioLiquido;
                nomeMaior = funcionarios[i].nome;
                nomeMenor = funcionarios[i].nome;
            }
            else
            {
                if (c->salarioLiquido > maiorLiquido)
                {
                    maiorLiquido = c->salarioLiquido;
                    nomeMaior = funcionarios[i].nome;
                }
                if (c->salarioLiquido < menorLiquido)
                {
                    menorLiquido = c->salarioLiquido;
                    nomeMenor = funcionarios[i].nome;
                }
            }

            qtdProcessados++;
        }
    }

    if (qtdProcessados == 0)
    {
        printf("\nNenhum contracheque processado para o mês %s.\n", mes);
        return;
    }

    mediaLiquido = totalSalariosLiquidos / qtdProcessados;

    printf("\n==================================================================\n");
    printf("               RELATÓRIO GERAL MENSAL - %s\n", mes);
    printf("==================================================================\n");
    if (empresa != NULL && empresa->cadastrada == 1)
    {
        printf("EMPRESA: %s\n", empresa->razaoSocial);
        printf("------------------------------------------------------------------\n");
    }
    printf("FUNCIONÁRIOS COM FOLHA PROCESSADA: %d\n", qtdProcessados);
    printf("TOTAL DE HORAS TRABALHADAS: %d h\n", totalHorasTrabalhadas);
    printf("TOTAL DE HORAS EXTRAS: %d h\n", totalHorasExtrasQtd);
    printf("------------------------------------------------------------------\n");
    printf("TOTAL DE SALÁRIOS BASE: R$ %.2f\n", totalSalariosBase);
    printf("TOTAL DE VALORES DE HORAS EXTRAS: R$ %.2f\n", totalValoresHorasExtras);
    printf("TOTAL DE SALÁRIOS BRUTOS: R$ %.2f\n", totalSalariosBrutos);
    printf("TOTAL DE INSS: R$ %.2f\n", totalINSS);
    printf("TOTAL DE IRPF: R$ %.2f\n", totalIRPF);
    printf("TOTAL DE DESCONTOS: R$ %.2f\n", totalDescontos);
    printf("TOTAL DE SALÁRIOS LÍQUIDOS: R$ %.2f\n", totalSalariosLiquidos);
    printf("------------------------------------------------------------------\n");
    printf("MAIOR SALÁRIO LÍQUIDO: R$ %.2f (%s)\n", maiorLiquido, nomeMaior);
    printf("MENOR SALÁRIO LÍQUIDO: R$ %.2f (%s)\n", menorLiquido, nomeMenor);
    printf("MÉDIA DOS SALÁRIOS LÍQUIDOS: R$ %.2f\n", mediaLiquido);
    printf("==================================================================\n");
}