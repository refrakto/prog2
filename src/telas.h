#ifndef TELAS_H
#define TELAS_H

#include "tipos.h"

void DesenharInicio();

void DesenharPausa();

void DesenharVenceu(const Save *jogo);

void DesenharPerdeu(Save *jogo);

void DesenharErro();

// Desenha o mapa 20x40 (cada bloco 40x40px), entidades, kits e HUD.
void DesenharFase(const Save *jogo);

#endif