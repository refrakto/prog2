#ifndef BOLSA_H
#define BOLSA_H

#include "tipos.h"

void InicializarBolsa(Bolsa *bolsa);
int BolsaVazia(const Bolsa *bolsa);
int BolsaCheia(Bolsa *bolsa);
int InserirPacote(Bolsa *bolsa, Pacote pkg);
int DesempilharPacote(Bolsa *bolsa);
int ConsultarTopo(Bolsa *bolsa);
void LimparBolsa(Bolsa *bolsa);
int TamanhoBolsa(const Bolsa *bolsa);
char VerificarTopo(Bolsa *bolsa);

#endif