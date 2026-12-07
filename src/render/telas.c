#include "../tipos.h"
#include "desenhar.h"

#include <raylib.h>
#include <stddef.h>

void TelaInicio(const EstadoControles *ctrl) {
    BeginDrawing();
    ClearBackground(BLACK);

    DrawText("ZOMBIE RESCUE - PROG 2", 470, 150, 50, GREEN);
    DrawText("UFRJ - Ciencia da Computacao", 610, 215, 24, GRAY);

    DesenharOpcoes(ctrl, MENU_INICIAL_Y, false);

    DrawText("Durante o jogo: WASD/Setas para mover | TAB para abrir o Menu",
             435, 790, 22, GRAY);
    EndDrawing();
}

void TelaPausa(const EstadoControles *ctrl) {
    BeginDrawing();
    ClearBackground(Fade(BLACK, 0.70f));

    DrawText("MENU DO JOGO (PAUSADO)", 510, 170, 44, YELLOW);

    DesenharOpcoes(ctrl, MENU_PAUSA_Y, true);

    if (ctrl->mensagem_menu[0] != '\0') {
        DrawText(ctrl->mensagem_menu, 500, 660, 26, SKYBLUE);
    }

    DrawText("Pressione a tecla da opcao (N, C, S, Q, V) ou clique", 480, 770,
             22, GRAY);
    EndDrawing();
}

void TelaVenceu(const EstadoControles *ctrl) {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("PARABENS! VOCÊ É UM DESOCUPADO!", 340, 200, 35, GREEN);
    DrawText("VÁ ESTUDAR PROG2!!!", 340, 240, 35, RED);
    DesenharOpcoes(ctrl, MENU_INICIAL_Y, false);
    EndDrawing();
}

void TelaPerdeu(const Save *jogo, const EstadoControles *ctrl) {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("GAME OVER", 650, 160, 50, RED);
    if (jogo != NULL && jogo->fase != NULL)
        DrawText(TextFormat("Fase: %d | Tempo: %ds | Zumbis: %d | Kits: %d "
                            " [N: Prox Fase | P: Portoes]",
                            jogo->numero_fase, jogo->fase->tempoLimite,
                            jogo->fase->qtdZumbis, jogo->fase->qtdKits),
                 20, 25, 22, WHITE);
    DesenharOpcoes(ctrl, MENU_INICIAL_Y, false);
    EndDrawing();
}

void TelaErro() {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("ERRO INESPERADO", 460, 400, 35, RED);
    DrawText("Pressione [N] para Menu Inicial ou [Q] para Sair", 500, 460, 24,
             RAYWHITE);
    EndDrawing();
}

void TelaFase(const Save *jogo, const Sprites *sprites) {
    if (jogo->fase == NULL || jogo->fase->mapa == NULL)
        return;

    BeginDrawing();
    for (int i = 0; i < MAPA_LINHAS; i++) {
        for (int j = 0; j < MAPA_COLUNAS; j++) {
            Posicao pos = {.linha = j * TAMANHO_BLOCO,
                           .coluna = i * TAMANHO_BLOCO};

            char celula = jogo->fase->mapa[i][j];

            DesenharCelula(jogo, celula, pos);
        }
    }

    DesenharPacotes(jogo);
    DesenharEntidade(sprites->jogador, &jogo->jogador);
    for (int i = 0; i < jogo->fase->qtdZumbis; i++) {
        DesenharEntidade(sprites->zumbi, &jogo->zumbis[i]);
    }

    DesenharHUD(jogo);
    EndDrawing();
}
