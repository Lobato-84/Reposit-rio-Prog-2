#include <stdio.h>
#include <stdlib.h>

#ifdef _WIN32
#include <windows.h>
#endif

typedef enum { VERMELHO, PRETO } Cor;

typedef struct No {
    int valor;
    Cor cor;
    struct No *esq;
    struct No *dir;
    struct No *pai;
} No;

typedef struct {
    No *raiz;
    No *nil;
} Arvore;

Arvore *criarArvore(void) {
    Arvore *t = (Arvore *)malloc(sizeof(Arvore));
    if (t == NULL) {
        printf("Erro: falha ao alocar memória.\n");
        exit(1);
    }
    t->nil = (No *)malloc(sizeof(No));
    if (t->nil == NULL) {
        printf("Erro: falha ao alocar memória.\n");
        free(t);
        exit(1);
    }
    t->nil->valor = 0;
    t->nil->cor = PRETO;
    t->nil->esq = t->nil;
    t->nil->dir = t->nil;
    t->nil->pai = t->nil;
    t->raiz = t->nil;
    return t;
}

No *criarNo(Arvore *t, int valor) {
    No *n = (No *)malloc(sizeof(No));
    if (n == NULL) {
        printf("Erro: falha ao alocar memória.\n");
        exit(1);
    }
    n->valor = valor;
    n->cor = VERMELHO;
    n->esq = t->nil;
    n->dir = t->nil;
    n->pai = t->nil;
    return n;
}

void rotacaoEsquerda(Arvore *t, No *x) {
    No *y = x->dir;
    x->dir = y->esq;
    if (y->esq != t->nil) {
        y->esq->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == t->nil) {
        t->raiz = y;
    } else if (x == x->pai->esq) {
        x->pai->esq = y;
    } else {
        x->pai->dir = y;
    }
    y->esq = x;
    x->pai = y;
}

void rotacaoDireita(Arvore *t, No *x) {
    No *y = x->esq;
    x->esq = y->dir;
    if (y->dir != t->nil) {
        y->dir->pai = x;
    }
    y->pai = x->pai;
    if (x->pai == t->nil) {
        t->raiz = y;
    } else if (x == x->pai->dir) {
        x->pai->dir = y;
    } else {
        x->pai->esq = y;
    }
    y->dir = x;
    x->pai = y;
}

void corrigirInsercao(Arvore *t, No *z) {
    while (z->pai->cor == VERMELHO) {
        if (z->pai == z->pai->pai->esq) {
            No *tio = z->pai->pai->dir;
            if (tio->cor == VERMELHO) {
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                z = z->pai->pai;
            } else {
                if (z == z->pai->dir) {
                    z = z->pai;
                    rotacaoEsquerda(t, z);
                }
                z->pai->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                rotacaoDireita(t, z->pai->pai);
            }
        } else {
            No *tio = z->pai->pai->esq;
            if (tio->cor == VERMELHO) {
                z->pai->cor = PRETO;
                tio->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                z = z->pai->pai;
            } else {
                if (z == z->pai->esq) {
                    z = z->pai;
                    rotacaoDireita(t, z);
                }
                z->pai->cor = PRETO;
                z->pai->pai->cor = VERMELHO;
                rotacaoEsquerda(t, z->pai->pai);
            }
        }
    }
    t->raiz->cor = PRETO;
}

int inserir(Arvore *t, int valor) {
    No *y = t->nil;
    No *x = t->raiz;
    while (x != t->nil) {
        y = x;
        if (valor == x->valor) {
            return 0;
        }
        x = (valor < x->valor) ? x->esq : x->dir;
    }
    No *z = criarNo(t, valor);
    z->pai = y;
    if (y == t->nil) {
        t->raiz = z;
    } else if (valor < y->valor) {
        y->esq = z;
    } else {
        y->dir = z;
    }
    corrigirInsercao(t, z);
    return 1;
}

No *buscarNo(Arvore *t, int valor) {
    No *x = t->raiz;
    while (x != t->nil && x->valor != valor) {
        x = (valor < x->valor) ? x->esq : x->dir;
    }
    return x;
}

int buscar(Arvore *t, int valor) {
    return buscarNo(t, valor) != t->nil;
}

No *minimo(Arvore *t, No *x) {
    while (x->esq != t->nil) {
        x = x->esq;
    }
    return x;
}

void transplantar(Arvore *t, No *u, No *v) {
    if (u->pai == t->nil) {
        t->raiz = v;
    } else if (u == u->pai->esq) {
        u->pai->esq = v;
    } else {
        u->pai->dir = v;
    }
    v->pai = u->pai;
}

