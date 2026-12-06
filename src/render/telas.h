#ifndef TELAS_H
#define TELAS_H

#include "../tipos.h"

void TelaInicio();

void TelaPausa();

void TelaVenceu();

void TelaPerdeu(const Save *jogo);

void TelaErro();

// Desenha o mapa 20x40 (cada bloco 40x40px),
void TelaFase(const Save *jogo, const Sprites *sprites);

#endif