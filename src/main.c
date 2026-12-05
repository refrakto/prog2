#include <raylib.h>
#include <stdio.h>
#include <stdlib.h>

#include "mapas.h"
#include "entidades.h"
#include "telas.h"
#include "tipos.h"

int Alocacoes(Save *jogo) {
    jogo->mapa = malloc(sizeof(Mapa));
    if (jogo->mapa == NULL || !CarregarFase(jogo->fase, jogo->mapa)) {
        printf("Erro critico: mapa1.txt nao encontrado ou invalido!\n");
        free(jogo->mapa);
        jogo->mapa = NULL;
        return 1;
    }
    if (jogo->mapa->qtdZumbis > 0) {
        jogo->zumbis = malloc(jogo->mapa->qtdZumbis * sizeof(Entidade));
        if (jogo->zumbis == NULL) {
            LiberarMapa(jogo->mapa);
            free(jogo->mapa);
            jogo->mapa = NULL;
            return 1;
        }
    }

    jogo->jogador.vidas = 3;
    ResetarEntidades(jogo->mapa, &jogo->jogador, jogo->zumbis);
    jogo->tempo_restante = (float)jogo->mapa->tempoLimite;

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
            if (jogo.tempo_mensagem > 0.0f) {
                jogo.tempo_mensagem -= dt;
                if (jogo.tempo_mensagem < 0.0f) {
                    jogo.tempo_mensagem = 0.0f;
                }
            }
            AtualizarPortoes(&(jogo.portoes_abertos), &tempo_portoes, dt);
            AtualizarJogador(&jogo.jogador, jogo.mapa->terreno,
                             jogo.portoes_abertos, dt);
            if (ColetarKit(&jogo.jogador, jogo.mapa, jogo.mensagem_hud,
                           sizeof(jogo.mensagem_hud)) ||
                EntregarKit(&jogo.jogador, jogo.mapa, &jogo.pontuacao,
                            jogo.mensagem_hud, sizeof(jogo.mensagem_hud))) {
                jogo.tempo_mensagem = 2.5f;
            }
            AtualizarZumbis(jogo.zumbis, jogo.mapa->qtdZumbis,
                            jogo.mapa->terreno, jogo.portoes_abertos, dt);
            DesenharFase(&jogo);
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
    LimparBolsa(&jogo.jogador.bolsa);
    free(jogo.zumbis);
    LiberarMapa(jogo.mapa);
    free(jogo.mapa);
}