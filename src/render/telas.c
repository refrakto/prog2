#include "../tipos.h"
#include "desenhar.h"

#include <raylib.h>
#include <stddef.h>

void TelaInicio() {}

void TelaPausa() {}

void TelaVenceu() {
    BeginDrawing();
    DrawText("PARABENS! TODAS AS FASES FORAM CONCLUIDAS!", 340, 400, 35, GREEN);
    DrawText("Pressione ESC para sair", 620, 460, 22, LIGHTGRAY);
    EndDrawing();
}

void TelaPerdeu(const Save *jogo) {
    BeginDrawing();
    DrawText(TextFormat("Fase: %d | Tempo: %ds | Zumbis: %d | Kits: %d "
                        " [N: Prox Fase | P: Portoes]",
                        jogo->numero_fase, jogo->fase->tempoLimite,
                        jogo->fase->qtdZumbis, jogo->fase->qtdKits),
             20, 25, 22, WHITE);
    EndDrawing();
}

void TelaErro() {}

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

    DesenharEntidade(sprites->jogador, &jogo->jogador);
    for (int i = 0; i < jogo->fase->qtdZumbis; i++) {
        DesenharEntidade(sprites->zumbi, &jogo->zumbis[i]);
    }

    DesenharHUD(jogo);
    EndDrawing();
}
