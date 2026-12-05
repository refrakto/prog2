#include "tipos.h"
#include <raylib.h>
#include <stddef.h>
#include <math.h>
void DesenharInicio() {}

void DesenharPausa() {}

void DesenharVenceu(const Save *jogo) {
    int pontos = (jogo != NULL) ? jogo->jogador.pontuacao : 0;

    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("VITORIA! TODAS AS FASES FORAM CONCLUIDAS!", 340, 380, 35, GREEN);
    DrawText(TextFormat("PONTUACAO FINAL: %06d", pontos), 580, 440, 30, GOLD);
    DrawText("Pressione ESC para sair", 650, 500, 22, LIGHTGRAY);
    EndDrawing();
}

void DesenharPerdeu(const Save *jogo) {
    const char *texto_motivo = "Motivo desconhecido";
    int pontos = 0;

    if (jogo != NULL) {
        pontos = jogo->jogador.pontuacao;
        if (jogo->motivo_derrota == DERROTA_ZUMBI) {
            texto_motivo = "MOTIVO: Voce foi alcancado por um zumbi!";
        } else if (jogo->motivo_derrota == DERROTA_TEMPO) {
            texto_motivo = "MOTIVO: O tempo de evacuacao esgotou!";
        }
    }

    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("FIM DE JOGO - VOCE PERDEU!", 510, 360, 38, RED);
    DrawText(texto_motivo, 500, 420, 26, WHITE);
    DrawText(TextFormat("PONTUACAO FINAL: %06d", pontos), 580, 470, 30, GOLD);
    DrawText("Pressione ESC para sair", 650, 530, 22, LIGHTGRAY);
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