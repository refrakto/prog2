#ifndef SPRITES_H
#define SPRITES_H

#include "../tipos.h"

// Carrega os sprites do jogador e do zumbi (raiz primeiro, depois
// include/sprites/). Retorna 1 em caso de sucesso, 0 se houver erro.
int CarregarSprites(Sprites *sprites);

// Libera da RAM todas as imagens carregadas em Sprites.
void LiberarSprites(Sprites *sprites);

#endif
