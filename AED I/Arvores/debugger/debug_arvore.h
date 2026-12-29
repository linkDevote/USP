#ifndef DEBUG_ARVORE_H
#define DEBUG_ARVORE_H

typedef struct {
    const void * raiz;
    int (*valor)(const void * no);
    const void * (*esq)(const void * no);
    const void * (*dir)(const void * no);
    int (*balanco)(const void * no); /* NULL para nao exibir fator de balanco */
} DebugArvoreAdapter;

void debug_on(void);
void debug_off(void);
int debug_esta_ativo(void);

void debug_display_no(const DebugArvoreAdapter * adapter, const void * no);
void debug_display_arvore(const DebugArvoreAdapter * adapter);

#endif
