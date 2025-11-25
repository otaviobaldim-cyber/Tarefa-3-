#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <locale.h>

typedef struct {
    char titulo[80];
    char autor[50];
    int anoPublicacao;
    float preco;
    char status; 
} Livro;

void configurarLocale(void);
void limpaBuffer(void);
void lerString(char *s, int tam);
int tamanho(FILE *arq);
void cadastrar(FILE *arq);
void consultar(FILE *arq);
void gerarArquivoTexto(FILE *arq);
void excluir(FILE *arq);

void limpaBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void lerString(char *s, int tam) {
    if (fgets(s, tam, stdin) == NULL) {
        s[0] = '\0';
        return;
    }
    s[strcspn(s, "\n")] = '\0';
}

int tamanho(FILE *arq) {
    long pos = ftell(arq);
    fseek(arq, 0, SEEK_END);
    long fim = ftell(arq);
    fseek(arq, pos, SEEK_SET);

    return (int)(fim / sizeof(Livro));
}

void cadastrar(FILE *arq) {
    Livro livro;
    livro.status = ' ';
    char confirma;
    int num_lido;

    printf("\n=== CADASTRAR LIVRO ===\n");
    printf("Registro número: %d\n", tamanho(arq) + 1);

    printf("Título: ");
    lerString(livro.titulo, sizeof(livro.titulo));

    printf("Autor: ");
    lerString(livro.autor, sizeof(livro.autor));

    printf("Ano de Publicação (AAAA): ");
    num_lido = scanf("%d", &livro.anoPublicacao);
    if (num_lido != 1) {
        printf("Entrada inválida. Cancelando cadastro.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    printf("Preço (R$): ");
    num_lido = scanf("%f", &livro.preco);
    if (num_lido != 1) {
        printf("Entrada inválida. Cancelando cadastro.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    printf("Confirmar cadastro (s/n)? ");
    if (scanf("%c", &confirma) != 1) {
        printf("Entrada inválida. Cancelando cadastro.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    if (toupper(confirma) == 'S') {
        fseek(arq, 0, SEEK_END);
        fwrite(&livro, sizeof(Livro), 1, arq);
        fflush(arq);
        printf("Livro '%s' salvo com sucesso!\n", livro.titulo);
    } else {
        printf("Cadastro cancelado.\n");
    }
}

void consultar(FILE *arq) {
    int nr;
    Livro livro;
    int total;

    printf("\nInforme o código do livro: ");
    if (scanf("%d", &nr) != 1) {
        printf("Entrada inválida!\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    total = tamanho(arq);

    if (nr <= 0 || nr > total) {
        printf("Código inválido! Total de livros = %d\n", total);
        return;
    }

    long pos = (long)(nr - 1) * sizeof(Livro);

    if (fseek(arq, pos, SEEK_SET) != 0) {
        printf("[ERRO] Falha no fseek.\n");
        return;
    }

    size_t lido = fread(&livro, sizeof(Livro), 1, arq);

    if (lido != 1) {
        printf("[ERRO] Falha ao ler registro!\n");
        return;
    }

    printf("\n=== LIVRO (CÓDIGO %d) ===\n", nr);
    if (livro.status == '*') {
        printf("Status: EXCLUÍDO LOGICAMENTE\n");
    }

    printf("Título.........: %s\n", livro.titulo);
    printf("Autor..........: %s\n", livro.autor);
    printf("Ano de Public..: %d\n", livro.anoPublicacao);
    printf("Preço..........: R$ %.2f\n", livro.preco);
}

void gerarArquivoTexto(FILE *arq) {
    char nomearq[80];
    Livro livro;
    int i;
    int total;
    char status_str[12];

    printf("\nGerar Arquivo Texto\n");
    printf("Nome do arquivo (sem extensão): ");
    lerString(nomearq, sizeof(nomearq));
    strcat(nomearq, ".txt");

    FILE *arqtxt = fopen(nomearq, "w");

    if (!arqtxt) {
        printf("Erro ao criar arquivo texto.\n");
        return;
    }

    fprintf(arqtxt, "RELATÓRIO COMPLETO DA BIBLIOTECA\n\n");
    fprintf(arqtxt, "COD %-40s %-25s %4s %8s STATUS\n",
                "TÍTULO", "AUTOR", "ANO", "PREÇO");
    fprintf(arqtxt, "----------------------------------------------------------------------------------------------------\n");

    total = tamanho(arq);

    for (i = 0; i < total; i++) {
        fseek(arq, i * sizeof(Livro), SEEK_SET);
        fread(&livro, sizeof(Livro), 1, arq);

        if (livro.status == '*')
            strcpy(status_str, "EXCLUIDO");
        else
            strcpy(status_str, "ATIVO");

        fprintf(arqtxt, "%03d %-40s %-25s %4d %8.2f %s\n",
                        i + 1,
                        livro.titulo,
                        livro.autor,
                        livro.anoPublicacao,
                        livro.preco,
                        status_str);
    }

    fclose(arqtxt);
    printf("\nArquivo '%s' gerado com sucesso!\n", nomearq);
}

void excluir(FILE *arq) {
    int nr;
    char confirma;
    Livro livro;
    int num_lido;

    printf("\nInforme o código do livro para excluir: ");
    num_lido = scanf("%d", &nr);
    if (num_lido != 1) {
        printf("Entrada inválida!\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    int total = tamanho(arq);
    if (nr <= 0 || nr > total) {
        printf("Código inválido.\n");
        return;
    }

    long pos_byte = (long)(nr - 1) * sizeof(Livro);
    fseek(arq, pos_byte, SEEK_SET);
    fread(&livro, sizeof(Livro), 1, arq);

    if (livro.status == '*') {
        printf("Registro já estava excluído.\n");
        return;
    }

    printf("\nConfirmar exclusão (s/n)? ");
    if (scanf("%c", &confirma) != 1) {
        printf("Entrada inválida. Cancelando exclusão.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer();

    if (toupper(confirma) == 'S') {
        livro.status = '*';

        fseek(arq, pos_byte, SEEK_SET);
        fwrite(&livro, sizeof(Livro), 1, arq);
        fflush(arq);

        printf("Livro excluído com sucesso!\n");
    } else {
        printf("Exclusão cancelada.\n");
    }
}

void configurarLocale(void) {
    const char *locais[] = {
        "pt_BR.UTF-8",
        "pt_BR.utf8",
        "Portuguese_Brazil.1252",
        "Portuguese",
        ""
    };

    int i;
    for (i = 0; i < 5; i++) {
        const char *r = setlocale(LC_ALL, locais[i]);
        if (r != NULL) {
            return;
        }
    }
}

int main(void) {
    configurarLocale();

    FILE *arq = fopen("biblioteca.dat", "r+b");

    if (!arq) {
        arq = fopen("biblioteca.dat", "w+b");
        if (!arq) {
            printf("Erro crítico ao abrir/criar arquivo de dados.\n");
            return 1;
        }
    }

    int op;
    int num_lido;

    do {
        printf("\n========= GERENCIADOR DE BIBLIOTECA =========\n");
        printf("1. Cadastrar Livro\n");
        printf("2. Consultar Livro\n");
        printf("3. Gerar relatório de Livros\n");
        printf("4. Excluir Livro\n");
        printf("5. Sair\n");
        printf("---------------------------------------------\n");
        printf("Total de registros: %d\n", tamanho(arq));
        printf("Opção: ");

        num_lido = scanf("%d", &op);

        if (num_lido != 1) {
            printf("Digite um número válido.\n");
            limpaBuffer();
            continue;
        }
        limpaBuffer();

        switch (op) {
            case 1: cadastrar(arq); break;
            case 2: consultar(arq); break;
            case 3: gerarArquivoTexto(arq); break;
            case 4: excluir(arq); break;
            case 5: break;
            default: printf("Opção inválida!\n");
        }
    } while (op != 5);

    fclose(arq);
    return 0;
}