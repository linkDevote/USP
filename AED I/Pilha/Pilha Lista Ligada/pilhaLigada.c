#include <stdio.h>
#include <stdlib.h>

#include "pilhaLigada.h"

Pilha* criaLista(){
    Pilha* pilha = (Pilha*) malloc(sizeof(Pilha));
    pilha->primeiro =   NULL;
    pilha->tamanho = 0;

    return pilha;
}

void destroi(Pilha* pilha){
    No* p = pilha->primeiro;
    No* temp = NULL;

    while(p){
        temp = p;
        p = p->proximo;
        free(temp);
    }

    free(pilha->primeiro);
}

int tamanho(Pilha* pilha){
    return pilha->tamanho;
}

void imprime(Pilha* pilha){
    No* p = pilha->primeiro;

    printf("Pilha: ");
    while(p){
        printf(" %d", p->valor);
        p = p->proximo;
    }
    printf("\n");
}

Boolean push(Pilha* pilha, Elemento e){
    No* novo = (No*) malloc(sizeof(No));
    novo->valor = e;

    novo->proximo = pilha->primeiro;
    pilha->primeiro = novo;
    pilha->tamanho++;

    return TRUE;
}

Boolean pop(Pilha* pilha, Elemento* e){
    No* topo = pilha->primeiro;
    if(topo){
        *e = topo->valor;
        pilha->primeiro = topo->proximo;
        pilha->tamanho--;
        free(topo);

        return TRUE;
    }

    return FALSE;
}