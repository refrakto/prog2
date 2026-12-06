#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

#include "bolsa.h"
#include "entidades.h"
#include "mapas.h"
#include "render/sprites.h"
#include "render/telas.h"
#include "tipos.h"

int InicializarJogo(Save *jogo) {

    *jogo = (Save){
        .numero_fase = 1,
        .jogador_totalPacotes = 0,
        .jogador_vidas = 3,
        .portoes_abertos = true,
        .tempo_portoes = 0.0f,
        .fase = malloc(sizeof(Fase)),
    };

    InicializarBolsa(&jogo->bolsa);

    if (jogo->fase == NULL || !CarregarFase(jogo->numero_fase, jogo->fase)) {
        printf("Erro critico: mapa1.txt nao encontrado ou invalido!\n");
        free(jogo->fase);
        return 1;
    }

    jogo->zumbis = malloc(jogo->fase->qtdZumbis * sizeof(Entidade));
    if (jogo->zumbis == NULL) {
        LiberarMapa(jogo->fase);
        free(jogo->fase);
        jogo->fase = NULL;
        return 1;
    }

    ResetarEntidades(jogo);

    return 0;
}

int main() {
    Save jogo;
    Tela tela = JOGO;
    Sprites sprites;

    int erro;
    if ((erro = InicializarJogo(&jogo)))
        return erro;

    InitWindow(1600, 880, "Projeto Prog2 - Teste das 3 Fases");
    SetTargetFPS(60);

    if (!CarregarSprites(&sprites))
        return -1;

    while (!WindowShouldClose()) {

        float dt = GetFrameTime();

        switch (tela) {
        case JOGO:
            AtualizarPortoes(&(jogo.portoes_abertos), &jogo.tempo_portoes, dt);
            AtualizarJogador(&jogo, dt);
            AtualizarZumbis(jogo.zumbis, jogo.fase->qtdZumbis, jogo.fase->mapa,
                            jogo.portoes_abertos, dt);

            TelaFase(&jogo, &sprites);
            break;
        case MENU_INICIAL:
            TelaInicio();
            break;
        case MENU_PAUSA:
            TelaPausa();
            break;
        case FIM_VENCEU:
            TelaVenceu();
            break;
        case FIM_PERDEU:
            TelaPerdeu(&jogo);
            break;
        default:
            TelaErro();
            break;
        }
    }
    LiberarSprites(&sprites);
    CloseWindow();
    LiberarMapa(jogo.fase);
    free(jogo.zumbis);
    free(jogo.fase);
}