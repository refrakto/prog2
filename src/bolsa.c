#include <stdio.h>
#include <stdlib.h>
#include "bolsa.h"

#define MAX 3
#define true 1
#define false 0

void inicializarBolsa(BOLSA *b) { b->topo = NULL; }

int tamanhoBolsa(BOLSA *b) {
    int tamanho = 0;
    PONT atual = b->topo;
    while (atual != NULL) {
        tamanho++;
        atual = atual->prox;
    }
    return tamanho;
}

int bolsaVazia(BOLSA *b) {
    if (b->topo == NULL)
        return true;
    return false;
}

void exibirBolsa(BOLSA *b) {
    PONT end = b->topo;
    printf("Bolsa: \" ");
    while (end != NULL) {
        printf("%i ", end->reg.chave);
        end = end->prox;
    }
    printf("\"\n");
}

int inserirKit(BOLSA *b, REGISTRO reg) {
    PONT novo = (PONT)malloc(sizeof(ELEMENTO));
    if (novo == NULL) {
        return false;
    }
    novo->reg = reg;
    novo->prox = b->topo;
    b->topo = novo;
    return true;
}

int desempilharKit(BOLSA *b) {
    if (b->topo == NULL)
        return false;
    PONT apagar = b->topo;
    b->topo = b->topo->prox;
    free(apagar);
    return 1;
}

void limparBolsa(BOLSA *b) {
    PONT apagar;
    PONT posicao = b->topo;
    while (posicao != NULL) {

        apagar = posicao;
        posicao = posicao->prox;
        free(apagar);
    }

    b->topo = NULL;
}

char verificarTopo(BOLSA *b) {
    if (b->topo == NULL)
        return -1;
    return b->topo->reg.kit;
}
