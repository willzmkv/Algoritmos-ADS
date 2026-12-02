#ifndef RELATORIOS_H
#define RELATORIOS_H

#include "empresa.h"
#include "funcionario.h"

// Processa e armazena a folha de pagamento de um funcionário
void processarFolha(const Empresa *empresa, Funcionario *funcionarios, int qtdFuncionarios);

// Consulta e imprime o contracheque de um funcionário
void emitirContracheque(const Empresa *empresa, const Funcionario *funcionarios, int qtdFuncionarios);

// Gera o relatório geral do mês de referência
void gerarRelatorioMensal(const Empresa *empresa, const Funcionario *funcionarios, int qtdFuncionarios);

#endif