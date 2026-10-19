#include <stdio.h> /* Disponibiliza printf, scanf, fgets, getchar e NULL. */
#include <string.h> /* Disponibiliza strcspn para remover a quebra de linha. */

#define TAM 3 /* Define a quantidade de alunos do array fixo. */

typedef struct { /* Inicia a definição da estrutura de um aluno. */
    int matricula; /* Armazena a matrícula do aluno. */
    char nome[50]; /* Armazena até 49 caracteres e o terminador nulo. */
    float media; /* Armazena a média do aluno. */
} Aluno; /* Cria o nome alternativo Aluno para a estrutura. */

void limparBuffer(void) { /* Remove os caracteres restantes da linha de entrada. */
    int c; /* Utiliza int para representar os caracteres e o valor EOF. */

    while ((c = getchar()) != '\n' && c != EOF) { /* Consome a entrada até a quebra de linha ou o fim do arquivo. */
    } /* Encerra o descarte dos caracteres. */
} /* Encerra a função de limpeza. */

void lerAluno(Aluno *aluno) { /* Recebe o endereço da estrutura que será preenchida. */
    if (aluno == NULL) { /* Verifica o ponteiro antes de acessar seus membros. */
        return; /* Encerra a função se não houver uma estrutura válida. */
    } /* Encerra a validação do ponteiro. */

    do { /* Repete a leitura enquanto a matrícula não for positiva. */
        printf("Matricula: "); /* Solicita a matrícula do aluno. */
        scanf("%d", &aluno->matricula); /* Armazena o inteiro diretamente no membro da estrutura. */

        if (aluno->matricula <= 0) { /* Verifica a regra de matrícula positiva. */
            printf("A matricula deve ser positiva.\n"); /* Informa a necessidade de corrigir o valor. */
        } /* Encerra a verificação da matrícula. */
    } while (aluno->matricula <= 0); /* Continua enquanto a matrícula for inválida. */

    limparBuffer(); /* Remove a quebra de linha deixada pela leitura numérica. */

    printf("Nome: "); /* Solicita o nome, que pode conter espaços. */
    fgets(aluno->nome, sizeof aluno->nome, stdin); /* Lê a linha respeitando a capacidade do array de caracteres. */
    aluno->nome[strcspn(aluno->nome, "\n")] = '\0'; /* Substitui a quebra de linha pelo terminador nulo. */

    do { /* Repete a leitura enquanto a média estiver fora da faixa. */
        printf("Media: "); /* Solicita a média do aluno. */
        scanf("%f", &aluno->media); /* Armazena o valor no membro media da estrutura apontada. */

        if (aluno->media < 0.0f || aluno->media > 10.0f) { /* Verifica os limites permitidos para a média. */
            printf("A media deve estar entre 0 e 10.\n"); /* Informa que o valor precisa ser corrigido. */
        } /* Encerra a verificação da média. */
    } while (aluno->media < 0.0f || aluno->media > 10.0f); /* Continua enquanto a média estiver fora dos limites. */
} /* Encerra a leitura; os dados permanecem na estrutura original. */

void exibirAluno(Aluno aluno) { /* Recebe uma cópia da estrutura por valor. */
    printf("Matricula: %d\n", aluno.matricula); /* Acessa a matrícula com o operador ponto. */
    printf("Nome: %s\n", aluno.nome); /* Apresenta o nome armazenado na estrutura. */
    printf("Media: %.2f\n\n", aluno.media); /* Apresenta a média com duas casas decimais. */
} /* Encerra a apresentação de um aluno. */

void exibirTurma(const Aluno turma[], int quantidade) { /* Recebe o array para consulta e sua quantidade de elementos. */
    for (int i = 0; i < quantidade; i++) { /* Percorre os registros válidos da turma. */
        exibirAluno(turma[i]); /* Envia o aluno da posição atual por valor para apresentação. */
    } /* Encerra o percurso dos alunos. */
} /* Encerra a apresentação da turma. */

