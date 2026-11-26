#include <stdio.h>
#include <stdlib.h>

/*
    ============================================================
    ÁRVORE AVL
    ============================================================

    Construída a partir da BST (Parte 1), com balanceamento automático.

    Regras:
    - Valores menores ficam à esquerda.
    - Valores maiores ficam à direita.
    - Valores repetidos serão ignorados.
    - Fator de balanceamento (FB) = altura(esquerda) - altura(direita)
    - Em uma AVL, o FB de todo nó deve estar em {-1, 0, 1}.

    Convenção de altura:
    - Árvore vazia (NULL) tem altura 0.
    - Um nó folha tem altura 1.
*/


/* ============================================================
   ESTRUTURA DO NÓ (com o campo altura)
   ============================================================ */

typedef struct No {
    int inteiro;
    int altura;
    struct No *esquerda;
    struct No *direita;
} No;


/* ============================================================
   FUNÇÕES AUXILIARES: ALTURA, MÁXIMO E FATOR DE BALANCEAMENTO
   ============================================================ */

int altura(No *no) {

    if (no == NULL) {
        return 0;
    }

    return no->altura;
}

int maximo(int a, int b) {

    return (a > b) ? a : b;
}

void atualizarAltura(No *no) {

    if (no != NULL) {
        no->altura = 1 + maximo(altura(no->esquerda), altura(no->direita));
    }
}

int fatorBalanceamento(No *no) {

    if (no == NULL) {
        return 0;
    }

    return altura(no->esquerda) - altura(no->direita);
}


/* ============================================================
   FUNÇÃO PARA CRIAR UM NOVO NÓ
   ============================================================ */

No *criarNo(int valor) {

    No *novoNo = (No *) malloc(sizeof(No));

    if (novoNo == NULL) {
        printf("Erro: nao foi possivel alocar memoria.\n");
        return NULL;
    }

    novoNo->inteiro = valor;
    novoNo->altura = 1;
    novoNo->esquerda = NULL;
    novoNo->direita = NULL;

    return novoNo;
}


/* ============================================================
   ROTAÇÕES
   ============================================================ */

/*
    Rotação simples à direita (caso Esquerda-Esquerda)

          y                x
         / \              / \
        x   C    ==>     A   y
       / \                  / \
      A   B                B   C
*/
No *rotacaoDireita(No *y) {

    No *x = y->esquerda;
    No *B = x->direita;

    /* Rotação */
    x->direita = y;
    y->esquerda = B;

    /* Atualiza alturas (primeiro y, que agora é filho de x) */
    atualizarAltura(y);
    atualizarAltura(x);

    return x;
}

/*
    Rotação simples à esquerda (caso Direita-Direita)

        x                    y
       / \                  / \
      A   y      ==>       x   C
         / \              / \
        B   C            A   B
*/
No *rotacaoEsquerda(No *x) {

    No *y = x->direita;
    No *B = y->esquerda;

    /* Rotação */
    y->esquerda = x;
    x->direita = B;

    /* Atualiza alturas (primeiro x, que agora é filho de y) */
    atualizarAltura(x);
    atualizarAltura(y);

    return y;
}

/*
    Rotação dupla esquerda-direita (caso Esquerda-Direita)
    Rotação à esquerda no filho esquerdo, depois à direita no nó.
*/
No *rotacaoEsquerdaDireita(No *no) {

    no->esquerda = rotacaoEsquerda(no->esquerda);

    return rotacaoDireita(no);
}

/*
    Rotação dupla direita-esquerda (caso Direita-Esquerda)
    Rotação à direita no filho direito, depois à esquerda no nó.
*/
No *rotacaoDireitaEsquerda(No *no) {

    no->direita = rotacaoDireita(no->direita);

    return rotacaoEsquerda(no);
}


/* ============================================================
   REBALANCEAMENTO
   Atualiza a altura do nó e aplica a rotação adequada
   caso o fator de balanceamento saia de [-1, 1].
   ============================================================ */

No *balancear(No *no) {

    int fb;

    if (no == NULL) {
        return NULL;
    }

    atualizarAltura(no);

    fb = fatorBalanceamento(no);

    /* Desbalanceado para a esquerda */
    if (fb > 1) {

        if (fatorBalanceamento(no->esquerda) >= 0) {
            /* Caso Esquerda-Esquerda */
            return rotacaoDireita(no);
        }

        /* Caso Esquerda-Direita */
        return rotacaoEsquerdaDireita(no);
    }

    /* Desbalanceado para a direita */
    if (fb < -1) {

        if (fatorBalanceamento(no->direita) <= 0) {
            /* Caso Direita-Direita */
            return rotacaoEsquerda(no);
        }

        /* Caso Direita-Esquerda */
        return rotacaoDireitaEsquerda(no);
    }

    return no;
}


/* ============================================================
   FUNÇÃO DE INSERÇÃO (COM BALANCEAMENTO)
   ============================================================ */

