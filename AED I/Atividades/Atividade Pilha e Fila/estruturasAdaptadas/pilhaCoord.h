#define FALSE 0
#define TRUE 1

#define PILHA

typedef int Boolean;

typedef struct{
    int lin;
    int col;
} Coord;

typedef Coord Elemento;

typedef struct {
    Elemento* a;
    int topo;
    int capacidade;
} Pilha;

Pilha* criaPilha(int capacidade);
void destroi(Pilha* pilha);
void imprime(Pilha* pilha);
int tamanho(Pilha* pilha);
Boolean push(Pilha* pilha, Elemento e);
Boolean pop(Pilha* pilha, Elemento* e);