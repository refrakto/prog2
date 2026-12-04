#ifndef LER_MAPAS_H
#define LER_MAPAS_H

#include "tipos.h"

// Tenta abrir "mapaX.txt" na raiz; se não achar, tenta
// "include/mapas/mapaX.txt". Retorna 1 se carregou com sucesso, 0 se não
// encontrou ou deu erro.
int carregarFase(int numeroFase, Mapa *dados);

// Desenha o mapa 20x40 na janela Raylib (cada bloco 40x40px).
void desenharMapa(const Mapa *dados, int offsetTopoY, bool portoesAbertos);

// Libera a memória alocada para o terreno do mapa.
void liberarMapa(Mapa *dados);

#endif
