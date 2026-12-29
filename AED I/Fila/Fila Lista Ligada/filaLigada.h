#define FALSE 0
#define TRUE 1

#define FILA
#define LISTA_LIGADA

typedef int Boolean;
typedef int Elemento;

typedef struct _no_{
    int valor;
    struct _no_* proximo;
} No;

typedef struct {
    No* primeiro;
    No* ultimo;
    int tamanho;
} Fila;

Fila* criaFila();
void destroi(Fila* fila);
void imprime(Fila* fila);
int tamanho(Fila* fila);
Boolean adcionaFinal(Fila* fila, Elemento e);
Boolean removeInicio(Fila* fila, Elemento* e);
