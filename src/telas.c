#include "telas.h"
#include <raylib.h>
#include <stddef.h>

static void DesenharOpcoesIniciais(const EstadoControles *ctrl, int yBase) {
    const char *opcoes[] = {
        "[N] - Novo Jogo",
        "[C] - Carregar",
        "[Q] - Sair"
    };

    for (int i = 0; i < 3; i++) {
        Color cor = (ctrl->opcao_selecionada == i) ? YELLOW : RAYWHITE;
        const char *seta = (ctrl->opcao_selecionada == i) ? "> " : "  ";
        DrawText(TextFormat("%s%s", seta, opcoes[i]), 600, yBase + i * 65, 34, cor);
    }

    DrawText("Salvar [S] e Voltar [V] indisponiveis sem partida ativa", 480, yBase + 225, 22, DARKGRAY);
}

void DesenharInicio(const EstadoControles *ctrl) {
    BeginDrawing();
    ClearBackground(BLACK);

    DrawText("ZOMBIE RESCUE - PROG 2", 470, 150, 50, GREEN);
    DrawText("UFRJ - Ciencia da Computacao", 610, 215, 24, GRAY);

    DesenharOpcoesIniciais(ctrl, 400);

    DrawText("Durante o jogo: WASD/Setas para mover | TAB para abrir o Menu", 435, 790, 22, GRAY);
    EndDrawing();
}

void DesenharPausa(const EstadoControles *ctrl) {
    BeginDrawing();
    ClearBackground(Fade(BLACK, 0.90f));

    DrawText("MENU DO JOGO (PAUSADO)", 510, 170, 44, YELLOW);

    const char *opcoes[] = {
        "[N] - Novo Jogo",
        "[C] - Carregar",
        "[S] - Salvar",
        "[Q] - Sair",
        "[V] - Voltar"
    };

    for (int i = 0; i < 5; i++) {
        Color cor = (ctrl->opcao_selecionada == i) ? GREEN : RAYWHITE;
        const char *seta = (ctrl->opcao_selecionada == i) ? "> " : "  ";
        DrawText(TextFormat("%s%s", seta, opcoes[i]), 600, 325 + i * 60, 32, cor);
    }

    if (ctrl->mensagem_menu[0] != '\0') {
        DrawText(ctrl->mensagem_menu, 500, 660, 26, SKYBLUE);
    }

    DrawText("Pressione a tecla da opcao (N, C, S, Q, V) ou clique", 480, 770, 22, GRAY);
    EndDrawing();
}

void DesenharVenceu(const EstadoControles *ctrl) {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("PARABENS! TODAS AS FASES FORAM CONCLUIDAS!", 340, 200, 35, GREEN);
    DesenharOpcoesIniciais(ctrl, 400);
    EndDrawing();
}

void DesenharPerdeu(Save *jogo, const EstadoControles *ctrl) {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("GAME OVER!", 650, 160, 50, RED);
    if (jogo != NULL && jogo->mapa != NULL) {
        DrawText(TextFormat("Fase: %d | Tempo: %ds | Zumbis: %d | Kits: %d",
                            jogo->fase, jogo->mapa->tempoLimite,
                            jogo->mapa->qtdZumbis, jogo->mapa->qtdKits),
                 480, 240, 24, LIGHTGRAY);
    }
    DesenharOpcoesIniciais(ctrl, 400);
    EndDrawing();
}

void DesenharErro() {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("ERRO INESPERADO NO ESTADO DO JOGO!", 460, 400, 35, RED);
    DrawText("Pressione [N] para Menu Inicial ou [Q] para Sair", 500, 460, 24, RAYWHITE);
    EndDrawing();
}

void DesenharFase(const Mapa *mapa, bool portoesAbertos) {
    if (mapa == NULL || mapa->terreno == NULL)
        return;

    BeginDrawing();
    for (int i = 0; i < MAPA_LINHAS; i++) {
        for (int j = 0; j < MAPA_COLUNAS; j++) {
            int posX = j * TAMANHO_BLOCO;
            int posY = i * TAMANHO_BLOCO;
            char celula = mapa->terreno[i][j];

            DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, RAYWHITE);
            DrawRectangleLines(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, LIGHTGRAY);

            switch (celula) {
            case '#':
                DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, DARKGRAY);
                break;
            case 'A':
                DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, SKYBLUE);
                DrawText("A", posX + 12, posY + 10, 20, DARKBLUE);
                break;
            case 'B':
                DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, LIME);
                DrawText("B", posX + 12, posY + 10, 20, DARKGREEN);
                break;
            case 'C':
                DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, GOLD);
                DrawText("C", posX + 12, posY + 10, 20, ORANGE);
                break;
            case 'D':
                if (portoesAbertos) {
                    DrawRectangleLines(posX + 2, posY + 2, TAMANHO_BLOCO - 4, TAMANHO_BLOCO - 4, BROWN);
                } else {
                    DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, BROWN);
                    DrawText("D", posX + 12, posY + 10, 20, WHITE);
                }
                break;
            case 'S':
                DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, PURPLE);
                DrawText("S", posX + 12, posY + 10, 20, WHITE);
                break;
            }
        }
    }
    EndDrawing();
}
