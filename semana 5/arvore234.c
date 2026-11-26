/*
 * Arvore 2-3-4 de inteiros com alocacao dinamica.
 *
 * - Insercao com divisao antecipada (top-down).
 * - Valores repetidos sao IGNORADOS na insercao (a arvore guarda chaves unicas).
 * - Remocao top-down: garante, durante a descida, que todo no visitado
 *   (exceto a raiz) tenha pelo menos 2 chaves, emprestando de irmaos ou fundindo.
 * - Um no e folha quando filhos[0] == NULL.
 *
 * Compilar: gcc -Wall -Wextra -o arvore234 arvore234.c
 */
#include <stdio.h>
#include <stdlib.h>

typedef struct No {
    int chaves[3];         /* ate 3 chaves                     */
    struct No *filhos[4];  /* ate 4 filhos                     */
    int n;                 /* quantidade de chaves em uso      */
} No;

/* ------------------------------------------------------------------ */
/* Utilitarios                                                         */
/* ------------------------------------------------------------------ */

static No *criarNo(void) {
    No *no = (No *)malloc(sizeof(No));
    if (no == NULL) {
        fprintf(stderr, "Erro: falta de memoria.\n");
        exit(EXIT_FAILURE);
    }
    no->n = 0;
    for (int i = 0; i < 4; i++) no->filhos[i] = NULL;
    return no;
}

static int ehFolha(const No *no) {
    return no->filhos[0] == NULL;
}

/* Indice da primeira chave >= v (ou n, se todas forem menores). */
static int posicao(const No *no, int v) {
    int i = 0;
    while (i < no->n && v > no->chaves[i]) i++;
    return i;
}

static int maximo(No *no) {
    while (!ehFolha(no)) no = no->filhos[no->n];
    return no->chaves[no->n - 1];
}

static int minimo(No *no) {
    while (!ehFolha(no)) no = no->filhos[0];
    return no->chaves[0];
}

/* ------------------------------------------------------------------ */
/* Busca                                                               */
/* ------------------------------------------------------------------ */

int buscar(const No *no, int v) {
    while (no != NULL) {
        int i = posicao(no, v);
        if (i < no->n && no->chaves[i] == v) return 1;
        no = no->filhos[i];
    }
    return 0;
}

/* ------------------------------------------------------------------ */
/* Insercao                                                            */
/* ------------------------------------------------------------------ */

/*
 * Divide o filho cheio pai->filhos[i] (3 chaves). A chave do meio sobe
 * para o pai; a chave da direita vai para um novo no irmao.
 * Pre-condicao: pai nao esta cheio.
 */
void dividirFilho(No *pai, int i) {
    No *filho = pai->filhos[i];
    No *novo = criarNo();

    novo->chaves[0] = filho->chaves[2];
    novo->n = 1;
    if (!ehFolha(filho)) {
        novo->filhos[0] = filho->filhos[2];
        novo->filhos[1] = filho->filhos[3];
        filho->filhos[2] = NULL;
        filho->filhos[3] = NULL;
    }

    int meio = filho->chaves[1];
    filho->n = 1;

    /* abre espaco no pai */
    for (int j = pai->n; j > i; j--) {
        pai->chaves[j] = pai->chaves[j - 1];
        pai->filhos[j + 1] = pai->filhos[j];
    }
    pai->chaves[i] = meio;
    pai->filhos[i + 1] = novo;
    pai->n++;
}

/* Retorna a (possivelmente nova) raiz. Duplicatas sao ignoradas. */
No *inserir(No *raiz, int v, int *inseriu) {
    *inseriu = 0;

    if (buscar(raiz, v)) return raiz;   /* repetido: ignorado */
    *inseriu = 1;

    if (raiz == NULL) {
        raiz = criarNo();
        raiz->chaves[0] = v;
        raiz->n = 1;
        return raiz;
    }

    /* raiz cheia: cria nova raiz e divide */
    if (raiz->n == 3) {
        No *nova = criarNo();
        nova->filhos[0] = raiz;
        dividirFilho(nova, 0);
        raiz = nova;
    }

    No *no = raiz;
    while (!ehFolha(no)) {
        int i = posicao(no, v);
        if (no->filhos[i]->n == 3) {
            dividirFilho(no, i);
            if (v > no->chaves[i]) i++;
        }
        no = no->filhos[i];
    }

    /* insere na folha (que tem no maximo 2 chaves) */
    int j = no->n - 1;
    while (j >= 0 && no->chaves[j] > v) {
        no->chaves[j + 1] = no->chaves[j];
        j--;
    }
    no->chaves[j + 1] = v;
    no->n++;
    return raiz;
}

