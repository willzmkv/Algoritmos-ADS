#include "contracheque.h"
#include "calculos.h"
#include "entrada.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void calcularContracheque(Contracheque *contracheque, const char *mes, int horasTrabalhadas, int dependentes, double valorHora)
{
    if (contracheque == NULL || mes == NULL)
    {
        return;
    }

    strncpy(contracheque->mes, mes, TAM_MES - 1);
    contracheque->mes[TAM_MES - 1] = '\0';

    contracheque->horasTrabalhadas = horasTrabalhadas;
    contracheque->dependentes = dependentes;
    contracheque->valorHora = valorHora;

    contracheque->salarioBase = calcularSalarioBase(horasTrabalhadas, valorHora);
    calcularHorasExtras(horasTrabalhadas, valorHora, &contracheque->horasExtras, &contracheque->valorHoraExtra, &contracheque->totalHorasExtras);
    contracheque->salarioBruto = calcularSalarioBruto(contracheque->salarioBase, contracheque->totalHorasExtras);
    contracheque->inss = calcularINSS(contracheque->salarioBruto, &contracheque->baseINSS);
    contracheque->irpf = calcularIRPF(contracheque->salarioBruto, contracheque->inss, dependentes, &contracheque->baseIRPF);
    contracheque->totalDescontos = calcularTotalDescontos(contracheque->inss, contracheque->irpf);
    contracheque->salarioLiquido = calcularSalarioLiquido(contracheque->salarioBruto, contracheque->totalDescontos);

    DEBUG_LOG("Contracheque %s calculado: Liquido=%.2f", contracheque->mes, contracheque->salarioLiquido);
}

int buscarContrachequePorMes(const Contracheque *lista, int quantidade, const char *mes)
{
    if (lista == NULL || mes == NULL)
    {
        return -1;
    }

    for (int i = 0; i < quantidade; i++)
    {
        if (strcmp(lista[i].mes, mes) == 0)
        {
            return i;
        }
    }

    return -1;
}

void liberarContracheques(Contracheque **lista, int *quantidade, int *capacidade)
{
    if (lista == NULL || quantidade == NULL || capacidade == NULL)
    {
        return;
    }

    if (*lista != NULL)
    {
        DEBUG_LOG("Liberando %d contracheques (capacidade %d)", *quantidade, *capacidade);
        free(*lista);
        *lista = NULL;
    }

    *quantidade = 0;
    *capacidade = 0;
}

int salvarContracheque(Contracheque **lista, int *quantidade, int *capacidade, const Contracheque *novo)
{
    int indice = -1;

    if (lista == NULL || quantidade == NULL || capacidade == NULL || novo == NULL)
    {
        return -1;
    }

    indice = buscarContrachequePorMes(*lista, *quantidade, novo->mes);
    if (indice >= 0)
    {
        printf("\nJá existe um contracheque processado para o mês %s.\n", novo->mes);
        if (lerConfirmacao("Deseja substituir o registro existente? (S/N): "))
        {
            (*lista)[indice] = *novo;
            DEBUG_LOG("Contracheque do mês %s substituído no índice %d", novo->mes, indice);
            return 1;
        }
        return 0;
    }

    if (*lista == NULL)
    {
        *lista = malloc(CAPACIDADE_INICIAL_FOLHA * sizeof(Contracheque));
        if (*lista == NULL)
        {
            printf("Erro: falha ao alocar memória para contracheques.\n");
            return -1;
        }
        *capacidade = CAPACIDADE_INICIAL_FOLHA;
        DEBUG_LOG("Memória inicial alocada para %d contracheques", *capacidade);
    }
    else if (*quantidade == *capacidade)
    {
        int novaCapacidade = PROXIMA_CAPACIDADE(*capacidade);
        Contracheque *temporario = realloc(*lista, (size_t)novaCapacidade * sizeof(Contracheque));
        if (temporario == NULL)
        {
            printf("Erro: falha ao expandir memória para contracheques.\n");
            return -1;
        }
        *lista = temporario;
        *capacidade = novaCapacidade;
        DEBUG_LOG("Capacidade de contracheques expandida para %d", *capacidade);
    }

    (*lista)[*quantidade] = *novo;
    (*quantidade)++;
    return 1;
}

void imprimirContracheque(const Empresa *empresa, const char *nome, const char *dataNascimento, const char *cargo, const Contracheque *c)
{
    if (empresa == NULL || c == NULL)
    {
        return;
    }

    printf("\n==================================================================\n");
    printf("                    CONTRACHEQUE - %s\n", c->mes);
    printf("==================================================================\n");
    printf("EMPRESA: %s\n", empresa->razaoSocial);
    printf("CNPJ: %s\n", empresa->cnpj);
    printf("ENDEREÇO: %s\n", empresa->endereco);
    printf("------------------------------------------------------------------\n");
    printf("FUNCIONÁRIO: %s\n", nome);
    printf("DATA DE NASCIMENTO: %s\n", dataNascimento);
    printf("CARGO: %s\n", cargo);
    printf("DEPENDENTES: %d\n", c->dependentes);
    printf("------------------------------------------------------------------\n");
    printf("HORAS TRABALHADAS: %d h\n", c->horasTrabalhadas);
    printf("VALOR DA HORA: R$ %.2f\n", c->valorHora);
    printf("HORAS EXTRAS: %d h\n", c->horasExtras);

    if (c->horasExtras == 0)
    {
        printf("ADICIONAL APLICADO: 0%%\n");
    }
    else if (c->horasTrabalhadas <= HORAS_EXTRA_LIMITE)
    {
        printf("ADICIONAL APLICADO: 25%%\n");
    }
    else
    {
        printf("ADICIONAL APLICADO: 25%% (primeiras 20h) + 50%% (demais)\n");
    }

    printf("------------------------------------------------------------------\n");
    printf("VENCIMENTOS\n");
    printf("------------------------------------------------------------------\n");
    printf("SALÁRIO BASE: R$ %.2f\n", c->salarioBase);
    printf("HORAS EXTRAS: R$ %.2f\n", c->totalHorasExtras);
    printf("------------------------------------------------------------------\n");
    printf("TOTAL VENCIMENTOS: R$ %.2f\n", c->salarioBruto);
    printf("------------------------------------------------------------------\n");
    printf("DESCONTOS\n");
    printf("------------------------------------------------------------------\n");
    printf("INSS: R$ %.2f\t\tIRPF: R$ %.2f\n", c->inss, c->irpf);
    printf("------------------------------------------------------------------\n");
    printf("TOTAL DESCONTOS: R$ %.2f\n", c->totalDescontos);
    printf("SALÁRIO LÍQUIDO: R$ %.2f\n", c->salarioLiquido);
    printf("==================================================================\n");
}