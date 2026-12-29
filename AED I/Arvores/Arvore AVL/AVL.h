#ifndef AVL_H
#define AVL_H

#include "../debugger/debug_arvore.h"

#define FALSE 0
#define TRUE 1

#define INDEFINIDO -1
#define ESQUERDO 0
#define DIREITO 1

typedef int Elemento;
typedef int Boolean;

typedef struct _no_arvore_ {
    Elemento valor;
    int h;

    struct _no_arvore_ * esq;
    struct _no_arvore_ * dir;
} No;

typedef struct {
    No * raiz;
} Arvore_AVL;

Arvore_AVL * cria_arvore(void);
void imprime(Arvore_AVL * arvore);

No * busca_AVL(Arvore_AVL * arvore, Elemento e);
Boolean insere_AVL(Arvore_AVL * arvore, Elemento e);
Boolean remove_AVL(Arvore_AVL * arvore, Elemento e);

void display(Arvore_AVL * arvore);

#endif
