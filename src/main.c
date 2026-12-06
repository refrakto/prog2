#include <raylib.h>
#include <stdlib.h>

#include "controles.h"
#include "entidades.h"
#include "mapas.h"
#include "render/sprites.h"
#include "render/telas.h"
#include "save.h"
#include "tipos.h"

int main() {
    Save jogo;
    Tela tela = MENU_INICIAL;
    Sprites sprites;
    EstadoControles ctrl;

    InicializarControles(&ctrl);

    InitWindow(1600, 880, "Projeto Prog2 - Teste das 3 Fases");
    SetTargetFPS(60);

    if (!CarregarSprites(&sprites))
        return -1;

    while (!WindowShouldClose()) {
        ProcessarControles(&jogo, &tela, &ctrl);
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
            TelaInicio(&ctrl);
            break;
        case MENU_PAUSA:
            TelaPausa(&ctrl);
            break;
        case FIM_VENCEU:
            TelaVenceu(&ctrl);
            break;
        case FIM_PERDEU:
            TelaPerdeu(&jogo, &ctrl);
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
    free(jogo.estado_pacotes);
    free(jogo.fase);
}