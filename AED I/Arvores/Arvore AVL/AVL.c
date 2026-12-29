#include <stdio.h>
#include <stdlib.h>

#include "AVL.h"

static int balanco_no(const No * no);

///////////////////////////////////////////////////////////////////////////////////////////
// Adaptador para o módulo compartilhado de debug                                      //
///////////////////////////////////////////////////////////////////////////////////////////

static int avl_no_valor(const void * p) { return ((const No *)p)->valor; }
static const void * avl_no_esq(const void * p) { return ((const No *)p)->esq; }
static const void * avl_no_dir(const void * p) { return ((const No *)p)->dir; }
static int avl_no_balanco(const void * p) { return balanco_no((const No *)p); }

static DebugArvoreAdapter avl_adapter(const Arvore_AVL * arvore) {
    DebugArvoreAdapter ad = {
        .raiz = arvore ? arvore->raiz : NULL,
        .valor = avl_no_valor,
        .esq = avl_no_esq,
        .dir = avl_no_dir,
        .balanco = avl_no_balanco
    };
    return ad;
}

void display(Arvore_AVL * arvore) {
    DebugArvoreAdapter ad = avl_adapter(arvore);
    debug_display_arvore(&ad);
}

///////////////////////////////////////////////////////////////////////////////////////////
// Operações elementares                                                                 //
///////////////////////////////////////////////////////////////////////////////////////////

Arvore_AVL * cria_arvore(void) {
    Arvore_AVL * arvore = (Arvore_AVL *)malloc(sizeof(Arvore_AVL));
    if (arvore) arvore->raiz = NULL;
    return arvore;
}

static void imprime_rec(const No * no) {
    if (no) {
        imprime_rec(no->esq);
        printf(" %d", no->valor);
        imprime_rec(no->dir);
    }
}

void imprime(Arvore_AVL * arvore) {
    printf("Elementos na arvore:");
    if (arvore) imprime_rec(arvore->raiz);
    printf("\n");
}

static No * busca_AVL_rec(const DebugArvoreAdapter * ad, No * no, Elemento e) {
    if (no) {
        if (debug_esta_ativo()) debug_display_no(ad, no);

        if (no->valor == e) return no;
        if (e < no->valor) return busca_AVL_rec(ad, no->esq, e);
        return busca_AVL_rec(ad, no->dir, e);
    }
    return NULL;
}

No * busca_AVL(Arvore_AVL * arvore, Elemento e) {
    if (!arvore) return NULL;
    DebugArvoreAdapter ad = avl_adapter(arvore);
    return busca_AVL_rec(&ad, arvore->raiz, e);
}

static int max_int(int a, int b) {
    return a > b ? a : b;
}

static int altura_no(const No * no) {
    return no ? no->h : -1;
}

static int balanco_no(const No * no) {
    if (!no) return 0;
    return altura_no(no->dir) - altura_no(no->esq);
}

static void atualiza_altura(No * no) {
    if (!no) return;
    no->h = max_int(altura_no(no->esq), altura_no(no->dir)) + 1;
}

static No * rotacao_simples_direita(No * y) {
    No * x = y->esq;
    No * t2 = x->dir;

    x->dir = y;
    y->esq = t2;

    atualiza_altura(y);
    atualiza_altura(x);
    return x;
}

static No * rotacao_simples_esquerda(No * x) {
    No * y = x->dir;
    No * t2 = y->esq;

    y->esq = x;
    x->dir = t2;

    atualiza_altura(x);
    atualiza_altura(y);
    return y;
}

