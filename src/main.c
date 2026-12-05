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
        printf("Erro critico: mapa%d.txt nao encontrado ou invalido!\n", jogo->fase);
        free(jogo->mapa);
        return 1;
    }

    jogo->zumbis = malloc(jogo->mapa->qtdZumbis * sizeof(Entidade));
    if (jogo->mapa->qtdZumbis > 0 && jogo->zumbis == NULL) {
        LiberarMapa(jogo->mapa);
        free(jogo->mapa);
        return 1;
    }

   
    jogo->jogador.vidas = 3;
    jogo->jogador.pontuacao = 0;
    jogo->jogador.pontuacao_entrada_fase = 0;
    jogo->portoes_abertos = true;
    jogo->tempo_portoes = 0.0f;
    jogo->tempo_restante = (float)jogo->mapa->tempoLimite;
    jogo->motivo_derrota = DERROTA_NENHUMA;

    ResetarEntidades(jogo->mapa, &jogo->jogador, jogo->zumbis, jogo->portoes_abertos);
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
case JOGO:
            
            if (AtualizarCronometro(&jogo.tempo_restante, dt)) {
                if (!ReiniciarFasePorTempo(&jogo)) {
                    tela = FIM_PERDEU;
                }
                
                DesenharFase(jogo.mapa, jogo.portoes_abertos);
                break;
            }

         
            AtualizarPortoes(&jogo.portoes_abertos, &jogo.tempo_portoes, dt);

            
            jogo.jogador.base.pos_anterior = jogo.jogador.base.pos_atual;
            for (int i = 0; i < jogo.mapa->qtdZumbis; i++) {
                jogo.zumbis[i].pos_anterior = jogo.zumbis[i].pos_atual;
            }

    
            AtualizarJogador(&jogo.jogador, jogo.mapa->terreno, jogo.portoes_abertos, dt);
            AtualizarZumbis(jogo.zumbis, jogo.mapa->qtdZumbis, jogo.mapa->terreno, jogo.portoes_abertos, dt);

            
            if (VerificarColisaoZumbis(&jogo.jogador, jogo.zumbis, jogo.mapa->qtdZumbis)) {
                if (!TratarColisaoZumbi(&jogo)) {
                    tela = FIM_PERDEU;
                }
                
                DesenharFase(jogo.mapa, jogo.portoes_abertos);
                break;
            }

 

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
    free(jogo.zumbis);
    CloseWindow();
    LiberarMapa(jogo.mapa);
}