/* ------------------------------------------------------------------ */
/* Remocao                                                             */
/* ------------------------------------------------------------------ */

/* Funde filhos[i], a chave i do pai e filhos[i+1] em um unico no. */
static void fundir(No *no, int i) {
    No *filho = no->filhos[i];
    No *irmao = no->filhos[i + 1];

    filho->chaves[filho->n] = no->chaves[i];
    for (int j = 0; j < irmao->n; j++)
        filho->chaves[filho->n + 1 + j] = irmao->chaves[j];
    for (int j = 0; j <= irmao->n; j++)
        filho->filhos[filho->n + 1 + j] = irmao->filhos[j];
    filho->n += irmao->n + 1;

    for (int j = i; j < no->n - 1; j++) no->chaves[j] = no->chaves[j + 1];
    for (int j = i + 1; j < no->n; j++) no->filhos[j] = no->filhos[j + 1];
    no->filhos[no->n] = NULL;
    no->n--;

    free(irmao);
}

/* Rotacao: pega uma chave do irmao esquerdo, passando pelo pai. */
static void emprestarDoAnterior(No *no, int i) {
    No *filho = no->filhos[i];
    No *irmao = no->filhos[i - 1];

    for (int j = filho->n; j > 0; j--) filho->chaves[j] = filho->chaves[j - 1];
    for (int j = filho->n + 1; j > 0; j--) filho->filhos[j] = filho->filhos[j - 1];

    filho->chaves[0] = no->chaves[i - 1];
    filho->filhos[0] = irmao->filhos[irmao->n];
    irmao->filhos[irmao->n] = NULL;
    no->chaves[i - 1] = irmao->chaves[irmao->n - 1];

    filho->n++;
    irmao->n--;
}

/* Rotacao: pega uma chave do irmao direito, passando pelo pai. */
static void emprestarDoProximo(No *no, int i) {
    No *filho = no->filhos[i];
    No *irmao = no->filhos[i + 1];

    filho->chaves[filho->n] = no->chaves[i];
    filho->filhos[filho->n + 1] = irmao->filhos[0];
    no->chaves[i] = irmao->chaves[0];

    for (int j = 0; j < irmao->n - 1; j++) irmao->chaves[j] = irmao->chaves[j + 1];
    for (int j = 0; j < irmao->n; j++) irmao->filhos[j] = irmao->filhos[j + 1];
    irmao->filhos[irmao->n] = NULL;

    filho->n++;
    irmao->n--;
}

/*
 * Garante que filhos[i] tenha >= 2 chaves antes de descer.
 * Retorna o indice do filho onde a busca deve continuar.
 */
static int garantirMinimo(No *no, int i) {
    if (i > 0 && no->filhos[i - 1]->n >= 2) {
        emprestarDoAnterior(no, i);
        return i;
    }
    if (i < no->n && no->filhos[i + 1]->n >= 2) {
        emprestarDoProximo(no, i);
        return i;
    }
    if (i < no->n) {
        fundir(no, i);
        return i;
    }
    fundir(no, i - 1);
    return i - 1;
}

static void removerNo(No *no, int v) {
    int i = posicao(no, v);

    if (i < no->n && no->chaves[i] == v) {
        if (ehFolha(no)) {
            for (int j = i; j < no->n - 1; j++) no->chaves[j] = no->chaves[j + 1];
            no->n--;
        } else if (no->filhos[i]->n >= 2) {
            int pred = maximo(no->filhos[i]);
            no->chaves[i] = pred;
            removerNo(no->filhos[i], pred);
        } else if (no->filhos[i + 1]->n >= 2) {
            int suc = minimo(no->filhos[i + 1]);
            no->chaves[i] = suc;
            removerNo(no->filhos[i + 1], suc);
        } else {
            fundir(no, i);
            removerNo(no->filhos[i], v);
        }
    } else {
        if (ehFolha(no)) return; /* nao existe */
        if (no->filhos[i]->n < 2) i = garantirMinimo(no, i);
        removerNo(no->filhos[i], v);
    }
}

