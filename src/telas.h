#ifndef TELAS_H
#define TELAS_H

#include "tipos.h"

void DesenharInicio();

void DesenharPausa();

void DesenharVenceu(const Save *jogo);

void DesenharPerdeu(const Save *jogo);

void DesenharErro();

// Desenha o mapa 20x40 (cada bloco 40x40px),
void DesenharFase(const Mapa *mapa, bool portoesAbertos);

#endif