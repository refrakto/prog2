#include <math.h>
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

static bool LiberarSaida(const Save *jogo) {
    if (jogo == NULL || jogo->mapa == NULL) {
        return false;
    }
    return ContarKitsPendentes(jogo->mapa) == 0 &&
           jogo->tempo_restante > 0.0f &&
           jogo->jogador.base.pos_atual.linha == jogo->mapa->saida.linha &&
           jogo->jogador.base.pos_atual.coluna == jogo->mapa->saida.coluna;
}

static void AvancarFase(Save *jogo, float *tempo_portoes, Tela *tela) {
    int bonusTempo = (int)ceilf(jogo->tempo_restante);
    if (bonusTempo < 0) {
        bonusTempo = 0;
    }
    jogo->pontuacao += bonusTempo;

    int proximaFase = jogo->fase + 1;
    Mapa *novoMapa = malloc(sizeof(Mapa));
    if (novoMapa == NULL) {
        *tela = FIM_ERRO;
        return;
    }

    if (!CarregarFase(proximaFase, novoMapa)) {
        free(novoMapa);
        *tela = FIM_VENCEU;
        return;
    }

    Entidade *novosZumbis = NULL;
    if (novoMapa->qtdZumbis > 0) {
        novosZumbis = malloc((size_t)novoMapa->qtdZumbis * sizeof(Entidade));
        if (novosZumbis == NULL) {
            LiberarMapa(novoMapa);
            free(novoMapa);
            *tela = FIM_ERRO;
            return;
        }
    }

    LimparBolsa(&jogo->jogador.bolsa);
    free(jogo->zumbis);
    LiberarMapa(jogo->mapa);
    free(jogo->mapa);

    jogo->fase = proximaFase;
    jogo->mapa = novoMapa;
    jogo->zumbis = novosZumbis;
    jogo->portoes_abertos = true;
    *tempo_portoes = 0.0f;
    jogo->tempo_restante = (float)jogo->mapa->tempoLimite;
    ResetarEntidades(jogo->mapa, &jogo->jogador, jogo->zumbis);

    snprintf(jogo->mensagem_hud, sizeof(jogo->mensagem_hud),
             "Fase %d! (+%d pts tempo)", jogo->fase, bonusTempo);
    jogo->tempo_mensagem = 2.5f;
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
            if (LiberarSaida(&jogo)) {
                AvancarFase(&jogo, &tempo_portoes, &tela);
            }
            if (tela == JOGO) {
                DesenharFase(&jogo);
            }
            break;
        case MENU_INICIAL:
            DesenharInicio();
            break;
        case MENU_PAUSA:
            DesenharPausa();
            break;
        case FIM_VENCEU:
            DesenharVenceu(&jogo);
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