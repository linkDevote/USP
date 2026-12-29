#ifndef BUSCADOR_H
#define BUSCADOR_H

#define False 0
#define True 1

typedef int Bool;

typedef struct {
    char* palavra;
    int ocorrencias;
    int* linhas;      // linhas (sem repeticao) em que a palavra aparece
    int numLinhas;    // quantas linhas estao guardadas
    int tamLinha;     // Tamanho do vetor linhas
} Registro;

typedef struct auxNo{
    Registro reg;
    struct auxNo* left;
    struct auxNo* right;
} No;

typedef struct{
    No* raiz;
    int qtd;          // total de palavras unicas
    int altura;       // numero de nos do maior caminho da raiz ate uma folha
} Arvore;

typedef struct {
    int tamanho;      // capacidade
    int qtdAtual;     // quantos registros ja estao guardados
    Registro* reg;
} Lista;

// Contador de comparacoes entre palavras
extern long comparacoes;
int comparaPalavras(char* a, char* b);

// Registro
void iniciaRegistro(Registro* reg, char* palavra);
void adicionaLinha(Registro* reg, int linha);

// Funcoes Arvore
Arvore* criarArvore(void);
void insereArvore(Arvore* arvore, char* palavra, int linha);
Registro* buscarArvore(Arvore* arvore, char* palavra);
void liberaArvore(Arvore* arvore);

// Funcoes Lista
Lista* criaLista(int tamanho);
void insereLista(Lista* lista, char* palavra, int linha);
Registro* buscaLista(Lista* lista, char* palavra);
void liberaLista(Lista* lista);

#endif
