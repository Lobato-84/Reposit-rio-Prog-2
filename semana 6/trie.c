/*
 * Programação 2 - Aula 8 - Grupo 2
 * Trie (árvore de prefixos) para palavras com letras minúsculas (a-z).
 *
 * Compilar: gcc -Wall -Wextra -o trie trie.c
 * Executar: ./trie
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ALFABETO 26
#define MAX_PALAVRA 64

typedef struct No {
    struct No *filhos[ALFABETO]; /* uma posição por letra */
    int fim;                     /* 1 se o caminho da raiz até aqui é uma palavra */
} No;

/* ---------- criação e liberação ---------- */

No *criar_no(void) {
    No *no = calloc(1, sizeof(No)); /* calloc: filhos = NULL, fim = 0 */
    if (no == NULL) {
        fprintf(stderr, "Erro: sem memória.\n");
        exit(1);
    }
    return no;
}

void liberar(No *no) {
    if (no == NULL) return;
    for (int i = 0; i < ALFABETO; i++)
        liberar(no->filhos[i]);
    free(no);
}

/* ---------- validação ---------- */

int palavra_valida(const char *s) {
    if (s[0] == '\0') return 0;
    for (int i = 0; s[i] != '\0'; i++)
        if (s[i] < 'a' || s[i] > 'z') return 0;
    return 1;
}

/* ---------- inserção ---------- */

/* Retorna 1 se inseriu, 0 se a palavra já existia. */
int inserir(No *raiz, const char *palavra) {
    No *atual = raiz;
    for (int i = 0; palavra[i] != '\0'; i++) {
        int idx = palavra[i] - 'a';
        if (atual->filhos[idx] == NULL)           /* caminho não existe: cria nó */
            atual->filhos[idx] = criar_no();
        atual = atual->filhos[idx];               /* caminho existe: apenas desce */
    }
    if (atual->fim) return 0;
    atual->fim = 1;
    return 1;
}

/* ---------- busca ---------- */

/* Desce pelo prefixo; retorna o nó final ou NULL se o caminho não existe. */
No *descer(No *raiz, const char *prefixo) {
    No *atual = raiz;
    for (int i = 0; prefixo[i] != '\0'; i++) {
        int idx = prefixo[i] - 'a';
        if (atual->filhos[idx] == NULL) return NULL;
        atual = atual->filhos[idx];
    }
    return atual;
}

/* Palavra presente: o caminho existe E o marcador de fim está ligado. */
int buscar(No *raiz, const char *palavra) {
    No *no = descer(raiz, palavra);
    return no != NULL && no->fim;
}

/* ---------- busca por prefixo ---------- */

/* Percorre a subárvore em ordem alfabética montando as palavras em buffer. */
static void coletar(No *no, char *buffer, int tam, int *contador) {
    if (no->fim) {
        buffer[tam] = '\0';
        printf("  %s\n", buffer);
        (*contador)++;
    }
    for (int i = 0; i < ALFABETO; i++) {
        if (no->filhos[i] != NULL) {
            buffer[tam] = (char)('a' + i);
            coletar(no->filhos[i], buffer, tam + 1, contador);
        }
    }
}

/* Lista todas as palavras que começam com o prefixo. Retorna quantas. */
int listar_prefixo(No *raiz, const char *prefixo) {
    No *no = descer(raiz, prefixo);
    int contador = 0;
    if (no == NULL) return 0;

    char buffer[MAX_PALAVRA + ALFABETO];
    strcpy(buffer, prefixo);
    coletar(no, buffer, (int)strlen(prefixo), &contador);
    return contador;
}

/* ---------- remoção ---------- */

static int tem_filhos(No *no) {
    for (int i = 0; i < ALFABETO; i++)
        if (no->filhos[i] != NULL) return 1;
    return 0;
}

/*
 * Desmarca o fim da palavra e apaga, na volta da recursão, os nós que
 * ficaram sem filhos e que não marcam o fim de outra palavra.
 * Retorna 1 se o nó 'no' pode ser apagado pelo chamador.
 * 'removida' recebe 1 se a palavra existia.
 */
static int remover_rec(No *no, const char *palavra, int pos, int *removida) {
    if (palavra[pos] == '\0') {
        if (!no->fim) return 0;   /* o caminho existe, mas não é palavra */
        no->fim = 0;              /* desmarca o fim */
        *removida = 1;
        return !tem_filhos(no);   /* apagável se ficou sem filhos */
    }

    int idx = palavra[pos] - 'a';
    if (no->filhos[idx] == NULL) return 0;  /* palavra ausente */

    if (remover_rec(no->filhos[idx], palavra, pos + 1, removida)) {
        free(no->filhos[idx]);
        no->filhos[idx] = NULL;
        return !no->fim && !tem_filhos(no);
    }
    return 0;
}

int remover(No *raiz, const char *palavra) {
    int removida = 0;
    remover_rec(raiz, palavra, 0, &removida); /* a raiz nunca é apagada */
    return removida;
}

