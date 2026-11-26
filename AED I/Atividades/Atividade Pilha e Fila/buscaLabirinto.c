#include <stdio.h>
#include <stdlib.h>

#define N_LIN 5
#define N_COL 7

#include "estruturasAdaptadas/pilhaCoord.h"
// #include "estruturasAdaptadas/filaCoord.h"

Coord coordenada(int lin, int col){
    Coord c;
    c.lin = lin;
    c.col = col;
    return c;
}

Boolean valida(int mapa[][N_COL], Coord c){
    return (c.lin >= 0 && c.lin < N_LIN) && (c.col >= 0 && c.col < N_COL) && (mapa[c.lin][c.col] == 0);
}

void print(int mapa[][N_COL]){
    for(int i = 0; i < N_LIN; i++){
        for(int j = 0; j < N_COL; j++){
            if(mapa[i][j] < 0){ 
                printf("  X");
            }else{ 
                printf("%3d", mapa[i][j]);
            }
        }
        printf("\n");
    }
    printf("\n");
}

void adciona(void* estrutura, Coord c){
    #ifdef PILHA
        push((Pilha*)estrutura, c);
    #else
        adcionaFinal((Fila*)estrutura, c);
    #endif
}

Boolean removeEstrutura(void* estrutura, Coord* c){
    #ifdef PILHA
        return pop((Pilha*) estrutura, c);
    #else
        return removeInicio((Fila*)estrutura, c);
    #endif
}

int main(){
    #ifdef PILHA
        Pilha* estrutura = criaPilha(100);
    #else
        Fila* estrutura = criaFila(100);
    #endif

    int mapa[N_LIN][N_COL] = {
        {  0,  0,  0, -1,  0,  0, 0 },
        {  0, -1,  0, -1,  0, -1, 0 },
        {  0, -1,  0,  0,  0, -1, 0 },
        {  0, -1, -1, -1, -1, -1, 0 },
        {  0,  0,  0,  0,  0,  0, 0 }
    };

    int origLin = 0;
    int origCol = 0;

    int destLin = N_LIN - 1;
    int destCol = N_COL - 1;

    int movLin[] = { -1, 1,  0, 0 };
    int movCol[] = {  0, 0, -1, 1 };

    Coord c = coordenada(origLin, origCol);
    Coord nova;

    adciona(estrutura, c);
    mapa[c.lin][c.col] = 1;

    print(mapa);

    while(tamanho(estrutura) > 0){
        if(removeEstrutura(estrutura, &c)){
            for(int i = 0; i < 4; i++){
                nova = coordenada(c.lin + movLin[i], c.col + movCol[i]);

                if(valida(mapa, nova)){
                    mapa[nova.lin][nova.col] = mapa[c.lin][c.col] + 1;

                    if(nova.lin == destLin && nova.col == destCol){
                        printf("Caminho encontrado!\n");
                        print(mapa);
                        destroi(estrutura);
                        return 0;
                    }else{
                        adciona(estrutura, nova);
                    }
                }
            }
        }
        print(mapa);
    }

    printf("Caminho nao encontrado.\n");
    destroi(estrutura);
    return 0;
}