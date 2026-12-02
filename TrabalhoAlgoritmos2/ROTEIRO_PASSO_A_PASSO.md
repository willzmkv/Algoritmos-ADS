# Passo a Passo Completo — Testes, Documentação e Entrega (Trabalho II)

> **Atenção:** este arquivo é apenas um guia de consulta para você. **Não inclua `ROTEIRO_PASSO_A_PASSO.md` dentro do `.zip` final.**

Este documento reúne todo o passo a passo que você precisa seguir em ordem, desde abrir o VS Code para tirar os prints até conferir e entregar o arquivo `.zip` final.

> **Observação:** a correção em `src/entrada.c` (`valor <= min || valor > max`) já foi aplicada e o `folha.exe` já está compilado em modo debug na pasta. O registro em texto também já foi salvo em `testes.txt` (caso você queira atualizar com trechos diretos do seu terminal, basta editar esse arquivo depois).

---

## Etapa 1 — Preparar o terminal no VS Code

1. Abra a pasta `C:\Users\dejot\Desktop\TrabalhoAlgoritmos2` no **VS Code**.
2. Abra o terminal integrado (`Ctrl + '`).
3. Execute os comandos abaixo para garantir acentuação correta e compilação em modo debug:

```powershell
chcp 65001
mingw32-make debug
```

---

## Etapa 2 — Executar os testes no VS Code e tirar os prints

Para cada teste, execute `.\folha.exe`, digite os valores na ordem abaixo, tire o print (`Win + Shift + S`) do trecho indicado no terminal do VS Code e cole no seu documento logo abaixo do texto pronto correspondente.

### Teste 1 — Encerramento sem registros *(já feito no seu print, só repetir se precisar)*

1. Rode `.\folha.exe` e digite `0`.
2. Confira as duas linhas `[DEBUG ...]`:
   - `[DEBUG inicializarFuncionarios:22] Vetor de funcionários inicializado com capacidade 2`
   - `[DEBUG liberarTodosFuncionarios:291] Liberando vetor de funcionários (quantidade=0, capacidade=2)`
3. **Texto no documento:**
```text
Teste 1 - Encerramento sem registros:

Abri o programa e ao inserir 0, o programa realmente executa o comando, e no debug mostrou que alocou a capacidade 2 e liberou antes mesmo de fechar.
```

---

### Teste 2 — Empresa (RF01)

1. Rode `.\folha.exe`.
2. Digite um por linha na sequência:
   - `1` *(Gerenciar empresa)*
   - `2` *(Consultar vazia -> aparece "Nenhuma empresa cadastrada até o momento.")*
   - `1` *(Cadastrar empresa)*
   - `Tech Sul Sistemas Ltda` *(Razão Social)*
   - `12.345.678/0001-90` *(CNPJ)*
   - `Av. Brasil, 1500` *(Endereço)*
   - `2` *(Consultar empresa cadastrada)*
   - `3` *(Atualizar empresa)*
   - `Tech Sul Solucoes Ltda` *(Nova Razão Social)*
   - `12.345.678/0001-90` *(CNPJ)*
   - `Av. Brasil, 2000` *(Novo Endereço)*
   - `2` *(Consultar novamente para mostrar atualizado)*
   - **Tire o print** pegando a consulta vazia, o cadastro/consulta e a atualização.
   - `0` *(Voltar ao menu principal)*
   - `0` *(Sair)*
3. **Texto para colar no documento:**
```text
Teste 2 - Empresa:

Entrei na opção 1 e testei consultar com a empresa vazia, depois fiz o cadastro, consultei os dados gravados, atualizei e consultei novamente para confirmar que os dados foram alterados.
```

---

### Teste 3 — Funcionários e expansão de capacidade (RF02–RF06)

1. Rode `.\folha.exe`.
2. **Bloco A — Cadastros e expansão de capacidade:**
   - Func. 1: `2` → `1` → `Ana Paula` → `10/03/1995` → `Analista` → `1` → `20`
   - Func. 2: `2` → `2` → `Bruno Lima` → `22/07/1990` → `Desenvolvedor` → `2` → `30`
   - Func. 3: `2` → `3` → `Carla Mendes` → `05/11/1998` → `Designer` → `0` → `25`
   - **Print 3A:** pegue a linha `[DEBUG cadastrarFuncionario:92] Capacidade de funcionários expandida para 4` que aparece no 3º cadastro.
