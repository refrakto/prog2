#include <stdio.h>
#include <stdlib.h>

#include "tipos.h"

void InicializarBolsa(Bolsa *b) { b->topo = NULL; }

int TamanhoBolsa(const Bolsa *b) {
    int tamanho = 0;
    Pont atual = b->topo;

    while (atual != NULL) {
        tamanho++;
        atual = atual->prox;
    }

    return tamanho;
}

int BolsaVazia(const Bolsa *b) {
    if (b->topo == NULL)
        return true;
    return false;
}

void ExibirBolsa(Bolsa *b) {
    Pont end = b->topo;
    printf("Bolsa: \" ");
    while (end != NULL) {
        printf("%i ", end->pkg.id);
        end = end->prox;
    }
    printf("\"\n");
}

int InserirPacote(Bolsa *b, Pacote pkg) {
    Pont novo = (Pont)malloc(sizeof(Elemento));
    if (novo == NULL)
        return false;

    novo->pkg = pkg;
    novo->prox = b->topo;
    b->topo = novo;

    return true;
}

int DesempilharPacote(Bolsa *b) {
    if (b->topo == NULL)
        return false;

    Pont apagar = b->topo;
    b->topo = b->topo->prox;
    free(apagar);

    return 1;
}

void LimparBolsa(Bolsa *b) {
    Pont apagar;
    Pont posicao = b->topo;

    while (posicao != NULL) {
        apagar = posicao;
        posicao = posicao->prox;
        free(apagar);
    }

    b->topo = NULL;
}

char VerificarTopo(Bolsa *b) {
    if (b->topo == NULL)
        return -1;
    return b->topo->pkg.tipo;
}
