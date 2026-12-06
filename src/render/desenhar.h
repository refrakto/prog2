#ifndef DESENHAR_H
#define DESENHAR_H

#define LINHA_HUD MAPA_LINHAS*TAMANHO_BLOCO

#include "../tipos.h"

void DesenharCelula(const Save *jogo, const char celula, const Posicao pos);

void DesenharEntidade(const Texture *sprite, const Entidade *ent);

void DesenharHUD(const Save *jogo);

void DesenharPacotes(const Save *jogo);

void DesenharOpcoes(const EstadoControles *ctrl, int yBase, bool partidaAtiva);
#endif