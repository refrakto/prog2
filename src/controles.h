#ifndef CONTROLES_H
#define CONTROLES_H

#include "tipos.h"
#include <stdbool.h>

void InicializarControles(EstadoControles *ctrl);
void ProcessarControles(Save *jogo, Tela *tela, EstadoControles *ctrl);

#endif