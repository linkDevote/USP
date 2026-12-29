#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "debug_arvore.h"

#define DEBUG_ROWS 20
#define DEBUG_COLS 80

static int g_debug_ativo = 0;

void debug_on(void) { g_debug_ativo = 1; }
void debug_off(void) { g_debug_ativo = 0; }
int debug_esta_ativo(void) { return g_debug_ativo; }

static int display_rec(
    char ** buffer,
    const DebugArvoreAdapter * adapter,
    const void * no,
    int level,
    double h_position
) {
    int i, col, a, b;
    double offset;
    char label[32];

    if (no && adapter && adapter->valor && adapter->esq && adapter->dir) {
        col = (int)(h_position * DEBUG_COLS);
        if (col < 0) col = 0;
        if (col >= DEBUG_COLS) col = DEBUG_COLS - 1;

        offset = 1.0 / pow(2.0, level + 2);

        if (adapter->balanco) {
            snprintf(label, sizeof(label), "%03d (%d)", adapter->valor(no), adapter->balanco(no));
        } else {
            snprintf(label, sizeof(label), "%03d", adapter->valor(no));
        }

        if ((1 + level * 3) < DEBUG_ROWS) {
            size_t len = strlen(label);
            if (col + (int)len > DEBUG_COLS) len = (size_t)(DEBUG_COLS - col);
            memcpy(buffer[1 + level * 3] + col, label, len);
        }

        const void * esq = adapter->esq(no);
        const void * dir = adapter->dir(no);

        if ((esq || dir) && (2 + level * 3) < DEBUG_ROWS && (col + 1) < DEBUG_COLS) {
            buffer[2 + level * 3][col + 1] = '|';
        }

        if (esq && (3 + level * 3) < DEBUG_ROWS) {
            i = (int)((h_position - offset) * DEBUG_COLS);
            if (i < -1) i = -1;
            if (i + 1 < DEBUG_COLS) buffer[3 + level * 3][1 + i] = '|';
            i++;
            for (; i <= col && (1 + i) < DEBUG_COLS; i++) {
                if (1 + i >= 0) buffer[3 + level * 3][1 + i] = '-';
            }
        }

        if (dir && (3 + level * 3) < DEBUG_ROWS) {
            int limite = (int)((h_position + offset) * DEBUG_COLS);
            if (limite >= DEBUG_COLS) limite = DEBUG_COLS - 1;
            for (i = col; i < limite; i++) {
                if (1 + i >= 0 && 1 + i < DEBUG_COLS) buffer[3 + level * 3][1 + i] = '-';
            }
            if (1 + limite >= 0 && 1 + limite < DEBUG_COLS) {
                buffer[3 + level * 3][1 + limite] = '|';
            }
        }

        a = display_rec(buffer, adapter, esq, level + 1, h_position - offset);
        b = display_rec(buffer, adapter, dir, level + 1, h_position + offset);

        return (a > b) ? a : b;
    }

    return level;
}

void debug_display_no(const DebugArvoreAdapter * adapter, const void * no) {
    int i, j, r;

    if (!adapter || !adapter->valor || !adapter->esq || !adapter->dir) return;

    char ** buffer = (char **)malloc(DEBUG_ROWS * sizeof(char *));
    if (!buffer) return;

    for (i = 0; i < DEBUG_ROWS; i++) {
        buffer[i] = (char *)malloc((DEBUG_COLS + 1) * sizeof(char));
        if (!buffer[i]) {
            for (j = 0; j < i; j++) free(buffer[j]);
            free(buffer);
            return;
        }
        for (j = 0; j < DEBUG_COLS; j++) buffer[i][j] = ' ';
        buffer[i][DEBUG_COLS] = '\0';
    }

    r = display_rec(buffer, adapter, no, 0, 0.5);
    if (r > DEBUG_ROWS / 3) r = DEBUG_ROWS / 3;

    for (i = 0; i < 3 * r; i++) printf("%s\n", buffer[i]);
    printf("-----------------------------------------------------------------------------------------------\n");

    if (g_debug_ativo) getchar();

    for (i = 0; i < DEBUG_ROWS; i++) free(buffer[i]);
    free(buffer);
}

void debug_display_arvore(const DebugArvoreAdapter * adapter) {
    if (!adapter) return;
    debug_display_no(adapter, adapter->raiz);
}
