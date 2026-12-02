#include "calculos.h"
#include "config.h"
#include <stddef.h>

double calcularSalarioBase(int horasTrabalhadas, double valorHora)
{
    if (horasTrabalhadas <= HORAS_MES_BASE)
    {
        return horasTrabalhadas * valorHora;
    }

    return HORAS_MES_BASE * valorHora;
}

void calcularHorasExtras(int horasTrabalhadas, double valorHora, int *horasExtras, double *valorHoraExtra, double *totalHorasExtras)
{
    if (horasExtras == NULL || valorHoraExtra == NULL || totalHorasExtras == NULL)
    {
        return;
    }

    if (horasTrabalhadas <= HORAS_MES_BASE)
    {
        *horasExtras = 0;
        *valorHoraExtra = 0.0;
        *totalHorasExtras = 0.0;
    }
    else if (horasTrabalhadas <= HORAS_EXTRA_LIMITE)
    {
        *horasExtras = horasTrabalhadas - HORAS_MES_BASE;
        *valorHoraExtra = APLICAR_ADICIONAL(valorHora, ADICIONAL_25);
        *totalHorasExtras = (*horasExtras) * (*valorHoraExtra);
    }
    else
    {
        int extrasAte240 = HORAS_EXTRA_LIMITE - HORAS_MES_BASE;
        int extraAlem240 = horasTrabalhadas - HORAS_EXTRA_LIMITE;

        *horasExtras = horasTrabalhadas - HORAS_MES_BASE;
        *totalHorasExtras = (extrasAte240 * APLICAR_ADICIONAL(valorHora, ADICIONAL_25)) + (extraAlem240 * APLICAR_ADICIONAL(valorHora, ADICIONAL_50));
        *valorHoraExtra = 0.0;
    }

    DEBUG_LOG("Horas=%d Extras=%d TotalExtras=%.2f", horasTrabalhadas, *horasExtras, *totalHorasExtras);
}

double calcularSalarioBruto(double salarioBase, double totalHorasExtras)
{
    return salarioBase + totalHorasExtras;
}

double calcularINSS(double salarioBruto, double *baseINSS)
{
    double base = salarioBruto;
    double inss = 0.0;

    if (base > TETO_INSS)
    {
        base = TETO_INSS;
    }

    if (base <= INSS_FAIXA1_MAX)
    {
        inss = base * INSS_ALIQ1;
    }
    else if (base <= INSS_FAIXA2_MAX)
    {
        inss = INSS_FAIXA1_MAX * INSS_ALIQ1;
        inss += (base - INSS_FAIXA1_MAX) * INSS_ALIQ2;
    }
    else if (base <= INSS_FAIXA3_MAX)
    {
        inss = INSS_FAIXA1_MAX * INSS_ALIQ1;
        inss += (INSS_FAIXA2_MAX - INSS_FAIXA1_MAX) * INSS_ALIQ2;
        inss += (base - INSS_FAIXA2_MAX) * INSS_ALIQ3;
    }
    else
    {
        inss = INSS_FAIXA1_MAX * INSS_ALIQ1;
        inss += (INSS_FAIXA2_MAX - INSS_FAIXA1_MAX) * INSS_ALIQ2;
        inss += (INSS_FAIXA3_MAX - INSS_FAIXA2_MAX) * INSS_ALIQ3;
        inss += (base - INSS_FAIXA3_MAX) * INSS_ALIQ4;
    }

    if (baseINSS != NULL)
    {
        *baseINSS = base;
    }

    DEBUG_LOG("BaseINSS=%.2f INSS=%.2f", base, inss);
    return inss;
}

double calcularIRPF(double salarioBruto, double inss, int dependentes, double *baseIRPF)
{
    double base = salarioBruto - inss - CALCULAR_DEDUCAO_DEP(dependentes);
    double irpf = 0.0;

    if (base <= IRPF_ISENTO_MAX)
    {
        irpf = 0.0;
    }
    else if (base <= IRPF_FAIXA1_MAX)
    {
        irpf = (base * IRPF_ALIQ1) - IRPF_PARCELA1;
    }
    else if (base <= IRPF_FAIXA2_MAX)
    {
        irpf = (base * IRPF_ALIQ2) - IRPF_PARCELA2;
    }
    else if (base <= IRPF_FAIXA3_MAX)
    {
        irpf = (base * IRPF_ALIQ3) - IRPF_PARCELA3;
    }
    else
    {
        irpf = (base * IRPF_ALIQ4) - IRPF_PARCELA4;
    }

    if (irpf < 0.0)
    {
        irpf = 0.0;
    }

    if (baseIRPF != NULL)
    {
        *baseIRPF = base;
    }

    DEBUG_LOG("BaseIRPF=%.2f IRPF=%.2f", base, irpf);
    return irpf;
}

double calcularTotalDescontos(double inss, double irpf)
{
    return inss + irpf;
}

double calcularSalarioLiquido(double salarioBruto, double totalDescontos)
{
    return salarioBruto - totalDescontos;
}