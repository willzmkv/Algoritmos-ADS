# Trabalho 2 - Sistema de Folha de Pagamento em C

Refatoração modular do código base de folha de pagamento, organizada em múltiplos arquivos, com suporte a cadastro de empresa, gerenciamento dinâmico de funcionários, geração de contracheques mensais (horas extras, INSS e IRPF) e relatório geral mensal.

## Arquivos do projeto

- `include/`: `config.h`, `entrada.h`, `empresa.h`, `calculos.h`, `contracheque.h`, `funcionario.h`, `relatorios.h`
- `src/`: `main.c`, `entrada.c`, `empresa.c`, `calculos.c`, `contracheque.c`, `funcionario.c`, `relatorios.c`
- `Makefile`

## Como compilar e executar

**Windows (MinGW / PowerShell):**
```powershell
chcp 65001
mingw32-make
.\folha.exe
```
- Modo debug: `mingw32-make debug`
- Limpar arquivos compilados: `mingw32-make clean`

**Linux:**
```bash
make
./folha
```
- Modo debug: `make debug`
- Limpar arquivos compilados: `make clean`

## Menu / Funcionalidades

- `1` - Gerenciar empresa (cadastrar, consultar e atualizar)
- `2` - Cadastrar funcionário
- `3` - Listar funcionários
- `4` - Consultar funcionário
- `5` - Alterar funcionário
- `6` - Excluir funcionário
- `7` - Processar folha de pagamento
- `8` - Emitir contracheque
- `9` - Relatório geral mensal
- `0` - Sair
