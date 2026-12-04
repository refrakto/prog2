#include "tipos.h"
#include <raylib.h>
#include <stddef.h>

void DesenharInicio() {}

void DesenharPausa() {}

void DesenharVenceu() {
    BeginDrawing();
    DrawText("PARABENS! TODAS AS FASES FORAM CONCLUIDAS!", 340, 400, 35, GREEN);
    DrawText("Pressione ESC para sair", 620, 460, 22, LIGHTGRAY);
    EndDrawing();
}

void DesenharPerdeu(Save *jogo) {
    BeginDrawing();
    DrawText(TextFormat("Fase: %d | Tempo: %ds | Zumbis: %d | Kits: %d "
                        " [N: Prox Fase | P: Portoes]",
                        jogo->fase, jogo->mapa->tempoLimite,
                        jogo->mapa->qtdZumbis, jogo->mapa->qtdKits),
             20, 25, 22, WHITE);
    EndDrawing();
}

void DesenharErro() {}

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
            DrawRectangleLines(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO,
                               LIGHTGRAY);

            switch (celula) {
            case '#':
                DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO,
                              DARKGRAY);
                break;
            case 'A':
                DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO,
                              SKYBLUE);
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
                    DrawRectangleLines(posX + 2, posY + 2, TAMANHO_BLOCO - 4,
                                       TAMANHO_BLOCO - 4, BROWN);
                } else {
                    DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO,
                                  BROWN);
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