float calcularMediaTurma(const Aluno turma[], int quantidade) { /* Consulta as médias sem modificar o array. */
    float soma = 0.0f; /* Inicializa o acumulador das médias. */

    if (quantidade <= 0) { /* Evita uma divisão por zero caso não existam alunos. */
        return 0.0f; /* Retorna zero para uma turma sem registros. */
    } /* Encerra a verificação da quantidade. */

    for (int i = 0; i < quantidade; i++) { /* Percorre os alunos considerados no cálculo. */
        soma += turma[i].media; /* Acrescenta a média do aluno atual ao acumulador. */
    } /* Encerra a soma das médias. */

    return soma / quantidade; /* Retorna a média aritmética da turma. */
} /* Encerra o cálculo da média da turma. */

int buscarPorMatricula(const Aluno turma[], int quantidade, int matricula) { /* Recebe os registros e a matrícula procurada. */
    for (int i = 0; i < quantidade; i++) { /* Pesquisa somente nas posições informadas pelo chamador. */
        if (turma[i].matricula == matricula) { /* Compara a matrícula do registro com a procurada. */
            return i; /* Retorna o índice do aluno encontrado. */
        } /* Encerra a comparação da matrícula atual. */
    } /* Encerra a pesquisa pelos registros. */

    return -1; /* Indica que a matrícula não foi encontrada. */
} /* Encerra a função de pesquisa. */

int contarAprovados(const Aluno turma[], int quantidade) { /* Consulta o array para contar os aprovados. */
    int contador = 0; /* Inicializa a quantidade de alunos aprovados. */

    for (int i = 0; i < quantidade; i++) { /* Percorre os alunos da turma. */
        if (turma[i].media >= 7.0f) { /* Inclui também os alunos com média exatamente 7. */
            contador++; /* Incrementa a quantidade de aprovados. */
        } /* Encerra a verificação da aprovação. */
    } /* Encerra o percurso da turma. */

    return contador; /* Devolve a quantidade encontrada. */
} /* Encerra a função de contagem. */

void listarAprovados(const Aluno turma[], int quantidade) { /* Filtra os alunos pela condição de aprovação. */
    for (int i = 0; i < quantidade; i++) { /* Percorre os registros da turma. */
        if (turma[i].media >= 7.0f) { /* Seleciona somente os alunos aprovados. */
            exibirAluno(turma[i]); /* Apresenta os dados do aluno que atende à condição. */
        } /* Encerra o filtro do aluno atual. */
    } /* Encerra o percurso da turma. */
} /* Encerra a listagem dos aprovados. */

int encontrarMaiorMedia(const Aluno turma[], int quantidade) { /* Retorna o índice do aluno com maior média. */
    if (quantidade <= 0) { /* Verifica se existe algum aluno para comparar. */
        return -1; /* Indica ausência de aluno em uma turma vazia. */
    } /* Encerra a verificação da quantidade. */

    int indiceMaior = 0; /* Considera inicialmente o primeiro aluno como referência. */

    for (int i = 1; i < quantidade; i++) { /* Compara os demais alunos com o maior encontrado. */
        if (turma[i].media > turma[indiceMaior].media) { /* Usa > para preservar o primeiro em caso de empate. */
            indiceMaior = i; /* Guarda a posição do aluno com a nova maior média. */
        } /* Encerra a comparação das médias. */
    } /* Encerra a busca pelo maior valor. */

    return indiceMaior; /* Devolve a posição que permite acessar o registro completo. */
} /* Encerra a identificação do aluno com maior média. */

