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

void inicializarBolsa(BOLSA *bolsa);
int bolsaVazia(BOLSA *bolsa);
int bolsaCheia(BOLSA *bolsa);
int inserirKit(BOLSA *bolsa, REGISTRO reg);
int desempilharKit(BOLSA *bolsa);
int consultarTopo(BOLSA *bolsa);
void limparBolsa(BOLSA *bolsa);
int tamanhoBolsa(BOLSA *bolsa);
char verificarTopo(BOLSA *bolsa);