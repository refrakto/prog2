#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

#include "mapas.h"
#include "movimentacao.h"
#include "telas.h"
#include "tipos.h"

int Alocacoes(Save *jogo) {
    jogo->mapa = malloc(sizeof(Mapa));
    if (jogo->mapa == NULL || !CarregarFase(jogo->fase, jogo->mapa)) {
        printf("Erro critico: mapa1.txt nao encontrado ou invalido!\n");
        free(jogo->mapa);
        return 1;
    }
    jogo->zumbis = malloc(jogo->mapa->qtdZumbis * sizeof(Entidade));

    return 0;
}

int main() {
    Save jogo = {0};
    Tela tela = JOGO;
    jogo.fase = 1;
    jogo.portoes_abertos = true;
    float tempo_portoes = 0.0f;
    // bool jogoZerado;

    int erro;
    if ((erro = Alocacoes(&jogo)))
        return erro;

    InitWindow(1600, 880, "Projeto Prog2 - Teste das 3 Fases");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        float dt = GetFrameTime();

        switch (tela) {
        case JOGO:
            AtualizarPortoes(&(jogo.portoes_abertos), &tempo_portoes, dt);
            AtualizarJogador(&jogo.jogador, jogo.mapa->terreno,
                             jogo.portoes_abertos, dt);
            AtualizarZumbis(jogo.zumbis, jogo.mapa->qtdZumbis,
                            jogo.mapa->terreno, jogo.portoes_abertos, dt);
            DesenharFase(jogo.mapa, jogo.portoes_abertos);
            break;
        case MENU_INICIAL:
            DesenharInicio();
            break;
        case MENU_PAUSA:
            DesenharPausa();
            break;
        case FIM_VENCEU:
            DesenharVenceu();
            break;
        case FIM_PERDEU:
            DesenharPerdeu(&jogo);
            break;
        default:
            DesenharErro();
            break;
        }
    }
    CloseWindow();
    LiberarMapa(jogo.mapa);
}