#ifndef TELAS_H
#define TELAS_H

#include "../tipos.h"

void TelaInicio(const EstadoControles *ctrl);

void TelaPausa(const EstadoControles *ctrl);

void TelaVenceu(const EstadoControles *ctrl);

void TelaPerdeu(const Save *jogo, const EstadoControles *ctrl);

void TelaErro();

// Desenha o mapa 20x40 (cada bloco 40x40px),
void TelaFase(const Save *jogo, const Sprites *sprites);

#endif