static No * rebalancear_no(Arvore_AVL * arvore, No * raiz, No * pai) {
    int fb = balanco_no(raiz);
    No * rot = NULL;

    if (fb <= -2) {
        printf("No %d desbalanceado! h = %d, bal = %d\n", raiz->valor, raiz->h, fb);
        display(arvore);
        getchar();

        if (balanco_no(raiz->esq) > 0) {
            raiz->esq = rotacao_simples_esquerda(raiz->esq);
        }
        rot = rotacao_simples_direita(raiz);
    } else if (fb >= 2) {
        printf("No %d desbalanceado! h = %d, bal = %d\n", raiz->valor, raiz->h, fb);
        display(arvore);
        getchar();

        if (balanco_no(raiz->dir) < 0) {
            raiz->dir = rotacao_simples_direita(raiz->dir);
        }
        rot = rotacao_simples_esquerda(raiz);
    } else {
        return raiz;
    }

    if (pai) {
        if (pai->esq == raiz) pai->esq = rot;
        else if (pai->dir == raiz) pai->dir = rot;
    } else {
        arvore->raiz = rot;
    }

    return rot;
}

static Boolean insere_AVL_rec(Arvore_AVL * arvore, No * raiz, No * pai, No * novo) {
    Boolean r;

    if (novo->valor == raiz->valor) {
        free(novo);
        return FALSE;
    }

    if (novo->valor < raiz->valor) {
        if (raiz->esq) {
            r = insere_AVL_rec(arvore, raiz->esq, raiz, novo);
            if (!r) return FALSE;
        } else {
            raiz->esq = novo;
        }
    } else {
        if (raiz->dir) {
            r = insere_AVL_rec(arvore, raiz->dir, raiz, novo);
            if (!r) return FALSE;
        } else {
            raiz->dir = novo;
        }
    }

    atualiza_altura(raiz);
    rebalancear_no(arvore, raiz, pai);
    return TRUE;
}

Boolean insere_AVL(Arvore_AVL * arvore, Elemento e) {
    if (!arvore) return FALSE;

    No * novo = (No *)malloc(sizeof(No));
    if (!novo) return FALSE;

    novo->valor = e;
    novo->esq = NULL;
    novo->dir = NULL;
    novo->h = 0;

    if (!arvore->raiz) {
        arvore->raiz = novo;
        return TRUE;
    }

    return insere_AVL_rec(arvore, arvore->raiz, NULL, novo);
}

static No * encontra_menor(No * raiz) {
    while (raiz && raiz->esq) raiz = raiz->esq;
    return raiz;
}

static No * encontra_maior(No * raiz) {
    while (raiz && raiz->dir) raiz = raiz->dir;
    return raiz;
}

static Boolean remove_AVL_rec(Arvore_AVL * arvore, No * raiz, No * pai, Elemento e) {
    Boolean retorno;

    if (!raiz) return FALSE;

    if (raiz->valor == e) {
        if (raiz->dir) {
            No * sucessor = encontra_menor(raiz->dir);
            Elemento val_suc = sucessor->valor;
            raiz->valor = val_suc;
            retorno = remove_AVL_rec(arvore, raiz->dir, raiz, val_suc);
        } else if (raiz->esq) {
            No * antecessor = encontra_maior(raiz->esq);
            Elemento val_ant = antecessor->valor;
            raiz->valor = val_ant;
            retorno = remove_AVL_rec(arvore, raiz->esq, raiz, val_ant);
        } else {
            if (pai) {
                if (pai->esq == raiz) pai->esq = NULL;
                else if (pai->dir == raiz) pai->dir = NULL;
                atualiza_altura(pai);
            } else {
                arvore->raiz = NULL;
            }
            free(raiz);
            return TRUE;
        }
    } else if (e < raiz->valor) {
        retorno = remove_AVL_rec(arvore, raiz->esq, raiz, e);
    } else {
        retorno = remove_AVL_rec(arvore, raiz->dir, raiz, e);
    }

    if (!retorno) return FALSE;

    atualiza_altura(raiz);
    rebalancear_no(arvore, raiz, pai);
    return TRUE;
}

Boolean remove_AVL(Arvore_AVL * arvore, Elemento e) {
    if (!arvore) return FALSE;
    return remove_AVL_rec(arvore, arvore->raiz, NULL, e);
}
