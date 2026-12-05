#ifndef BOLSA_H
#define BOLSA_H

typedef int TIPOCHAVE;
typedef struct {
    TIPOCHAVE chave;
    char kit;
} REGISTRO;

typedef struct aux {
    REGISTRO reg;
    struct aux *prox;
} ELEMENTO;

typedef ELEMENTO *PONT;

typedef struct {
    PONT topo;
} BOLSA;

void InicializarBolsa(BOLSA *bolsa);
int BolsaVazia(BOLSA *bolsa);
int BolsaCheia(BOLSA *bolsa);
int InserirKit(BOLSA *bolsa, REGISTRO reg);
int DesempilharKit(BOLSA *bolsa);
int ConsultarTopo(BOLSA *bolsa);
void LimparBolsa(BOLSA *bolsa);
int TamanhoBolsa(BOLSA *bolsa);
char VerificarTopo(BOLSA *bolsa);

#endif