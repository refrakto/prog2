#include <stdio.h>
#include <stdlib.h>
#include "bolsa.h"

#define MAX 3

void InicializarBolsa(BOLSA *b) { b->topo = NULL; }

int TamanhoBolsa(BOLSA *b) {
    if (b == NULL)
        return 0;
    int tamanho = 0;
    PONT atual = b->topo;
    while (atual != NULL) {
        tamanho++;
        atual = atual->prox;
    }
    return tamanho;
}

int BolsaVazia(BOLSA *b) {
    if (b == NULL || b->topo == NULL)
        return 1;
    return 0;
}

int BolsaCheia(BOLSA *b) {
    return TamanhoBolsa(b) >= MAX;
}

void ExibirBolsa(BOLSA *b) {
    if (b == NULL)
        return;
    PONT end = b->topo;
    printf("Bolsa: \" ");
    while (end != NULL) {
        printf("%i ", end->reg.chave);
        end = end->prox;
    }
    printf("\"\n");
}

int InserirKit(BOLSA *b, REGISTRO reg) {
    if (b == NULL || BolsaCheia(b)) {
        return 0;
    }
    PONT novo = (PONT)malloc(sizeof(ELEMENTO));
    if (novo == NULL) {
        return 0;
    }
    novo->reg = reg;
    novo->prox = b->topo;
    b->topo = novo;
    return 1;
}

int DesempilharKit(BOLSA *b) {
    if (b == NULL || b->topo == NULL)
        return 0;
    PONT apagar = b->topo;
    b->topo = b->topo->prox;
    free(apagar);
    return 1;
}

int ConsultarTopo(BOLSA *b) {
    if (b == NULL || b->topo == NULL)
        return -1;
    return b->topo->reg.chave;
}

void LimparBolsa(BOLSA *b) {
    if (b == NULL)
        return;
    PONT apagar;
    PONT posicao = b->topo;
    while (posicao != NULL) {

        apagar = posicao;
        posicao = posicao->prox;
        free(apagar);
    }

    b->topo = NULL;
}

char VerificarTopo(BOLSA *b) {
    if (b == NULL || b->topo == NULL)
        return '\0';
    return b->topo->reg.kit;
}