3. **Bloco B — Matrícula repetida, listagem e consultas:**
   - Repetida: `2` → `1` → `N` *(recusa tentar outra)*
   - Listar: `3`
   - Consultar existente: `4` → `1`
   - Consultar inexistente: `4` → `99`
   - **Print 3B:** pegue o erro de matrícula repetida, a listagem e as consultas (`1` e `99`).
4. **Bloco C — Alteração e exclusão:**
   - Alterar cargo do 3: `5` → `3` → `3` → `UX Designer` → `0`
   - Excluir cancelando: `6` → `3` → `N`
   - Excluir confirmando: `6` → `3` → `S`
   - Sair: `0`
   - **Print 3C:** pegue a alteração, o cancelamento com `N`, a confirmação com `S` e o encerramento.
5. **Texto para colar no documento:**
```text
Teste 3 - Funcionários e expansão de capacidade:

Cadastrei 3 funcionários (matrículas 1, 2 e 3) e no terceiro o debug mostrou a capacidade expandindo de 2 para 4. Em seguida tentei repetir a matrícula 1, listei todos, consultei uma matrícula existente (1) e uma inexistente (99), alterei o cargo da matrícula 3 e testei a exclusão cancelando com N e confirmando com S.
```

---

### Teste 4 — Entradas inválidas, texto longo e bug identificado/corrigido

1. Rode `.\folha.exe`.
2. **Bloco A — Erros no menu, cadastro e validação de `lerReal`:**
   - Menu com letras: `teste` *(mostra erro de inteiro entre 0 e 9)*
   - Entrar em cadastrar: `2`
   - Matrícula com letras: `teste` *(mostra erro de inteiro entre 1 e 999999)* → depois `1`
   - Nome com mais de 100 letras (cole esta linha de 105 letras `a`):
     `aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa`
     *(mostra `Entrada invalida. Texto muito longo (maximo 99 caracteres).`)* → depois `Joao Silva`
   - Data e cargo: `01/01/2000` → `Auxiliar`
   - Dependentes negativo: `-1` *(mostra erro)* → depois `0`
   - Valor da hora zero e negativo: `0` *(erro)* → `-1` *(erro após a correção em `src/entrada.c`)* → depois `25`
   - **Print 4A:** pegue todas as mensagens de erro (letras, texto > 99 chars, `-1`, `0` e `-1` no valor da hora).
3. **Bloco B — Horas negativas na folha:**
   - Cadastre empresa rápida: `1` → `1` → `Empresa Teste` → `11.111.111/0001-11` → `Rua A, 10` → `0`
   - Processe folha com horas `-1`: `7` → `1` → `01/2026` → `-1` *(mostra erro entre 0 e 10000)* → `100` → `N` → `0`
   - **Print 4B:** pegue o erro de horas `-1`.
4. **Texto para colar no documento:**
```text
Teste 4 - Entradas inválidas e texto longo:

Testei digitar texto onde o sistema espera número, colei mais de 100 caracteres no nome e informei valores inválidos (-1 em dependentes e horas, e 0 no valor da hora). Durante os testes também identifiquei um erro na validação de valor real em lerReal (src/entrada.c), que comparava valor == min quando minInclusivo era 0 em vez de valor <= min, permitindo a entrada de valores negativos como -1 no valor da hora; o trecho foi corrigido para valor <= min e retestado com sucesso.
```

---

### Teste 5 — Horas de cálculo, faixas de INSS/IRPF, teto e relatórios (RF07–RF10)

1. Rode `.\folha.exe`.
2. **Cadastre a empresa e os 4 funcionários:**
   - Empresa: `1` → `1` → `Empresa Teste` → `11.111.111/0001-11` → `Rua A, 10` → `0`
   - Func. 1 (`R$ 10/h`): `2` → `1` → `Ana` → `10/03/1995` → `Auxiliar` → `0` → `10`
   - Func. 2 (`R$ 15/h`): `2` → `2` → `Bruno` → `22/07/1990` → `Tecnico` → `0` → `15`
   - Func. 3 (`R$ 20/h`): `2` → `3` → `Carla` → `05/11/1998` → `Analista` → `0` → `20`
   - Func. 4 (`R$ 50/h`): `2` → `4` → `Diego` → `12/01/1988` → `Gerente` → `0` → `50`
