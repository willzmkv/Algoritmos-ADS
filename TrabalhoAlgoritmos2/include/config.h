#ifndef CONFIG_H
#define CONFIG_H

#include <stdio.h>

// Regras da jornada e horas extras
#define HORAS_MES_BASE 220
#define HORAS_EXTRA_LIMITE 240
#define ADICIONAL_25 1.25
#define ADICIONAL_50 1.50

// Regras do INSS
#define TETO_INSS 8475.55
#define INSS_FAIXA1_MAX 1621.00
#define INSS_FAIXA2_MAX 2902.84
#define INSS_FAIXA3_MAX 4354.27
#define INSS_ALIQ1 0.075
#define INSS_ALIQ2 0.09
#define INSS_ALIQ3 0.12
#define INSS_ALIQ4 0.14

// Regras do IRPF e dependentes
#define IRPF_ISENTO_MAX 2428.80
#define IRPF_FAIXA1_MAX 2826.65
#define IRPF_FAIXA2_MAX 3751.05
#define IRPF_FAIXA3_MAX 4664.68
#define IRPF_ALIQ1 0.075
#define IRPF_ALIQ2 0.15
#define IRPF_ALIQ3 0.225
#define IRPF_ALIQ4 0.275
#define IRPF_PARCELA1 182.16
#define IRPF_PARCELA2 394.16
#define IRPF_PARCELA3 675.49
#define IRPF_PARCELA4 908.73
#define DEDUCAO_DEPENDENTE 189.59

// Tamanhos máximos das strings
#define TAM_RAZAO_SOCIAL 100
#define TAM_CNPJ 30
#define TAM_ENDERECO 150
#define TAM_NOME 100
#define TAM_DATA 20
#define TAM_CARGO 80
#define TAM_MES 30
#define TAM_BUFFER_NUM 64

// Limites de validação das entradas
#define MAX_DEPENDENTES 100
#define MAX_HORAS_MES 10000
#define MAX_VALOR_HORA 100000.0

// Parametros da alocação dinâmica
#define CAPACIDADE_INICIAL_FUNC 2
#define CAPACIDADE_INICIAL_FOLHA 2
#define FATOR_CRESCIMENTO 2

// Macros parametrizadas
#define APLICAR_ADICIONAL(valorHora, fator) ((valorHora) * (fator))
#define PROXIMA_CAPACIDADE(capacidadeAtual) ((capacidadeAtual) * FATOR_CRESCIMENTO)
#define CALCULAR_DEDUCAO_DEP(qtdDeps)       ((qtdDeps) * DEDUCAO_DEPENDENTE)

// Modo de depuração por compilação condicional ativado via -DDEBUG
#ifdef DEBUG
    #define DEBUG_MSG(msg) \
        fprintf(stderr, "[DEBUG %s:%d] %s\n", __func__, __LINE__, (msg))
    #define DEBUG_LOG(fmt, ...) \
        fprintf(stderr, "[DEBUG %s:%d] " fmt "\n", __func__, __LINE__, __VA_ARGS__)
#else
    #define DEBUG_MSG(msg) ((void)0)
    #define DEBUG_LOG(fmt, ...) ((void)0)
#endif

#endif


