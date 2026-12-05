#ifndef TELAS_H
#define TELAS_H

#include "tipos.h"
#include "controles.h"

void DesenharInicio(const EstadoControles *ctrl);
void DesenharPausa(const EstadoControles *ctrl);
void DesenharVenceu();
void DesenharPerdeu(Save *jogo);
void DesenharErro();
void DesenharPainelTab(const Save *jogo, const EstadoControles *ctrl);

// Desenha o mapa 20x40 (cada bloco 40x40px)
void DesenharFase(const Mapa *mapa, bool portoesAbertos);

#endif