3. **Entre na opção `7` (Processar folha) e faça os lançamentos na ordem:**
   - Func. 1 (`0h`): `7` → `1` → `01/2026` → `0` → `S`
   - Func. 1 (`100h`, bruto `1000.00`, isento IRPF): `1` → `02/2026` → `100` → `S`
   - Func. 1 (`219h`): `1` → `03/2026` → `219` → `S` *(**Print 5A:** mostra `[DEBUG salvarContracheque:113] Capacidade de contracheques expandida para 4`)*
   - Func. 2 (`190h`, bruto `2850.00`): `2` → `01/2026` → `190` → `S`
   - Func. 3 (`175h`, bruto `3500.00`): `3` → `01/2026` → `175` → `S`
   - Func. 3 (`220h`, bruto `4400.00`): `3` → `02/2026` → `220` → `S`
   - Func. 3 (`221h`, 1h extra 25%): `3` → `03/2026` → `221` → `S`
   - Func. 3 (`239h`, 19h extras 25%): `3` → `04/2026` → `239` → `S`
   - Func. 3 (`240h`, 20h extras 25%): `3` → `05/2026` → `240` → `S`
   - Func. 4 (`241h`, bruto `12325.00` — teto INSS): `4` → `01/2026` → `241` → `S` *(**Print 5B:** mostra `[DEBUG calcularINSS:90] BaseINSS=8475.55 INSS=988.09` e o contracheque de 241h com 25% + 50%)*
   - Repetir mês no mesmo funcionário: `1` → `01/2026` → `0` → `N` → `N` *(**Print 5C:** mostra `Deseja substituir o registro existente? (S/N):` e `Operação cancelada. Registro existente mantido.`)*
4. **Emitir contracheque, relatórios e saída:**
   - Opção 8: `8` → `4` → `01/2026`
   - Opção 9 (mês com folhas): `9` → `01/2026` *(**Print 5D:** relatório completo de `01/2026`)*
   - Opção 9 (mês vazio): `9` → `12/2026`
   - Sair: `0` *(**Print 5E:** mostra a liberação dos 4 vetores de contracheques e do vetor de funcionários)*
5. **Texto para colar no documento:**
```text
Teste 5 - Horas de cálculo, faixas de INSS/IRPF, teto e relatórios:

Cadastrei a empresa e 4 funcionários para testar horas 0, 100, 175, 190, 219, 220, 221, 239, 240 e 241, validando isenção de IRPF, faixas intermediárias e a trava do teto do INSS em 8475.55. Também lancei múltiplos meses no mesmo funcionário confirmando a expansão do vetor de contracheques no debug, testei o aviso de substituição ao repetir funcionário e mês, emiti contracheque na opção 8, gerei o relatório mensal (com mês preenchido e mês vazio) na opção 9 e finalizei com 0 mostrando a liberação de todos os vetores alocados.
```

---

### Passo 3 — Validar compilação normal no terminal do VS Code

1. Rode no terminal do VS Code:
```powershell
mingw32-make clean
mingw32-make
```
2. **Tire o print** mostrando a compilação limpa sem erros nem avisos.
3. **Texto para colar no documento:**
```text
Validação da compilação normal:

Rodei mingw32-make clean e mingw32-make para testar a compilação padrão sem debug, e o projeto compilou normalmente sem erros nem avisos.
```

---

## Etapa 3 — Criar o `README.md` na raiz do projeto

Salve o arquivo `C:\Users\dejot\Desktop\TrabalhoAlgoritmos2\README.md` com 4 blocos curtos e diretos:

1. **Título e resumo (2 linhas):** `Trabalho II - Sistema de Folha de Pagamento em C` explicando que é a refatoração modular do código base com cadastro de empresa, funcionários, contracheques e relatório mensal.
2. **Arquivos do projeto:**
   - `include/`: `config.h`, `entrada.h`, `empresa.h`, `calculos.h`, `contracheque.h`, `funcionario.h`, `relatorios.h`
   - `src/`: `main.c`, `entrada.c`, `empresa.c`, `calculos.c`, `contracheque.c`, `funcionario.c`, `relatorios.c`
   - `Makefile`
3. **Como compilar e executar:**
   - Windows: `chcp 65001`, `mingw32-make`, `.\folha.exe`, `mingw32-make debug`, `mingw32-make clean`
   - Linux: `make`, `./folha`, `make debug`, `make clean`
4. **Menu / Funcionalidades:** resumo das opções `1` a `9` e `0`.

---

## Etapa 4 — Escrever e exportar a Documentação Técnica em PDF (Seção 10)