void corrigirRemocao(Arvore *t, No *x) {
    while (x != t->raiz && x->cor == PRETO) {
        if (x == x->pai->esq) {
            No *w = x->pai->dir;
            if (w->cor == VERMELHO) {
                w->cor = PRETO;
                x->pai->cor = VERMELHO;
                rotacaoEsquerda(t, x->pai);
                w = x->pai->dir;
            }
            if (w->esq->cor == PRETO && w->dir->cor == PRETO) {
                w->cor = VERMELHO;
                x = x->pai;
            } else {
                if (w->dir->cor == PRETO) {
                    w->esq->cor = PRETO;
                    w->cor = VERMELHO;
                    rotacaoDireita(t, w);
                    w = x->pai->dir;
                }
                w->cor = x->pai->cor;
                x->pai->cor = PRETO;
                w->dir->cor = PRETO;
                rotacaoEsquerda(t, x->pai);
                x = t->raiz;
            }
        } else {
            No *w = x->pai->esq;
            if (w->cor == VERMELHO) {
                w->cor = PRETO;
                x->pai->cor = VERMELHO;
                rotacaoDireita(t, x->pai);
                w = x->pai->esq;
            }
            if (w->dir->cor == PRETO && w->esq->cor == PRETO) {
                w->cor = VERMELHO;
                x = x->pai;
            } else {
                if (w->esq->cor == PRETO) {
                    w->dir->cor = PRETO;
                    w->cor = VERMELHO;
                    rotacaoEsquerda(t, w);
                    w = x->pai->esq;
                }
                w->cor = x->pai->cor;
                x->pai->cor = PRETO;
                w->esq->cor = PRETO;
                rotacaoDireita(t, x->pai);
                x = t->raiz;
            }
        }
    }
    x->cor = PRETO;
}

int remover(Arvore *t, int valor) {
    No *z = buscarNo(t, valor);
    if (z == t->nil) {
        return 0;
    }
    No *y = z;
    No *x;
    Cor corOriginal = y->cor;
    if (z->esq == t->nil) {
        x = z->dir;
        transplantar(t, z, z->dir);
    } else if (z->dir == t->nil) {
        x = z->esq;
        transplantar(t, z, z->esq);
    } else {
        y = minimo(t, z->dir);
        corOriginal = y->cor;
        x = y->dir;
        if (y->pai == z) {
            x->pai = y;
        } else {
            transplantar(t, y, y->dir);
            y->dir = z->dir;
            y->dir->pai = y;
        }
        transplantar(t, z, y);
        y->esq = z->esq;
        y->esq->pai = y;
        y->cor = z->cor;
    }
    free(z);
    if (corOriginal == PRETO) {
        corrigirRemocao(t, x);
    }
    t->nil->pai = t->nil;
    return 1;
}

const char *nomeCor(Cor c) {
    return c == VERMELHO ? "VERMELHO" : "PRETO";
}

void preOrdem(Arvore *t, No *n) {
    if (n == t->nil) {
        return;
    }
    printf("%d(%c) ", n->valor, n->cor == VERMELHO ? 'V' : 'P');
    preOrdem(t, n->esq);
    preOrdem(t, n->dir);
}

void emOrdem(Arvore *t, No *n) {
    if (n == t->nil) {
        return;
    }
    emOrdem(t, n->esq);
    printf("%d(%c) ", n->valor, n->cor == VERMELHO ? 'V' : 'P');
    emOrdem(t, n->dir);
}

void posOrdem(Arvore *t, No *n) {
    if (n == t->nil) {
        return;
    }
    posOrdem(t, n->esq);
    posOrdem(t, n->dir);
    printf("%d(%c) ", n->valor, n->cor == VERMELHO ? 'V' : 'P');
}

int altura(Arvore *t, No *n) {
    if (n == t->nil) {
        return 0;
    }
    int e = altura(t, n->esq);
    int d = altura(t, n->dir);
    return 1 + (e > d ? e : d);
}

int alturaNegra(Arvore *t, No *n) {
    if (n == t->nil) {
        return 0;
    }
    if (n->cor == VERMELHO && (n->esq->cor == VERMELHO || n->dir->cor == VERMELHO)) {
        return -1;
    }
    int e = alturaNegra(t, n->esq);
    int d = alturaNegra(t, n->dir);
    if (e == -1 || d == -1 || e != d) {
        return -1;
    }
    return e + (n->cor == PRETO ? 1 : 0);
}

int arvoreValida(Arvore *t) {
    if (t->raiz == t->nil) {
        return 1;
    }
    if (t->raiz->cor != PRETO) {
        return 0;
    }
    return alturaNegra(t, t->raiz) != -1;
}

void exibirNos(Arvore *t, No *n) {
    if (n == t->nil) {
        return;
    }
    exibirNos(t, n->esq);
    printf("Nó %4d | cor: %-8s | pai: ", n->valor, nomeCor(n->cor));
    if (n->pai == t->nil) {
        printf("---- ");
    } else {
        printf("%4d ", n->pai->valor);
    }
    printf("| altura da subárvore: %d\n", altura(t, n));
    exibirNos(t, n->dir);
}

