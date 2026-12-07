#ifndef MAPAS_H
#define MAPAS_H

#include "tipos.h"

// Tenta abrir "mapaX.txt" na raiz; se não achar, tenta
// "include/mapas/mapaX.txt". Retorna 1 se carregou com sucesso, 0 se não
// encontrou ou deu erro.
int CarregarFase(int numeroFase, Fase *fase);

// Libera a memória alocada para o terreno do mapa.
void LiberarMapa(Fase *fase);

void AtualizarPortoes(bool *portoes_abertos, float *tempo_portoes, float dt);

bool AtualizarCronometro(float *tempo_restante, float dt);

bool ReiniciarFasePorTempo(Save *jogo);

#endif
