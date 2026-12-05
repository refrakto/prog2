#ifndef CONTROLES_H
#define CONTROLES_H

#include "tipos.h"
#include <stdbool.h>

typedef struct {
    int opcao_selecionada;  // Índice destacado no menu atual
    bool partida_ativa;     // true quando há partida em andamento (habilita S e V)
    bool acao_novo_jogo;    // Flag: inicia mapa1.txt (3 vidas, 0 pontos, carga vazia)
    bool acao_carregar;     // Flag: restaura save binário (permanece no menu até V)
    bool acao_salvar;       // Flag: grava save binário (permanece no menu)
    bool sair_jogo;         // Flag: encerra o programa sem salvar (Q)
    char mensagem_menu[64]; // Feedback visual (ex: "Jogo salvo!", "Save carregado!")
} EstadoControles;

void InicializarControles(EstadoControles *ctrl);
void ProcessarControles(Save *jogo, Tela *tela, EstadoControles *ctrl);

#endif
