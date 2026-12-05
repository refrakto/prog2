#ifndef CONTROLES_H
#define CONTROLES_H

#include "tipos.h"
#include <stdbool.h>

typedef struct {
    int opcao_menu;       // 0: Jogar, 1: Comandos, 2: Sair
    int opcao_pausa;      // 0: Continuar, 1: Reiniciar Fase, 2: Comandos, 3: Menu Inicial
    bool vendo_comandos;  // Sub-tela de comandos no menu inicial/pausa
    bool painel_tab;      // Overlay ativado/desativado pela tecla TAB no jogo
    bool reiniciar_fase;  // Flag solicitando reinício da fase atual
    bool sair_jogo;       // Flag para encerrar o jogo se clicar em Sair
} EstadoControles;

void InicializarControles(EstadoControles *ctrl);
void ProcessarControles(Save *jogo, Tela *tela, EstadoControles *ctrl);

#endif
