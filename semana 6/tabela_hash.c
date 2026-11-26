#include <stdio.h>
#include <stdlib.h>

#define TAMANHO_TABELA 11

/* Elemento de uma lista encadeada (um "balde" da tabela) */
typedef struct Elemento {
    int valor;
    struct Elemento *proximo;
} Elemento;

/* Tabela hash com tratamento de colisao por encadeamento */
typedef struct {
    Elemento *baldes[TAMANHO_TABELA];
    int quantidade;
} TabelaHash;

/* Prototipos */
int funcaoHash(int valor);
void iniciarTabela(TabelaHash *tabela);
Elemento *procurar(TabelaHash *tabela, int valor);
void adicionar(TabelaHash *tabela, int valor);
void excluir(TabelaHash *tabela, int valor);
void mostrarTabela(TabelaHash *tabela);
void destruirTabela(TabelaHash *tabela);
int lerInteiro(const char *mensagem);
void executarMenu(void);

/* Funcao hash pelo metodo da divisao (trata valores negativos) */
int funcaoHash(int valor) {
    int indice = valor % TAMANHO_TABELA;
    if (indice < 0)
        indice += TAMANHO_TABELA;
    return indice;
}

void iniciarTabela(TabelaHash *tabela) {
    for (int i = 0; i < TAMANHO_TABELA; i++)
        tabela->baldes[i] = NULL;
    tabela->quantidade = 0;
}

Elemento *procurar(TabelaHash *tabela, int valor) {
    Elemento *cursor = tabela->baldes[funcaoHash(valor)];
    while (cursor != NULL) {
        if (cursor->valor == valor)
            return cursor;
        cursor = cursor->proximo;
    }
    return NULL;
}

void adicionar(TabelaHash *tabela, int valor) {
    if (procurar(tabela, valor) != NULL) {
        printf("O valor %d ja existe na tabela.\n", valor);
        return;
    }

    int indice = funcaoHash(valor);

    Elemento *novo = (Elemento *) malloc(sizeof(Elemento));
    if (novo == NULL) {
        printf("Erro: falta de memoria.\n");
        return;
    }

    if (tabela->baldes[indice] != NULL)
        printf("Colisao no indice %d: valor %d sera encadeado na lista.\n", indice, valor);

    /* Insercao no inicio da lista */
    novo->valor = valor;
    novo->proximo = tabela->baldes[indice];
    tabela->baldes[indice] = novo;
    tabela->quantidade++;

    printf("Valor %d inserido no indice %d.\n", valor, indice);
}

void excluir(TabelaHash *tabela, int valor) {
    int indice = funcaoHash(valor);
    Elemento *cursor = tabela->baldes[indice];
    Elemento *anterior = NULL;

    while (cursor != NULL && cursor->valor != valor) {
        anterior = cursor;
        cursor = cursor->proximo;
    }

    if (cursor == NULL) {
        printf("O valor %d nao foi encontrado.\n", valor);
        return;
    }

    if (anterior == NULL)
        tabela->baldes[indice] = cursor->proximo;
    else
        anterior->proximo = cursor->proximo;

    free(cursor);
    tabela->quantidade--;
    printf("Valor %d removido do indice %d.\n", valor, indice);
}

void mostrarTabela(TabelaHash *tabela) {
    printf("\n--- Tabela Hash (%d elemento(s)) ---\n", tabela->quantidade);
    for (int i = 0; i < TAMANHO_TABELA; i++) {
        printf("[%2d] ", i);
        for (Elemento *cursor = tabela->baldes[i]; cursor != NULL; cursor = cursor->proximo)
            printf("%d -> ", cursor->valor);
        printf("NULL\n");
    }
}

void destruirTabela(TabelaHash *tabela) {
    for (int i = 0; i < TAMANHO_TABELA; i++) {
        Elemento *cursor = tabela->baldes[i];
        while (cursor != NULL) {
            Elemento *proximo = cursor->proximo;
            free(cursor);
            cursor = proximo;
        }
        tabela->baldes[i] = NULL;
    }
    tabela->quantidade = 0;
}

/* Le um inteiro com seguranca: repete se o usuario digitar algo invalido */
int lerInteiro(const char *mensagem) {
    int numero;
    printf("%s", mensagem);
    while (scanf("%d", &numero) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF)
            ;
        if (c == EOF)
            return 0;
        printf("Entrada invalida. Tente novamente: ");
    }
    return numero;
}

void executarMenu(void) {
    TabelaHash tabela;
    int opcao, valor;

    iniciarTabela(&tabela);

    do {
        printf("\nMenu:\n1. Inserir\n2. Remover\n3. Buscar\n4. Imprimir tabela\n0. Sair\n");
        opcao = lerInteiro("Escolha uma opcao: ");

        switch (opcao) {
            case 0:
                printf("Liberando memoria e saindo...\n");
                destruirTabela(&tabela);
                break;

            case 1:
                valor = lerInteiro("Digite o valor a ser inserido: ");
                adicionar(&tabela, valor);
                break;

            case 2:
                valor = lerInteiro("Digite o valor a ser removido: ");
                excluir(&tabela, valor);
                break;

            case 3:
                valor = lerInteiro("Digite o valor a ser buscado: ");
                if (procurar(&tabela, valor) != NULL)
                    printf("Valor %d encontrado no indice %d.\n", valor, funcaoHash(valor));
                else
                    printf("Valor %d nao encontrado.\n", valor);
                break;

            case 4:
                mostrarTabela(&tabela);
                break;

            default:
                printf("Opcao invalida!\n");
        }
    } while (opcao != 0);
}

int main(void) {
    executarMenu();
    return 0;
}