#ifndef CONTRACHEQUE_H
#define CONTRACHEQUE_H

#include "config.h"
#include "empresa.h"

typedef struct Contracheque
{
    char mes[TAM_MES];
    int horasTrabalhadas;
    int horasExtras;
    int dependentes;
    double valorHora;
    double salarioBase;
    double valorHoraExtra;
    double totalHorasExtras;
    double salarioBruto;
    double baseINSS;
    double inss;
    double baseIRPF;
    double irpf;
    double totalDescontos;
    double salarioLiquido;
} Contracheque;

// Preenche todos os valores de um contracheque
void calcularContracheque(Contracheque *contracheque, const char *mes, int horasTrabalhadas, int dependentes, double valorHora);

// Procura um contracheque pelo mês e retorna o índice ou -1 se não existir
int buscarContrachequePorMes(const Contracheque *lista, int quantidade, const char *mes);

// Salva um novo contracheque ou substitui se o mês já existir
int salvarContracheque(Contracheque **lista, int *quantidade, int *capacidade, const Contracheque *novo);

// Libera a memória do vetor de contracheques e zera os controles
void liberarContracheques(Contracheque **lista, int *quantidade, int *capacidade);

// Imprime o contracheque formatado na tela
void imprimirContracheque(const Empresa *empresa, const char *nome, const char *dataNascimento, const char *cargo, const Contracheque *c);

#endif