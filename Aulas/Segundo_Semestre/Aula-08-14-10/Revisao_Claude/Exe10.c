#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LIMITE 10

typedef struct Livro
{
    int codigo;
    char titulo[50];
    int paginas;
} Livro;

typedef enum Tamanho
{
    CURTO,
    LONGO
} Tamanho;

void limparBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
    {
    }
}

void lerLivro(Livro *livro)
{
    if (livro == NULL)
    {
        return;
    }
    do
    {
        printf("Título: ");
        fgets(livro->titulo, sizeof(livro->titulo), stdin);
        livro->titulo[strcspn(livro->titulo, "\n")] = '\0';
        if (strlen(livro->titulo) == 0)
        {
            printf("Erro, título do livro inválido.\n");
        }
    } while (strlen(livro->titulo) == 0);

    do
    {
        printf("Quantidade de páginas: ");
        scanf("%d", &livro->paginas);
        limparBuffer();
        if (livro->paginas <= 0)
        {
            printf("Erro, páginas devem ser positivas.\n");
        }
    } while (livro->paginas <= 0);
}

Tamanho classificarLivro(int paginas)
{
    if (paginas >= 300)
    {
        return LONGO;
    }
    return CURTO;
}

void exibirLivro(const Livro *livro)
{
    if (livro == NULL)
    {
        return;
    }
    printf("Código: %d.\n", livro->codigo);
    printf("Título: %s.\n", livro->titulo);
    printf("Página: %d.\n", livro->paginas);
    switch (classificarLivro(livro->paginas))
    {
    case LONGO:
        printf("Tamanho longo.\n");
        break;
    case CURTO:
        printf("Tamanho curto.\n");
        break;
    }
}

Livro *buscarLivro(Livro *cadastro, int quantidade, int codigo)
{
    if (cadastro == NULL)
    {
        return NULL;
    }
    for (int i = 0; i < quantidade; i++)
    {
        if (cadastro[i].codigo == codigo)
        {
            return &cadastro[i];
        }
    }
    return NULL;
}

void incluirLivro(Livro **cadastro, int *quantidade)
{
    if (cadastro == NULL || quantidade == NULL)
    {
        return;
    }
    if (*quantidade >= LIMITE)
    {
        printf("Limite de %d livros atingido.\n", LIMITE);
        return;
    }

    int codigo;
    int duplicado;

    do
    {
        printf("Código: ");
        scanf("%d", &codigo);
        limparBuffer();
        duplicado = 0;
        if (codigo <= 0)
        {
            printf("Erro, código deve ser positivo.\n");
        }

        else if (buscarLivro(*cadastro, *quantidade, codigo) != NULL)
        {
            printf("Erro, código já cadastrado.\n");
            duplicado = 1;
        }
    } while (codigo <= 0 || duplicado);

    Livro *temporario = realloc(*cadastro, (*quantidade + 1) * sizeof(Livro));
    if (temporario == NULL)
    {
        printf("Erro ao alocar memória.\n");
        return;
    }
    *cadastro = temporario;

    (*cadastro)[*quantidade].codigo = codigo;
    lerLivro(&(*cadastro)[*quantidade]);
    (*quantidade)++;
}

void listarLivros(const Livro *cadastro, int quantidade)
{
    if (cadastro == NULL || quantidade == 0)
    {
        printf("Cadastro vazio.\n");
        return;
    }
    for (int i = 0; i < quantidade; i++)
    {
        exibirLivro(&cadastro[i]);
    }
}

int main()
{
    Livro *cadastro = NULL;
    int quantidade = 0;
    int opcao;

    do
    {
        do
        {
            printf("=== MENU ===\n");
            printf("1 - Cadastrar\n");
            printf("2 - Listar\n");
            printf("3 - Pesquisar\n");
            printf("0 - Sair\n");
            printf("Sua escolha: ");
            scanf("%d", &opcao);
            if (opcao < 0 || opcao > 3)
            {
                printf("Erro, opção inválida.\n");
            }
        } while (opcao < 0 || opcao > 3);

        limparBuffer();

        switch (opcao)
        {
        case 1:
            printf("Cadastrar\n");
            incluirLivro(&cadastro, &quantidade);
            break;
        case 2:
            printf("Listar\n");
            listarLivros(cadastro, quantidade);
            break;
        case 3:
            printf("Pesquisar\n");
            if (quantidade == 0)
            {
                printf("Cadastro vazio.\n");
            }
            else
            {
                int codigoBusca;
                printf("Código a pesquisar: ");
                scanf("%d", &codigoBusca);
                limparBuffer();

                Livro *achado = buscarLivro(cadastro, quantidade, codigoBusca);
                if (achado == NULL)
                {
                    printf("Código não encontrado.\n");
                }
                else
                {
                    exibirLivro(achado);
                }
            }
            break;
        case 0:
            printf("Saindo...\n");
            break;
        default:
            printf("Erro, opção inválida.\n");
            break;
        }
    } while (opcao != 0);

    free(cadastro);
    return 0;
}
