#ifndef BOLSA_H
#define BOLSA_H

#include "tipos.h"

void InicializarBolsa(Bolsa *bolsa);
bool BolsaVazia(const Bolsa *bolsa);
bool BolsaCheia(const Bolsa *bolsa);
bool InserirPacote(Bolsa *bolsa, Pacote pkg);
bool DesempilharPacote(Bolsa *bolsa);
void LimparBolsa(Bolsa *bolsa);
int TamanhoBolsa(const Bolsa *bolsa);
int ListarBolsa(const Bolsa *b, Pacote saida[CAPACIDADE_PILHA]);

#endif