/* ---------- desenho da árvore ---------- */

/*
 * Desenha a trie no terminal. Cada linha é um nó (a letra da ligação que
 * chega nele); um '*' marca o fim de palavra. 'indent' guarda o recuo e as
 * barras verticais herdadas dos ancestrais.
 */
static void desenhar_rec(No *no, const char *indent) {
    int ultimo = -1;
    for (int i = 0; i < ALFABETO; i++)
        if (no->filhos[i] != NULL) ultimo = i;

    for (int i = 0; i < ALFABETO; i++) {
        if (no->filhos[i] == NULL) continue;
        int eh_ultimo = (i == ultimo);
        printf("%s%s %c%s\n", indent, eh_ultimo ? "└──" : "├──",
               'a' + i, no->filhos[i]->fim ? " *" : "");

        char novo[256];
        snprintf(novo, sizeof(novo), "%s%s", indent,
                 eh_ultimo ? "    " : "│   ");
        desenhar_rec(no->filhos[i], novo);
    }
}

void desenhar(No *raiz) {
    printf("(raiz)\n");
    if (!tem_filhos(raiz)) {
        printf("  (trie vazia)\n");
        return;
    }
    desenhar_rec(raiz, "");
    printf("(* = fim de palavra)\n");
}

/* ---------- interface ---------- */

static void ler_texto(const char *rotulo, char *destino) {
    printf("%s", rotulo);
    if (scanf("%63s", destino) != 1) {
        destino[0] = '\0';
    }
}

static void carregar_exemplo(No *raiz) {
    const char *exemplo[] = {"casa", "casal", "caso", "cama"};
    for (int i = 0; i < 4; i++) inserir(raiz, exemplo[i]);
    printf("Palavras de exemplo inseridas: casa, casal, caso, cama.\n");
}

static void mostrar_menu(void) {
    printf("\n===== TRIE =====\n");
    printf("1 - Inserir palavra\n");
    printf("2 - Buscar palavra\n");
    printf("3 - Buscar por prefixo\n");
    printf("4 - Remover palavra\n");
    printf("5 - Listar todas as palavras\n");
    printf("6 - Carregar exemplo (casa, casal, caso, cama)\n");
    printf("7 - Desenhar a árvore\n");
    printf("0 - Sair\n");
    printf("Opção: ");
}

int main(void) {
    No *raiz = criar_no();
    char texto[MAX_PALAVRA];
    int opcao;

    for (;;) {
        mostrar_menu();
        if (scanf("%d", &opcao) != 1) {
            /* entrada não numérica: descarta a linha e volta ao menu */
            int c;
            while ((c = getchar()) != '\n' && c != EOF) {}
            if (c == EOF) break;
            printf("Opção inválida.\n");
            continue;
        }
        if (opcao == 0) break;

        switch (opcao) {
        case 1:
            ler_texto("Palavra: ", texto);
            if (!palavra_valida(texto))
                printf("Use apenas letras minúsculas de a a z.\n");
            else if (inserir(raiz, texto))
                printf("\"%s\" inserida.\n", texto);
            else
                printf("\"%s\" já estava na trie.\n", texto);
            break;

        case 2:
            ler_texto("Palavra: ", texto);
            if (!palavra_valida(texto))
                printf("Use apenas letras minúsculas de a a z.\n");
            else if (buscar(raiz, texto))
                printf("\"%s\" ENCONTRADA.\n", texto);
            else if (descer(raiz, texto) != NULL)
                printf("\"%s\" NÃO é palavra (existe só como prefixo).\n", texto);
            else
                printf("\"%s\" NÃO encontrada.\n", texto);
            break;

        case 3:
            ler_texto("Prefixo: ", texto);
            if (!palavra_valida(texto))
                printf("Use apenas letras minúsculas de a a z.\n");
            else {
                printf("Palavras com prefixo \"%s\":\n", texto);
                int n = listar_prefixo(raiz, texto);
                if (n == 0) printf("  (nenhuma)\n");
                else printf("Total: %d\n", n);
            }
            break;

        case 4:
            ler_texto("Palavra: ", texto);
            if (!palavra_valida(texto))
                printf("Use apenas letras minúsculas de a a z.\n");
            else if (remover(raiz, texto))
                printf("\"%s\" removida.\n", texto);
            else
                printf("\"%s\" não está na trie.\n", texto);
            break;

        case 5: {
            printf("Todas as palavras:\n");
            char buffer[MAX_PALAVRA + ALFABETO];
            int n = 0;
            coletar(raiz, buffer, 0, &n);
            if (n == 0) printf("  (trie vazia)\n");
            else printf("Total: %d\n", n);
            break;
        }

        case 6:
            carregar_exemplo(raiz);
            break;

        case 7:
            desenhar(raiz);
            break;

        default:
            printf("Opção inválida.\n");
        }
    }

    liberar(raiz);
    printf("Encerrado.\n");
    return 0;
}
