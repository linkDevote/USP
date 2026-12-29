#include <stdio.h>
#include <stdlib.h>

#include "arvore_binaria.h"

///////////////////////////////////////////////////////////////////////////////////////////
// Adaptador para o módulo compartilhado de debug                                      //
///////////////////////////////////////////////////////////////////////////////////////////

static int bin_no_valor(const void * p) { return ((const No *)p)->valor; }
static const void * bin_no_esq(const void * p) { return ((const No *)p)->esq; }
static const void * bin_no_dir(const void * p) { return ((const No *)p)->dir; }

static DebugArvoreAdapter bin_adapter(const Arvore * arvore) {
    DebugArvoreAdapter ad = {
        .raiz = arvore ? arvore->raiz : NULL,
        .valor = bin_no_valor,
        .esq = bin_no_esq,
        .dir = bin_no_dir,
        .balanco = NULL
    };
    return ad;
}

void display(Arvore * arvore) {
    DebugArvoreAdapter ad = bin_adapter(arvore);
    debug_display_arvore(&ad);
}

///////////////////////////////////////////////////////////////////////////////////////////
// Operações comuns                                                                      //
///////////////////////////////////////////////////////////////////////////////////////////

Arvore * cria_arvore(void) {
    Arvore * arvore = (Arvore *)malloc(sizeof(Arvore));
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

void imprime(Arvore * arvore) {
    printf("Elementos na arvore:");
    if (arvore) imprime_rec(arvore->raiz);
    printf("\n");
}

///////////////////////////////////////////////////////////////////////////////////////////
// Árvore binária de propósito geral                                                    //
///////////////////////////////////////////////////////////////////////////////////////////

static No * busca_rec(const DebugArvoreAdapter * ad, No * no, Elemento e) {
    No * aux;
    if (no) {
        if (debug_esta_ativo()) debug_display_no(ad, no);
        if (no->valor == e) return no;

        aux = busca_rec(ad, no->esq, e);
        if (aux) return aux;

        return busca_rec(ad, no->dir, e);
    }
    return NULL;
}

No * busca(Arvore * arvore, Elemento e) {
    if (!arvore) return NULL;
    DebugArvoreAdapter ad = bin_adapter(arvore);
    return busca_rec(&ad, arvore->raiz, e);
}

Boolean insere(Arvore * arvore, No * pai, Elemento e, int lado) {
    if (!arvore || busca(arvore, e)) return FALSE;

    No * novo = (No *)malloc(sizeof(No));
    if (!novo) return FALSE;
    novo->valor = e;
    novo->esq = NULL;
    novo->dir = NULL;

    if (pai) {
        if (lado == ESQUERDO) {
            novo->esq = pai->esq;
            pai->esq = novo;
        } else {
            novo->dir = pai->dir;
            pai->dir = novo;
        }
        return TRUE;
    }

    if (!arvore->raiz) {
        arvore->raiz = novo;
        return TRUE;
    }

    free(novo);
    return FALSE;
}

static No * encontra_pai(No * raiz, const No * no) {
    No * aux;
    if (!raiz) return NULL;
    if (raiz->esq == no || raiz->dir == no) return raiz;

    aux = encontra_pai(raiz->esq, no);
    if (aux) return aux;
    return encontra_pai(raiz->dir, no);
}

static Boolean remove_no_rec(Arvore * arvore, No * pai, No * no) {
    if (!no) return FALSE;

    if (no->esq || no->dir) {
        No * a_remover = no->esq ? no->esq : no->dir;
        no->valor = a_remover->valor;
        return remove_no_rec(arvore, no, a_remover);
    }

    if (pai) {
        if (pai->esq == no) pai->esq = NULL;
        else if (pai->dir == no) pai->dir = NULL;
    } else {
        arvore->raiz = NULL;
    }

    free(no);
    return TRUE;
}

Boolean remove_no(Arvore * arvore, No * no) {
    if (!arvore || !no) return FALSE;
    return remove_no_rec(arvore, encontra_pai(arvore->raiz, no), no);
}

///////////////////////////////////////////////////////////////////////////////////////////
// Árvore binária de busca (ABB)                                                         //
///////////////////////////////////////////////////////////////////////////////////////////

static No * busca_bin_rec(const DebugArvoreAdapter * ad, No * no, Elemento e) {
    if (no) {
        if (debug_esta_ativo()) debug_display_no(ad, no);
        if (no->valor == e) return no;
        if (e < no->valor) return busca_bin_rec(ad, no->esq, e);
        return busca_bin_rec(ad, no->dir, e);
    }
    return NULL;
}

No * busca_bin(Arvore * arvore, Elemento e) {
    if (!arvore) return NULL;
    DebugArvoreAdapter ad = bin_adapter(arvore);
    return busca_bin_rec(&ad, arvore->raiz, e);
}

static Boolean insere_ord_rec(No * raiz, No * novo) {
    if (novo->valor == raiz->valor) {
        free(novo);
        return FALSE;
    }
    if (novo->valor < raiz->valor) {
        if (raiz->esq) return insere_ord_rec(raiz->esq, novo);
        raiz->esq = novo;
    } else {
        if (raiz->dir) return insere_ord_rec(raiz->dir, novo);
        raiz->dir = novo;
    }
    return TRUE;
}

Boolean insere_ord(Arvore * arvore, Elemento e) {
    if (!arvore) return FALSE;
    No * novo = (No *)malloc(sizeof(No));
    if (!novo) return FALSE;
    novo->valor = e;
    novo->esq = NULL;
    novo->dir = NULL;

    if (!arvore->raiz) {
        arvore->raiz = novo;
        return TRUE;
    }
    return insere_ord_rec(arvore->raiz, novo);
}

static No * encontra_menor(No * raiz) {
    while (raiz && raiz->esq) raiz = raiz->esq;
    return raiz;
}

static No * encontra_maior(No * raiz) {
    while (raiz && raiz->dir) raiz = raiz->dir;
    return raiz;
}

static No * encontra_pai_ord(No * raiz, const No * no) {
    if (!raiz) return NULL;
    if (raiz->esq == no || raiz->dir == no) return raiz;
    if (no->valor < raiz->valor) return encontra_pai_ord(raiz->esq, no);
    if (no->valor > raiz->valor) return encontra_pai_ord(raiz->dir, no);
    return NULL;
}

Boolean remove_ord(Arvore * arvore, No * no) {
    if (!arvore || !no) return FALSE;

    if (no->dir || no->esq) {
        No * a_remover = no->dir ? encontra_menor(no->dir) : encontra_maior(no->esq);
        Elemento valor_promovido = a_remover->valor;
        Boolean ok = remove_ord(arvore, a_remover);
        no->valor = valor_promovido;
        return ok;
    }

    No * pai = encontra_pai_ord(arvore->raiz, no);
    if (pai) {
        if (pai->esq == no) pai->esq = NULL;
        else if (pai->dir == no) pai->dir = NULL;
    } else {
        arvore->raiz = NULL;
    }
    free(no);
    return TRUE;
}
