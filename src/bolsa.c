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

bool BolsaVazia(const Bolsa *b) {
    if (b->topo == NULL)
        return true;
    return false;
}

bool BolsaCheia(const Bolsa *b) {
    if (TamanhoBolsa(b) >= 3)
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

bool InserirPacote(Bolsa *b, Pacote pkg) {
    Pont novo = (Pont)malloc(sizeof(Elemento));
    if (novo == NULL)
        return false;

    novo->pkg = pkg;
    novo->prox = b->topo;
    b->topo = novo;

    return true;
}

bool DesempilharPacote(Bolsa *b) {
    if (b->topo == NULL)
        return false;

    Pont apagar = b->topo;
    b->topo = b->topo->prox;
    free(apagar);

    return true;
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

int ListarBolsa(const Bolsa *b, Pacote saida[CAPACIDADE_PILHA]) {
    int qtd = TamanhoBolsa(b);
    if (qtd > CAPACIDADE_PILHA)
        qtd = CAPACIDADE_PILHA;

    int i = qtd - 1;
    for (Pont atual = b->topo; atual != NULL && i >= 0; atual = atual->prox)
        saida[i--] = atual->pkg;

    return qtd;
}

char VerificarTopo(Bolsa *b) {
    if (b->topo == NULL)
        return -1;
    return b->topo->pkg.tipo;
}
