#include "tipos.h"
#include <raylib.h>
#include <stddef.h>

void Inicio() {}

void Pausa() {}

void Venceu() {
    DrawText("PARABENS! TODAS AS FASES FORAM CONCLUIDAS!", 340, 400, 35, GREEN);
    DrawText("Pressione ESC para sair", 620, 460, 22, LIGHTGRAY);
}

void Perdeu(Save *jogo) {
    DrawText(TextFormat("Fase: %d | Tempo: %ds | Zumbis: %d | Kits: %d "
                        " [N: Prox Fase | P: Portoes]",
                        jogo->fase, jogo->mapa->tempoLimite, jogo->mapa->qtdZumbis,
                        jogo->mapa->qtdKits),
             20, 25, 22, WHITE);
}

void Erro() {}

void des_Mapa(const Mapa *mapa, int offsetTopoY, bool portoesAbertos) {
    if (mapa == NULL || mapa->terreno == NULL)
        return;

    for (int i = 0; i < MAPA_LINHAS; i++) {
        for (int j = 0; j < MAPA_COLUNAS; j++) {
            int posX = j * TAMANHO_BLOCO;
            int posY = offsetTopoY + (i * TAMANHO_BLOCO);
            char celula = mapa->terreno[i][j];

            DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, RAYWHITE);
            DrawRectangleLines(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO,
                               LIGHTGRAY);

            if (celula == '#') {
                DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO,
                              DARKGRAY);
            } else if (celula == 'A') {
                DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO,
                              SKYBLUE);
                DrawText("A", posX + 12, posY + 10, 20, DARKBLUE);
            } else if (celula == 'B') {
                DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, LIME);
                DrawText("B", posX + 12, posY + 10, 20, DARKGREEN);
            } else if (celula == 'C') {
                DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, GOLD);
                DrawText("C", posX + 12, posY + 10, 20, ORANGE);
            } else if (celula == 'D') {
                if (portoesAbertos) {
                    DrawRectangleLines(posX + 2, posY + 2, TAMANHO_BLOCO - 4,
                                       TAMANHO_BLOCO - 4, BROWN);
                } else {
                    DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO,
                                  BROWN);
                    DrawText("D", posX + 12, posY + 10, 20, WHITE);
                }
            } else if (celula == 'S') {
                DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, PURPLE);
                DrawText("S", posX + 12, posY + 10, 20, WHITE);
            }
        }
    }
}

void desenhar(Tela tela, Save *jogo) {
    BeginDrawing();
    switch (tela) {
    case JOGO:
        des_Mapa(jogo->mapa, 80, jogo->portoes_abertos);
        break;
    case MENU_INICIAL:
        Inicio();
        break;
    case MENU_PAUSA:
        Pausa();
        break;
    case FIM_VENCEU:
        Venceu();
        break;
    case FIM_PERDEU:
        Perdeu(jogo);
        break;
    default:
        Erro();
    }
    EndDrawing();
}