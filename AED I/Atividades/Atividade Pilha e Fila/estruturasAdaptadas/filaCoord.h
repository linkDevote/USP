#define FALSE 0
#define TRUE 1

#define FILA

typedef int Boolean;

typedef struct{
    int lin;
    int col;
} Coord;

typedef Coord Elemento;

typedef struct {
    Elemento* a;
    int ini;
    int fim;
    int capacidade;
} Fila;

Fila* criaFila(int capacidade);
void destroi(Fila* fila);
void imprime(Fila* fila);
int tamanho(Fila* fila);
Boolean adcionaFinal(Fila* fila, Elemento e);
Boolean removeInicio(Fila* fila, Elemento* e);