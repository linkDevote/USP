#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "buscador.h"


long comparacoes = 0;

int comparaPalavras(char* a, char* b){
    comparacoes++;
    return strcmp(a, b);
}

// Registro
// void iniciaRegistro(Registro* reg, char* palavra);
// void adicionaLinha(Registro* reg, int linha);

void iniciaRegistro(Registro* reg, char* palavra){
    reg->palavra = (char*) malloc(strlen(palavra) + 1);
    strcpy(reg->palavra, palavra);

    reg->linhas = NULL;
    reg->numLinhas = 0;
    reg->ocorrencias = 0;
    reg->tamLinha = 0;
}

void adicionaLinha(Registro* reg, int linha){
    reg -> ocorrencias++;
    
    if(reg->numLinhas >0 && reg->linhas[reg->numLinhas -1] == linha) return;
    
    if(reg->numLinhas == reg->tamLinha){
        if(reg->tamLinha == 0) reg->tamLinha = 4;
        else reg->tamLinha = reg->tamLinha * 2;
        reg->linhas = (int*) realloc(reg->linhas, sizeof(int) * reg->tamLinha);
    }
    reg->linhas[reg->numLinhas] = linha;
    reg->numLinhas++;
}

// Funcoes Arvore
Arvore* criarArvore(){
    Arvore* arvore = (Arvore*) malloc(sizeof(Arvore));
    arvore->raiz = NULL;
    arvore->qtd = 0;
    arvore->altura = 0;
    
    return arvore;
}

void insereArvore(Arvore* arvore, char* palavra, int linha){
    No* atual = arvore->raiz;
    No* pai = NULL;
    No* novo;
    int cmp = 0;
    int nivel = 1;

    while(atual != NULL){
        cmp = comparaPalavras(palavra, atual->reg.palavra);
        if(cmp == 0){
            adicionaLinha(&atual->reg, linha);
            return;
        }
        pai = atual;
        if(cmp < 0) atual = atual->left;
        else atual = atual->right;
        nivel++;
    }

    novo = (No*) malloc(sizeof(No));
    iniciaRegistro(&novo->reg, palavra);
    adicionaLinha(&novo->reg, linha);
    novo->left = NULL;
    novo->right = NULL;

    if(pai == NULL) arvore->raiz = novo;
    else if(cmp < 0) pai->left = novo;
    else pai->right = novo;

    arvore->qtd++;
    if(nivel > arvore->altura) arvore->altura = nivel;
}
// 🕋
Registro* buscarArvore(Arvore* arvore, char* palavra){
    No* atual = arvore->raiz;
    int cmp;

    while(atual != NULL){
        cmp = comparaPalavras(palavra, atual->reg.palavra);
        if(cmp == 0) return &atual->reg;
        if(cmp < 0) atual = atual->left;
        else atual = atual->right;
    }
    return NULL;
}

static void liberaNos(No* no){
    if(no == NULL) return;
    liberaNos(no->left);
    liberaNos(no->right);
    free(no->reg.palavra);
    free(no->reg.linhas);
    free(no);
}

void liberaArvore(Arvore* arvore){
    liberaNos(arvore->raiz);
    free(arvore);
}

// Funcoes Lista
Lista* criaLista(int tamanho){
    Lista* lista = (Lista*) malloc(sizeof(Lista));
    lista->tamanho = tamanho;
    lista->qtdAtual = 0;
    lista->reg = (Registro*) malloc(sizeof(Registro) * tamanho);
    return lista;
}

void insereLista(Lista* lista, char* palavra, int linha){
    int i;

    for(i = 0; i < lista->qtdAtual; i++){
        if(comparaPalavras(palavra, lista->reg[i].palavra) == 0){
            adicionaLinha(&lista->reg[i], linha);
            return;
        }
    }

    if(lista->qtdAtual == lista->tamanho){ //para caso estourar
        lista->tamanho = lista->tamanho * 2;
        lista->reg = (Registro*) realloc(lista->reg, sizeof(Registro) * lista->tamanho);
    }

    iniciaRegistro(&lista->reg[lista->qtdAtual], palavra);
    adicionaLinha(&lista->reg[lista->qtdAtual], linha);
    lista->qtdAtual++;
}

Registro* buscaLista(Lista* lista, char* palavra){
    int i;

    for(i = 0; i < lista->qtdAtual; i++){
        if(comparaPalavras(palavra, lista->reg[i].palavra) == 0)
            return &lista->reg[i];
    }
    return NULL;
}

void liberaLista(Lista* lista){
    int i;
    for(i = 0; i < lista->qtdAtual; i++){
        free(lista->reg[i].palavra);
        free(lista->reg[i].linhas);
    }
    free(lista->reg);
    free(lista);
}
