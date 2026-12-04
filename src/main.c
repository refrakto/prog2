#include "ler-mapas.h"
#include "movimentacao.h"
#include "raylib.h"
#include "telas.h"
#include "tipos.h"
#include <stdio.h>
#include <stdlib.h>

int alocacoes(Save *jogo) {
    jogo->mapa = malloc(sizeof(Mapa));
    if (jogo->mapa == NULL || !carregarFase(jogo->fase, jogo->mapa)) {
        printf("Erro critico: mapa1.txt nao encontrado ou invalido!\n");
        free(jogo->mapa);
        return 1;
    }
    jogo->zumbis = malloc(jogo->mapa->qtdZumbis * sizeof(Entidade));

    return 0;
}

int main() {
    Save jogo;
    Tela tela = JOGO;
    jogo.fase = 1;
    // bool jogoZerado;

    int erro;
    if ((erro = alocacoes(&jogo))) return erro;

    InitWindow(1600, 880, "Projeto Prog2 - Teste das 3 Fases");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {

        float dt = GetFrameTime();

        AtualizarJogador(&jogo.jogador, jogo.mapa->terreno,
                         jogo.portoes_abertos, dt);
        AtualizarZumbis(jogo.zumbis, jogo.mapa->qtdZumbis, jogo.mapa->terreno,
                        jogo.portoes_abertos, dt);

        desenhar(tela, &jogo);
    }
    CloseWindow();
    liberarMapa(jogo.mapa);
}