/* Retorna a nova raiz. *removeu indica se a chave existia. */
No *remover(No *raiz, int v, int *removeu) {
    *removeu = 0;
    if (raiz == NULL || !buscar(raiz, v)) return raiz;

    removerNo(raiz, v);
    *removeu = 1;

    if (raiz->n == 0) {            /* raiz esvaziou */
        No *antiga = raiz;
        raiz = ehFolha(raiz) ? NULL : raiz->filhos[0];
        free(antiga);
    }
    return raiz;
}

/* ------------------------------------------------------------------ */
/* Percursos e exibicao                                                */
/* ------------------------------------------------------------------ */

void emOrdem(const No *no) {
    if (no == NULL) return;
    for (int i = 0; i < no->n; i++) {
        emOrdem(no->filhos[i]);
        printf("%d ", no->chaves[i]);
    }
    emOrdem(no->filhos[no->n]);
}

static int altura(const No *no) {
    int h = 0;
    while (no != NULL) { h++; no = no->filhos[0]; }
    return h;
}

static void imprimirNivel(const No *no, int atual, int alvo) {
    if (no == NULL) return;
    if (atual == alvo) {
        printf("[");
        for (int i = 0; i < no->n; i++) printf(i ? " %d" : "%d", no->chaves[i]);
        printf("] ");
        return;
    }
    for (int i = 0; i <= no->n; i++) imprimirNivel(no->filhos[i], atual + 1, alvo);
}

void exibirPorNiveis(const No *raiz) {
    if (raiz == NULL) { printf("Arvore vazia.\n"); return; }
    int h = altura(raiz);
    for (int nivel = 0; nivel < h; nivel++) {
        printf("Nivel %d: ", nivel);
        imprimirNivel(raiz, 0, nivel);
        printf("\n");
    }
    printf("(altura = %d; todas as folhas estao no nivel %d)\n", h, h - 1);
}

/* ------------------------------------------------------------------ */
/* Liberacao de memoria                                                */
/* ------------------------------------------------------------------ */

void liberar(No *no) {
    if (no == NULL) return;
    for (int i = 0; i <= no->n; i++) liberar(no->filhos[i]);
    free(no);
}

/* ------------------------------------------------------------------ */
/* Programa principal                                                  */
/* ------------------------------------------------------------------ */

static int lerInteiro(const char *msg, int *valor) {
    printf("%s", msg);
    if (scanf("%d", valor) != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
        return 0;
    }
    return 1;
}

int main(void) {
    No *raiz = NULL;
    int opcao = -1, valor, ok;

    do {
        printf("\n===== Arvore 2-3-4 =====\n");
        printf("1 - Inserir valor\n");
        printf("2 - Buscar valor\n");
        printf("3 - Remover valor\n");
        printf("4 - Percorrer em ordem\n");
        printf("5 - Exibir arvore por niveis\n");
        printf("0 - Sair\n");
        if (!lerInteiro("Opcao: ", &opcao)) {
            if (feof(stdin)) opcao = 0; else { printf("Entrada invalida.\n"); opcao = -1; }
            continue;
        }

        switch (opcao) {
            case 1:
                if (!lerInteiro("Valor a inserir: ", &valor)) { printf("Entrada invalida.\n"); break; }
                raiz = inserir(raiz, valor, &ok);
                printf(ok ? "Valor %d inserido.\n" : "Valor %d ja existe (repetido ignorado).\n", valor);
                break;
            case 2:
                if (!lerInteiro("Valor a buscar: ", &valor)) { printf("Entrada invalida.\n"); break; }
                printf(buscar(raiz, valor) ? "Valor %d ENCONTRADO.\n" : "Valor %d NAO encontrado.\n", valor);
                break;
            case 3:
                if (!lerInteiro("Valor a remover: ", &valor)) { printf("Entrada invalida.\n"); break; }
                raiz = remover(raiz, valor, &ok);
                printf(ok ? "Valor %d removido.\n" : "Valor %d nao esta na arvore.\n", valor);
                break;
            case 4:
                if (raiz == NULL) printf("Arvore vazia.");
                else emOrdem(raiz);
                printf("\n");
                break;
            case 5:
                exibirPorNiveis(raiz);
                break;
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    liberar(raiz);
    return 0;
}