No Word, Google Docs ou LibreOffice Writer, escreva cada tópico com suas palavras (sem colar o código inteiro) e exporte como PDF (ex.: `Documentacao_TrabalhoII.pdf`) dentro de `C:\Users\dejot\Desktop\TrabalhoAlgoritmos2\`:

1. **Identificação:** nome completo, matrícula, curso, disciplina (`Algoritmos e Programação II`), professor (`Marcos Corino`) e data.
2. **Descrição do sistema:** 1 parágrafo explicando que gerencia empresa, funcionários e folhas mensais calculando horas extras, INSS e IRPF.
3. **Problemas do código original (`trabalhoII_base.c`):** arquivo único com `main()` de >300 linhas, constantes presas no código, leituras repetidas, sem suporte a múltiplos funcionários/meses e `fgets` sem limpar sobra no buffer.
4. **Melhorias e módulos:** explicar o papel de cada arquivo (`config.h`, `entrada`, `empresa`, `calculos`, `contracheque`, `funcionario`, `relatorios`, `main.c`), separando declarações (`.h`) de implementações (`.c`).
5. **Estruturas de dados:** explicar `Empresa`, `Contracheque`, `Funcionario` (com seu vetor dinâmico `contracheques`) e os enums `OpcaoEmpresa` e `OpcaoMenu`.
6. **Ponteiros:** citar exemplos reais:
   - `*` e `&` para retornar múltiplos valores (`calcularHorasExtras`, `calcularINSS`, `calcularIRPF`);
   - `->` para acessar campos de struct por ponteiro;
   - `const` em funções de listagem, consulta e relatório;
   - `**` em `Funcionario **` e `Contracheque **` para `calloc`/`malloc`/`realloc`/`free` atualizarem o ponteiro original.
7. **Alocação dinâmica e gerenciamento de memória:** `CAPACIDADE_INICIAL_FUNC = 2` e `CAPACIDADE_INICIAL_FOLHA = 2`, `calloc` inicial, `malloc` para contracheques, `realloc` usando ponteiro `temporario`, e `free` em cascata (`excluirFuncionario` e `liberarTodosFuncionarios`).
8. **Macros e diretivas:** include guards (`#ifndef`/`#define`/`#endif`), constantes em `config.h`, parênteses nas macros (`APLICAR_ADICIONAL`, `PROXIMA_CAPACIDADE`, `CALCULAR_DEDUCAO_DEP`) e `#ifdef DEBUG` (`DEBUG_MSG`/`DEBUG_LOG`).
9. **Compilação e execução:** explicar o `Makefile` (`-std=c17 -Wall -Wextra -Wpedantic`, `-lm`, alvos `all`, `debug`, `clean`, `.PHONY`).
10. **Testes e resultados:** resumir os 5 testes (incluindo o erro encontrado e corrigido em `lerReal` no Teste 4) e citar o arquivo `testes.txt` (ou seus prints).
11. **Dificuldades e soluções:** tratamento de excesso de caracteres no `fgets` (`limparBuffer()`), compatibilidade Windows/Linux no `Makefile` e `chcp 65001` para acentos.
12. **Considerações finais.**
13. **Referências e ferramentas utilizadas (Seção 11):** `gcc`, `Make`, VS Code, `trabalhoII_base.c` e registro do uso de ferramenta de IA como apoio de estudo/revisão conforme as regras da disciplina.

---

## Etapa 5 — Limpeza e criação do `T2NomeAluno.zip` (Seção 12)

> **Importante:** **não** coloque `folha.exe`, pasta `obj/`, arquivos `.o`, `.vscode/` nem `ROTEIRO_PASSO_A_PASSO.md` dentro do `.zip`.

1. No terminal dentro de `C:\Users\dejot\Desktop\TrabalhoAlgoritmos2`, apague binários e objetos:
```powershell
mingw32-make clean
```

2. Confira se estão na pasta os itens que devem entrar no `.zip` (ajuste os nomes exatos):
   - `include/` (todos os `.h`)
   - `src/` (todos os `.c`)
   - `Makefile`
   - `README.md`
   - `testes.txt` *(ou `TESTES.md` / arquivo de registro de testes)*
   - `Documentacao_TrabalhoII.pdf`

3. Gere o arquivo `.zip` (substitua `NomeAluno` pelo seu nome, ex.: `T2WillianZanella.zip`):
```powershell
Compress-Archive -Path include, src, Makefile, README.md, testes.txt, Documentacao_TrabalhoII.pdf -DestinationPath T2NomeAluno.zip -Force
```

4. Confira o conteúdo do `.zip` antes de enviar:
```powershell
Add-Type -AssemblyName System.IO.Compression.FileSystem
[System.IO.Compression.ZipFile]::OpenRead("$PWD\T2NomeAluno.zip").Entries | Select-Object FullName
```
