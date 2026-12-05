#include "entidades.h"
#include "tipos.h"
#include <math.h>
#include <raylib.h>
#include <stddef.h>

void DesenharInicio() {}

void DesenharPausa() {}

void DesenharVenceu(const Save *jogo) {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("PARABENS! TODAS AS FASES FORAM CONCLUIDAS!", 340, 360, 35, GREEN);
    if (jogo != NULL) {
        DrawText(TextFormat("PONTUACAO FINAL: %06d", jogo->pontuacao), 590, 420,
                 28, RAYWHITE);
    }
    DrawText("Pressione ESC para sair", 620, 470, 22, LIGHTGRAY);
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

static void ObterEstiloKit(char tipo, Color *fundo, Color *texto,
                           const char **label) {
    if (tipo == 'b') {
        *fundo = LIME;
        *texto = DARKGREEN;
        *label = "b";
    } else if (tipo == 'c') {
        *fundo = GOLD;
        *texto = ORANGE;
        *label = "c";
    } else {
        *fundo = SKYBLUE;
        *texto = DARKBLUE;
        *label = "a";
    }
}

static bool CelulaOcupada(const Save *jogo, int lin, int col) {
    if (jogo->jogador.base.pos_atual.linha == lin &&
        jogo->jogador.base.pos_atual.coluna == col) {
        return true;
    }
    if (jogo->zumbis != NULL) {
        for (int i = 0; i < jogo->mapa->qtdZumbis; i++) {
            if (jogo->zumbis[i].pos_atual.linha == lin &&
                jogo->zumbis[i].pos_atual.coluna == col) {
                return true;
            }
        }
    }
    return false;
}

static void DesenharMarcadorEspecial(int posX, int posY, const char *letra,
                                   Color fundo, Color texto, Color borda,
                                   bool ocupado) {
    DrawRectangle(posX, posY, TAMANHO_BLOCO, TAMANHO_BLOCO, fundo);
    if (ocupado) {
        DrawRectangleLinesEx((Rectangle){(float)posX + 1, (float)posY + 1,
                                         (float)TAMANHO_BLOCO - 2,
                                         (float)TAMANHO_BLOCO - 2},
                             3.0f, WHITE);
        DrawText(letra, posX + 4, posY + 2, 14, texto);
    } else {
        DrawRectangleLinesEx((Rectangle){(float)posX + 1, (float)posY + 1,
                                         (float)TAMANHO_BLOCO - 2,
                                         (float)TAMANHO_BLOCO - 2},
                             2.0f, borda);
        DrawText(letra, posX + 13, posY + 10, 20, texto);
    }
}

static void DesenharHUD(const Save *jogo) {
    int hudY = MAPA_LINHAS * TAMANHO_BLOCO;
    int hudW = MAPA_COLUNAS * TAMANHO_BLOCO;

    DrawRectangle(0, hudY, hudW, 80, (Color){20, 24, 32, 255});
    DrawLine(0, hudY, hudW, hudY, DARKGRAY);

    int kitsPendentes = ContarKitsPendentes(jogo->mapa);

    int segsRestantes = (int)ceilf(jogo->tempo_restante);
    if (segsRestantes < 0) {
        segsRestantes = 0;
    }

    // Linha 1 (40 px): vidas, pontuação (6+ dígitos), fase, tempo, kits pendentes
    DrawText(TextFormat("VIDAS %d   PONTOS %06d   FASE %d   TEMPO %02d:%02d   "
                        "KITS PENDENTES %d%s",
                        jogo->jogador.vidas, jogo->pontuacao, jogo->fase,
                        segsRestantes / 60, segsRestantes % 60, kitsPendentes,
                        kitsPendentes == 0 ? " (SAIDA LIBERADA!)" : ""),
             20, hudY + 10, 20, kitsPendentes == 0 ? GREEN : RAYWHITE);

    // Linha 2 (40 px): carga da base para o topo com destaque no topo
    char itens[CAPACIDADE_PILHA];
    int qtd = 0;
    PONT atual = jogo->jogador.bolsa.topo;
    while (atual != NULL && qtd < CAPACIDADE_PILHA) {
        itens[qtd++] = atual->reg.kit;
        atual = atual->prox;
    }

    if (qtd == 0) {
        DrawText("CARGA: vazia (0/3)", 20, hudY + 48, 18, LIGHTGRAY);
    } else {
        DrawText(TextFormat("CARGA (%d/3) base->topo:", qtd), 20, hudY + 48, 18,
                 RAYWHITE);
        int x = 275;
        for (int i = qtd - 1; i >= 0; i--) {
            bool ehTopo = (i == 0);
            Color fundo, texto;
            const char *label;
            ObterEstiloKit(itens[i], &fundo, &texto, &label);

            DrawRectangle(x, hudY + 44, 24, 24, fundo);
            if (ehTopo) {
                DrawRectangleLinesEx((Rectangle){(float)x - 2, (float)(hudY + 42),
                                                 28.0f, 28.0f},
                                     2.0f, WHITE);
            } else {
                DrawRectangleLines(x, hudY + 44, 24, 24, texto);
            }
            DrawText(label, x + 7, hudY + 47, 18, texto);
            x += 32;

            if (ehTopo) {
                DrawText("(TOPO)", x, hudY + 49, 16, YELLOW);
            }
        }
    }

    DrawText(TextFormat("PORTOES: %s   ESPACO: coletar / entregar",
                        jogo->portoes_abertos ? "abertos" : "fechados"),
             540, hudY + 48, 18, LIGHTGRAY);

    if (jogo->tempo_mensagem > 0.0f && jogo->mensagem_hud[0] != '\0') {
        DrawText(jogo->mensagem_hud, 1020, hudY + 48, 18, YELLOW);
    }
}

void DesenharFase(const Save *jogo) {
    if (jogo == NULL || jogo->mapa == NULL || jogo->mapa->terreno == NULL)
        return;

    const Mapa *mapa = jogo->mapa;
    bool portoesAbertos = jogo->portoes_abertos;
    bool saidaLiberada = (ContarKitsPendentes(mapa) == 0);

    BeginDrawing();
    ClearBackground(BLACK);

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
                DesenharMarcadorEspecial(posX, posY, "A", SKYBLUE, DARKBLUE,
                                         DARKBLUE, CelulaOcupada(jogo, i, j));
                break;
            case 'B':
                DesenharMarcadorEspecial(posX, posY, "B", LIME, DARKGREEN,
                                         DARKGREEN, CelulaOcupada(jogo, i, j));
                break;
            case 'C':
                DesenharMarcadorEspecial(posX, posY, "C", GOLD, ORANGE, ORANGE,
                                         CelulaOcupada(jogo, i, j));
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
                if (saidaLiberada) {
                    DesenharMarcadorEspecial(posX, posY, "S", MAGENTA, WHITE,
                                             GOLD, CelulaOcupada(jogo, i, j));
                } else {
                    DesenharMarcadorEspecial(posX, posY, "S",
                                             (Color){100, 90, 115, 255},
                                             LIGHTGRAY, DARKGRAY,
                                             CelulaOcupada(jogo, i, j));
                }
                break;
            }
        }
    }

    // Desenha kits ainda no chão (estado == KIT_NO_CHAO)
    for (int i = 0; i < mapa->qtdKits; i++) {
        const Pacote *kit = &mapa->pacotes[i];
        if (kit->estado != KIT_NO_CHAO)
            continue;

        int posX = kit->pos.coluna * TAMANHO_BLOCO;
        int posY = kit->pos.linha * TAMANHO_BLOCO;
        Color fundo, texto;
        const char *label;
        ObterEstiloKit(kit->tipo, &fundo, &texto, &label);

        DrawRectangle(posX + 9, posY + 9, 22, 22, fundo);
        DrawRectangleLines(posX + 9, posY + 9, 22, 22, texto);
        DrawText(label, posX + 15, posY + 11, 18, texto);
    }

    // Desenha zumbis
    if (jogo->zumbis != NULL) {
        for (int i = 0; i < mapa->qtdZumbis; i++) {
            int cx = jogo->zumbis[i].pos_atual.coluna * TAMANHO_BLOCO +
                     TAMANHO_BLOCO / 2;
            int cy = jogo->zumbis[i].pos_atual.linha * TAMANHO_BLOCO +
                     TAMANHO_BLOCO / 2;
            DrawCircle(cx, cy, 14, GREEN);
            DrawCircleLines(cx, cy, 14, DARKGREEN);
            DrawText("Z", cx - 6, cy - 9, 18, DARKGREEN);
        }
    }

    // Desenha jogador (entregador)
    {
        int cx = jogo->jogador.base.pos_atual.coluna * TAMANHO_BLOCO +
                 TAMANHO_BLOCO / 2;
        int cy = jogo->jogador.base.pos_atual.linha * TAMANHO_BLOCO +
                 TAMANHO_BLOCO / 2;
        DrawCircle(cx, cy, 15, YELLOW);
        DrawCircleLines(cx, cy, 15, ORANGE);
        DrawText("P", cx - 6, cy - 9, 18, BLACK);
    }

    DesenharHUD(jogo);
    EndDrawing();
}