No *inserir(No *raiz, int valor) {

    /* Se chegamos a uma posição vazia, criamos o nó */
    if (raiz == NULL) {
        return criarNo(valor);
    }

    /* Valor menor: vai para a esquerda */
    if (valor < raiz->inteiro) {
        raiz->esquerda = inserir(raiz->esquerda, valor);
    }

    /* Valor maior: vai para a direita */
    else if (valor > raiz->inteiro) {
        raiz->direita = inserir(raiz->direita, valor);
    }

    /* Valor igual: valores repetidos serão ignorados. */
    else {
        return raiz;
    }

    /* No caminho de volta: atualiza altura e rebalanceia */
    return balancear(raiz);
}


/* ============================================================
   FUNÇÃO DE BUSCA
   ============================================================ */

No *buscar(No *raiz, int valor) {

    /* Árvore vazia ou valor não encontrado */
    if (raiz == NULL) {
        return NULL;
    }

    /* Encontrou o valor */
    if (valor == raiz->inteiro) {
        return raiz;
    }

    /* Procura na esquerda */
    if (valor < raiz->inteiro) {
        return buscar(raiz->esquerda, valor);
    }

    /* Procura na direita */
    return buscar(raiz->direita, valor);
}


/* ============================================================
   FUNÇÃO PARA ENCONTRAR O MENOR VALOR
   ============================================================ */

No *menorNo(No *raiz) {

    No *atual = raiz;

    /*
        O menor elemento de uma BST está no
        nó mais à esquerda.
    */
    while (atual != NULL && atual->esquerda != NULL) {
        atual = atual->esquerda;
    }

    return atual;
}


/* ============================================================
   FUNÇÃO DE REMOÇÃO (COM BALANCEAMENTO)
   ============================================================ */

No *remover(No *raiz, int valor) {

    /* Caso o valor não esteja na árvore */
    if (raiz == NULL) {
        return NULL;
    }

    /* Procurando o valor na esquerda */
    if (valor < raiz->inteiro) {

        raiz->esquerda = remover(raiz->esquerda, valor);
    }

    /* Procurando o valor na direita */
    else if (valor > raiz->inteiro) {

        raiz->direita = remover(raiz->direita, valor);
    }

    /*
        Encontramos o nó que deve ser removido.
    */
    else {

        /* ====================================================
           CASO 1: NÓ FOLHA
           Não possui filhos.
           ==================================================== */

        if (raiz->esquerda == NULL &&
            raiz->direita == NULL) {

            free(raiz);
            return NULL;
        }


        /* ====================================================
           CASO 2: NÓ COM APENAS FILHO DIREITO
           ==================================================== */

        if (raiz->esquerda == NULL) {

            No *auxiliar = raiz->direita;

            free(raiz);

            return auxiliar;
        }


        /* ====================================================
           CASO 2: NÓ COM APENAS FILHO ESQUERDO
           ==================================================== */

        if (raiz->direita == NULL) {

            No *auxiliar = raiz->esquerda;

            free(raiz);

            return auxiliar;
        }


        /* ====================================================
           CASO 3: NÓ COM DOIS FILHOS

           Utilizamos o sucessor in-order:
           menor elemento da subárvore direita.
           ==================================================== */

        No *sucessor = menorNo(raiz->direita);

        /* Copia o valor do sucessor para o nó atual */
        raiz->inteiro = sucessor->inteiro;

        /*
            Remove o sucessor da subárvore direita.
        */
        raiz->direita = remover(raiz->direita, sucessor->inteiro);
    }

    /* No caminho de volta até a raiz: atualiza altura e rebalanceia */
    return balancear(raiz);
}


/* ============================================================
   PERCURSO PRÉ-ORDEM
   ============================================================ */

void preOrdem(No *raiz) {

    if (raiz != NULL) {

        printf("%d ", raiz->inteiro);

        preOrdem(raiz->esquerda);

        preOrdem(raiz->direita);
    }
}


/* ============================================================
   PERCURSO EM ORDEM
   ============================================================ */

void emOrdem(No *raiz) {

    if (raiz != NULL) {

        emOrdem(raiz->esquerda);

        printf("%d ", raiz->inteiro);

        emOrdem(raiz->direita);
    }
}


/* ============================================================
   PERCURSO PÓS-ORDEM
   ============================================================ */

void posOrdem(No *raiz) {

    if (raiz != NULL) {

        posOrdem(raiz->esquerda);

        posOrdem(raiz->direita);

        printf("%d ", raiz->inteiro);
    }
}


/* ============================================================
   EXIBIÇÃO DA ALTURA E DO FATOR DE BALANCEAMENTO
   ============================================================ */

/*
    Lista cada nó (em ordem) com sua altura e seu fator
    de balanceamento. Retorna 1 se todos os nós estão
    dentro do intervalo permitido da AVL, ou 0 caso contrário.
*/
int exibirBalanceamento(No *raiz) {

    int okEsq, okDir, fb, ok;

    if (raiz == NULL) {
        return 1;
    }

    okEsq = exibirBalanceamento(raiz->esquerda);

    fb = fatorBalanceamento(raiz);
    ok = (fb >= -1 && fb <= 1);

    printf("  No %-6d | altura = %-3d | FB = %-2d %s\n",
           raiz->inteiro, raiz->altura, fb, ok ? "" : "<-- DESBALANCEADO");

    okDir = exibirBalanceamento(raiz->direita);

    return okEsq && ok && okDir;
}

