#ifndef ARVORE_BINARIA_H
#define ARVORE_BINARIA_H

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
    struct _no_arvore_ * esq;
    struct _no_arvore_ * dir;
} No;

typedef struct {
    No * raiz;
} Arvore;

Arvore * cria_arvore(void);
void imprime(Arvore * arvore);

No * busca(Arvore * arvore, Elemento e);
Boolean insere(Arvore * arvore, No * pai, Elemento e, int lado);
Boolean remove_no(Arvore * arvore, No * no);

No * busca_bin(Arvore * arvore, Elemento e);
Boolean insere_ord(Arvore * arvore, Elemento e);
Boolean remove_ord(Arvore * arvore, No * no);

void display(Arvore * arvore);

#endif