int main(void) { /* Inicia a execução do programa. */
    Aluno turma[TAM]; /* Declara um array fixo com espaço para três estruturas Aluno. */
    int posicao; /* Armazena o resultado de uma pesquisa por matrícula. */
    int matriculaBusca; /* Receberá a matrícula procurada após os cadastros. */

    for (int i = 0; i < TAM; i++) { /* Controla o cadastro dos três alunos. */
        do { /* Repete o cadastro da posição atual quando a matrícula já existir. */
            printf("\nCadastro do aluno %d\n", i + 1); /* Identifica o aluno que está sendo cadastrado. */
            lerAluno(&turma[i]); /* Envia o endereço do elemento para preenchê-lo por ponteiro. */

            posicao = buscarPorMatricula(turma, i, turma[i].matricula); /* Verifica a matrícula somente nos alunos cadastrados anteriormente. */

            if (posicao != -1) { /* Identifica que a matrícula já aparece em um registro anterior. */
                printf("Matricula repetida. Cadastre este aluno novamente.\n"); /* Solicita a correção do cadastro atual. */
            } /* Encerra a verificação de duplicidade. */
        } while (posicao != -1); /* Continua até que a matrícula seja distinta das anteriores. */
    } /* Encerra o cadastro da turma. */

    printf("\n===== TODOS OS ALUNOS =====\n"); /* Identifica a apresentação da turma completa. */
    exibirTurma(turma, TAM); /* Envia o array e sua quantidade para a função de exibição. */

    float mediaTurma = calcularMediaTurma(turma, TAM); /* Recebe a média calculada pela função. */
    printf("Media da turma: %.2f\n", mediaTurma); /* Apresenta o resultado do processamento das médias. */

    int indiceMaior = encontrarMaiorMedia(turma, TAM); /* Obtém a posição do aluno com maior média na turma não vazia. */
    printf("\n===== ALUNO COM MAIOR MEDIA =====\n"); /* Identifica o destaque da turma. */
    exibirAluno(turma[indiceMaior]); /* Apresenta o registro completo localizado pelo índice. */

    int aprovados = contarAprovados(turma, TAM); /* Recebe a quantidade de alunos que atendem ao critério de aprovação. */
    printf("Quantidade de aprovados: %d\n", aprovados); /* Apresenta o resultado da contagem. */

    printf("\n===== ALUNOS APROVADOS =====\n"); /* Identifica a listagem filtrada. */

    if (aprovados > 0) { /* Verifica se existe algum aprovado para apresentar. */
        listarAprovados(turma, TAM); /* Apresenta somente os registros com média maior ou igual a 7. */
    } else { /* Trata a ausência de aprovados. */
        printf("Nenhum aluno aprovado.\n"); /* Informa que nenhum registro atende ao filtro. */
    } /* Encerra a apresentação dos aprovados. */

    printf("\nMatricula para pesquisar: "); /* Solicita uma matrícula após o cadastro dos alunos. */
    scanf("%d", &matriculaBusca); /* Armazena a matrícula digitada na variável de busca. */

    posicao = buscarPorMatricula(turma, TAM, matriculaBusca); /* Pesquisa a matrícula entre todos os alunos cadastrados. */

    if (posicao == -1) { /* Verifica o indicador de matrícula ausente antes de acessar o array. */
        printf("Aluno nao encontrado.\n"); /* Informa que a pesquisa não encontrou um registro. */
    } else { /* Trata o caso em que a pesquisa retornou um índice válido. */
        printf("\n===== ALUNO ENCONTRADO =====\n"); /* Identifica o resultado da pesquisa. */
        exibirAluno(turma[posicao]); /* Apresenta o aluno localizado pela matrícula. */
    } /* Encerra o tratamento do resultado da busca. */

    return 0; /* Encerra o programa indicando execução bem-sucedida. */
} /* Encerra a função main. */

/*lerAluno(&turma[i]) permite preencher o registro original por ponteiro.
exibirAluno(turma[i]) recebe uma cópia do registro por valor.
Durante o cadastro, a busca recebe i, pois somente as posições anteriores já estão preenchidas.
Contagem informa quantos alunos foram aprovados; filtragem apresenta quais foram aprovados.
A comparação com > na busca pela maior média mantém o primeiro cadastrado em caso de empate.*/