/*
    Desenha a árvore "deitada": a raiz fica à esquerda,
    a subárvore direita em cima e a esquerda embaixo.
    Cada nó é mostrado como valor(FB).
*/
void desenharArvore(No *raiz, int nivel) {

    int i;

    if (raiz == NULL) {
        return;
    }

    desenharArvore(raiz->direita, nivel + 1);

    for (i = 0; i < nivel; i++) {
        printf("      ");
    }
    printf("%d(%d)\n", raiz->inteiro, fatorBalanceamento(raiz));

    desenharArvore(raiz->esquerda, nivel + 1);
}

void exibirAlturaEBalanceamento(No *raiz) {

    int valida;

    printf("\n===== ALTURA E FATOR DE BALANCEAMENTO =====\n");

    if (raiz == NULL) {
        printf("A arvore esta vazia (altura = 0).\n");
        return;
    }

    printf("Altura da arvore: %d\n\n", altura(raiz));

    printf("Nos (em ordem):\n");
    valida = exibirBalanceamento(raiz);

    printf("\nEstrutura (raiz a esquerda; formato valor(FB)):\n\n");
    desenharArvore(raiz, 0);

    printf("\nPropriedade AVL: %s\n",
           valida ? "mantida (todos os FB estao entre -1 e 1)."
                  : "VIOLADA!");
}


/* ============================================================
   FUNÇÃO PARA LIBERAR TODA A ÁRVORE
   ============================================================ */

void liberarArvore(No *raiz) {

    if (raiz != NULL) {

        liberarArvore(raiz->esquerda);

        liberarArvore(raiz->direita);

        free(raiz);
    }
}


/* ============================================================
   SUBMENU DE PERCURSOS
   ============================================================ */

void menuPercursos(No *raiz) {

    int opcao;

    do {

        printf("\n===== PERCORRER ARVORE =====\n");
        printf("1 - Pre-ordem\n");
        printf("2 - Em ordem\n");
        printf("3 - Pos-ordem\n");
        printf("0 - Voltar\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);

        switch (opcao) {

            case 1:
                printf("\nPre-ordem: ");
                preOrdem(raiz);
                printf("\n");
                break;

            case 2:
                printf("\nEm ordem: ");
                emOrdem(raiz);
                printf("\n");
                break;

            case 3:
                printf("\nPos-ordem: ");
                posOrdem(raiz);
                printf("\n");
                break;

            case 0:
                break;

            default:
                printf("\nOpcao invalida.\n");
        }

    } while (opcao != 0);
}


/* ============================================================
   FUNÇÃO PRINCIPAL
   ============================================================ */

int main() {

    No *raiz = NULL;

    int opcao;
    int valor;

    do {

        printf("\n====================================\n");
        printf("            ARVORE AVL\n");
        printf("====================================\n");
        printf("1 - Inserir valor\n");
        printf("2 - Buscar valor\n");
        printf("3 - Remover valor\n");
        printf("4 - Percorrer arvore\n");
        printf("5 - Exibir altura e fator de balanceamento\n");
        printf("0 - Sair\n");
        printf("Escolha uma opcao: ");

        if (scanf("%d", &opcao) != 1) {
            /* Entrada inválida: encerra liberando a memória */
            opcao = 0;
        }

        switch (opcao) {

            case 1:

                printf("Digite o valor a inserir: ");
                scanf("%d", &valor);

                if (buscar(raiz, valor) != NULL) {

                    printf("O valor %d ja existe na arvore.\n", valor);

                } else {

                    raiz = inserir(raiz, valor);

                    printf("Valor %d inserido com sucesso.\n", valor);
                }

                break;


            case 2:

                printf("Digite o valor a buscar: ");
                scanf("%d", &valor);

                if (buscar(raiz, valor) != NULL) {

                    printf("O valor %d esta presente na arvore.\n", valor);

                } else {

                    printf("O valor %d nao esta presente na arvore.\n", valor);
                }

                break;


            case 3:

                printf("Digite o valor a remover: ");
                scanf("%d", &valor);

                if (buscar(raiz, valor) == NULL) {

                    printf("O valor %d nao foi encontrado na arvore.\n", valor);

                } else {

                    raiz = remover(raiz, valor);

                    printf("Valor %d removido com sucesso.\n", valor);
                }

                break;


            case 4:

                menuPercursos(raiz);

                break;


            case 5:

                exibirAlturaEBalanceamento(raiz);

                break;


            case 0:

                liberarArvore(raiz);

                printf("\nMemoria liberada.\n");
                printf("Programa encerrado.\n");

                break;


            default:

                printf("\nOpcao invalida.\n");
        }

    } while (opcao != 0);

    return 0;
}
