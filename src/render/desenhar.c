#include "desenhar.h"
#include "../bolsa.h"
#include "../tipos.h"

#include <raylib.h>

void DesenharCelula(const Save *jogo, const char celula, const Posicao pos) {
    switch (celula) {
    case '#':
        DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                      DARKGRAY);
        break;
    case 'A':
        DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                      SKYBLUE);
        DrawText("A", pos.linha + 12, pos.coluna + 10, 20, DARKBLUE);
        break;
    case 'B':
        DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                      LIME);
        DrawText("B", pos.linha + 12, pos.coluna + 10, 20, DARKGREEN);
        break;
    case 'C':
        DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                      GOLD);
        DrawText("C", pos.linha + 12, pos.coluna + 10, 20, ORANGE);
        break;
    case 'D':
        if (jogo->portoes_abertos) {
            // default
            DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                          RAYWHITE);
            DrawRectangleLines(pos.linha, pos.coluna, TAMANHO_BLOCO,
                               TAMANHO_BLOCO, LIGHTGRAY);

            // portao aberto
            DrawRectangleLines(pos.linha + 2, pos.coluna + 2, TAMANHO_BLOCO - 4,
                               TAMANHO_BLOCO - 4, BROWN);
        } else {
            // portao fechado
            DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                          BROWN);
            DrawText("D", pos.linha + 12, pos.coluna + 10, 20, WHITE);
        }
        break;
    case 'S':
        DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                      PURPLE);
        DrawText("S", pos.linha + 12, pos.coluna + 10, 20, WHITE);
        break;
    default:
        DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                      RAYWHITE);
        DrawRectangleLines(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                           LIGHTGRAY);
    }
}

void DesenharEntidade(const Texture *sprite, const Entidade *ent) {
    DrawTexture(sprite[ent->dir], ent->pos_atual.coluna * TAMANHO_BLOCO,
                ent->pos_atual.linha * TAMANHO_BLOCO, WHITE);
}

void DesenharHUD(const Save *jogo) {
    DrawRectangle(0, LINHA_HUD, 1600, 80, PURPLE);

    const char *coluna1 =
        TextFormat("VIDAS %d   PONTOS %06d   FASE %d    TEMPO %02d:%02d   KITS "
                   "PENDENTES %d",
                   jogo->jogador_vidas, jogo->pontos, jogo->numero_fase, 0, 0,
                   jogo->fase->qtdKits - 0
                   // a implementar: calculo de tempo e kits pendentes
        );
    const char *coluna2 = TextFormat(
        "BOLSA %d/3   PORTOES %8s, TAB: menu ESPAÇO: coletar / entregar",
        TamanhoBolsa(&jogo->bolsa),
        jogo->portoes_abertos ? "abertos " : "fechados");

    DrawText(coluna1, 8, LINHA_HUD + 4, 32, WHITE);
    DrawText(coluna2, 8, LINHA_HUD + 44, 32, WHITE);
}