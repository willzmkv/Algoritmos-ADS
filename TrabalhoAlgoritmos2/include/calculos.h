#ifndef CALCULOS_H
#define CALCULOS_H

// Calcula o salário base considerando o limite mensal da jornada
double calcularSalarioBase(int horasTrabalhadas, double valorHora);

// Calcula a quantidade, o valor unitário e o total das horas extras
void calcularHorasExtras(int horasTrabalhadas, double valorHora, int *horasExtras, double *valorHoraExtra, double *totalHorasExtras);

// Calcula o salário bruto somando base e horas extras
double calcularSalarioBruto(double salarioBase, double totalHorasExtras);

// Calcula o INSS por faixas e preenche a base
double calcularINSS(double salarioBruto, double *baseINSS);

// Calcula o IRPF descontando INSS e dependentes e preenche a base
double calcularIRPF(double salarioBruto, double inss, int dependentes, double *baseIRPF);

// Calcula o total de descontos somando INSS e IRPF
double calcularTotalDescontos(double inss, double irpf);

// Calcula o salário líquido final
double calcularSalarioLiquido(double salarioBruto, double totalDescontos);

#endif