void exibirEstrutura(Arvore *t, No *n, int nivel) {
    if (n == t->nil) {
        return;
    }
    exibirEstrutura(t, n->dir, nivel + 1);
    for (int i = 0; i < nivel; i++) {
        printf("      ");
    }
    printf("%d[%c]\n", n->valor, n->cor == VERMELHO ? 'V' : 'P');
    exibirEstrutura(t, n->esq, nivel + 1);
}

void exibirInformacoes(Arvore *t) {
    if (t->raiz == t->nil) {
        printf("Árvore vazia.\n");
        return;
    }
    printf("\nAltura da árvore: %d\n", altura(t, t->raiz));
    int bh = alturaNegra(t, t->raiz);
    if (bh != -1) {
        printf("Altura negra: %d\n", bh);
    }
    printf("Raiz: %d (%s)\n\n", t->raiz->valor, nomeCor(t->raiz->cor));
    exibirNos(t, t->raiz);
    printf("\nEstrutura (raiz à esquerda, V = vermelho, P = preto):\n\n");
    exibirEstrutura(t, t->raiz, 0);
    printf("\nPropriedades rubro-negras: %s\n", arvoreValida(t) ? "MANTIDAS" : "VIOLADAS");
}

void liberarNos(Arvore *t, No *n) {
    if (n == t->nil) {
        return;
    }
    liberarNos(t, n->esq);
    liberarNos(t, n->dir);
    free(n);
}

void destruirArvore(Arvore *t) {
    liberarNos(t, t->raiz);
    free(t->nil);
    free(t);
}

int lerInteiro(const char *mensagem, int *valor) {
    printf("%s", mensagem);
    int r = scanf("%d", valor);
    if (r == EOF) {
        exit(0);
    }
    if (r != 1) {
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {
        }
        return 0;
    }
    return 1;
}

void menuPercurso(Arvore *t) {
    int opcao;
    printf("\n1 - Pré-ordem\n2 - Em ordem\n3 - Pós-ordem\n");
    if (!lerInteiro("Escolha: ", &opcao)) {
        printf("Entrada inválida.\n");
        return;
    }
    if (t->raiz == t->nil && opcao >= 1 && opcao <= 3) {
        printf("Árvore vazia.\n");
        return;
    }
    switch (opcao) {
        case 1:
            printf("Pré-ordem: ");
            preOrdem(t, t->raiz);
            printf("\n");
            break;
        case 2:
            printf("Em ordem: ");
            emOrdem(t, t->raiz);
            printf("\n");
            break;
        case 3:
            printf("Pós-ordem: ");
            posOrdem(t, t->raiz);
            printf("\n");
            break;
        default:
            printf("Opção inválida.\n");
    }
}

int main(void) {
#ifdef _WIN32
    SetConsoleOutputCP(65001);
#endif
    Arvore *t = criarArvore();
    int opcao, valor;

    do {
        printf("\n===== ÁRVORE RUBRO-NEGRA =====\n");
        printf("1 - Inserir valor\n");
        printf("2 - Buscar valor\n");
        printf("3 - Remover valor\n");
        printf("4 - Percorrer árvore\n");
        printf("5 - Exibir altura e cores dos nós\n");
        printf("0 - Sair\n");
        if (!lerInteiro("Escolha: ", &opcao)) {
            printf("Entrada inválida.\n");
            opcao = -1;
            continue;
        }

        switch (opcao) {
            case 1:
                if (!lerInteiro("Valor a inserir: ", &valor)) {
                    printf("Entrada inválida.\n");
                    break;
                }
                if (inserir(t, valor)) {
                    printf("Valor %d inserido.\n", valor);
                } else {
                    printf("Valor %d já existe. Duplicatas são ignoradas.\n", valor);
                }
                break;
            case 2:
                if (!lerInteiro("Valor a buscar: ", &valor)) {
                    printf("Entrada inválida.\n");
                    break;
                }
                if (buscar(t, valor)) {
                    printf("Valor %d encontrado.\n", valor);
                } else {
                    printf("Valor %d não encontrado.\n", valor);
                }
                break;
            case 3:
                if (!lerInteiro("Valor a remover: ", &valor)) {
                    printf("Entrada inválida.\n");
                    break;
                }
                if (remover(t, valor)) {
                    printf("Valor %d removido.\n", valor);
                } else {
                    printf("Valor %d não encontrado.\n", valor);
                }
                break;
            case 4:
                menuPercurso(t);
                break;
            case 5:
                exibirInformacoes(t);
                break;
            case 0:
                printf("Encerrando e liberando memória...\n");
                break;
            default:
                printf("Opção inválida.\n");
        }
    } while (opcao != 0);

    destruirArvore(t);
    return 0;
}