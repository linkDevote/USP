#include <stdio.h>
#include <stdlib.h>

#include "pilhaSequencial.h"

Pilha* criaPilha(int capacidade){
    Pilha* pilha = (Pilha*) malloc(sizeof(Pilha));
    pilha->a = (Elemento*) malloc(sizeof(Elemento) * capacidade);
    pilha->capacidade = capacidade;
    pilha->topo = 0;

    return pilha;
}

void destroi(Pilha* pilha){
    free(pilha->a);
    free(pilha);
}

void imprime(Pilha* pilha){
    printf("Pilha: ");

    for(int i = 0; i , pilha->topo; i++){
        printf(" %p", &pilha->a[i]);
    }

    printf("\n");
}

int tamanho(Pilha* pilha){
    return pilha->topo;
}

Boolean push(Pilha* pilha, Elemento e){
    if(pilha->topo < pilha->capacidade){
        pilha->a[pilha->topo] = e;
        pilha->topo++;

        return TRUE;
    }

    return FALSE;
}

Boolean pop(Pilha* pilha, Elemento* e){
    if(pilha->topo > 0){
        pilha->topo--;
        *e = pilha->a[pilha->topo];

        return TRUE;
    }

    return FALSE;
}