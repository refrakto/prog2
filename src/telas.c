#include "telas.h"
#include <raylib.h>
#include <stddef.h>

static void DesenharTelaComandos() {
    DrawRectangle(250, 120, 1100, 640, Fade(DARKGRAY, 0.95f));
    DrawRectangleLines(250, 120, 1100, 640, GOLD);

    DrawText("COMANDOS DO JOGO", 580, 160, 40, GOLD);

    DrawText("W A S D  ou  SETAS   ->  Movimentar personagem", 340, 260, 28, RAYWHITE);
    DrawText("TAB                  ->  Abrir/Fechar painel de status e ajuda", 340, 320, 28, RAYWHITE);
    DrawText("P  ou  ESC           ->  Pausar o jogo", 340, 380, 28, RAYWHITE);
    DrawText("OBJETIVO             ->  Coletar kits (a,b,c), entregar nos abrigos (A,B,C)", 340, 460, 24, SKYBLUE);
    DrawText("                         e alcancar a saida (S) antes do tempo acabar!", 340, 495, 24, SKYBLUE);

    DrawText("Pressione ENTER ou ESC para voltar", 580, 680, 24, LIGHTGRAY);
}

void DesenharInicio(const EstadoControles *ctrl) {
    BeginDrawing();
    ClearBackground(BLACK);

    DrawText("ZOMBIE RESCUE - PROG 2", 470, 160, 50, GREEN);
    DrawText("UFRJ - Ciencia da Computacao", 610, 225, 24, GRAY);

    const char *opcoes[] = {"JOGAR", "COMANDOS", "SAIR"};
    for (int i = 0; i < 3; i++) {
        Color cor = (ctrl->opcao_menu == i) ? YELLOW : RAYWHITE;
        const char *seta = (ctrl->opcao_menu == i) ? "> " : "  ";
        DrawText(TextFormat("%s%s", seta, opcoes[i]), 680, 380 + i * 70, 38, cor);
    }

    DrawText("Use W/S ou Setas para navegar | ENTER para confirmar", 490, 780, 22, DARKGRAY);

    if (ctrl->vendo_comandos) {
        DesenharTelaComandos();
    }

    EndDrawing();
}

void DesenharPausa(const EstadoControles *ctrl) {
    BeginDrawing();
    ClearBackground(Fade(BLACK, 0.85f));

    DrawText("JOGO PAUSADO", 610, 200, 48, YELLOW);

    const char *opcoes[] = {"CONTINUAR", "COMANDOS", "VOLTAR AO MENU"};
    for (int i = 0; i < 3; i++) {
        Color cor = (ctrl->opcao_pausa == i) ? GREEN : RAYWHITE;
        const char *seta = (ctrl->opcao_pausa == i) ? "> " : "  ";
        DrawText(TextFormat("%s%s", seta, opcoes[i]), 620, 360 + i * 65, 34, cor);
    }

    if (ctrl->vendo_comandos) {
        DesenharTelaComandos();
    }

    EndDrawing();
}

void DesenharPainelTab(const Save *jogo, const EstadoControles *ctrl) {
    if (!ctrl->painel_tab) return;

    DrawRectangle(400, 150, 800, 500, Fade(BLACK, 0.88f));
    DrawRectangleLines(400, 150, 800, 500, SKYBLUE);

    DrawText("STATUS & CONTROLES RAPIDOS [TAB]", 520, 180, 30, SKYBLUE);

    DrawText(TextFormat("Fase Atual: %d", jogo->fase), 450, 250, 26, WHITE);
    DrawText(TextFormat("Vidas Restantes: %d", jogo->jogador.vidas), 450, 295, 26, GREEN);
    DrawText(TextFormat("Kits na Mochila: %d / %d", jogo->jogador.qtd_kits, CAPACIDADE_PILHA), 450, 340, 26, GOLD);
    DrawText(TextFormat("Portoes: %s", jogo->portoes_abertos ? "ABERTOS" : "FECHADOS"), 450, 385, 26,
             jogo->portoes_abertos ? LIME : RED);

    DrawLine(440, 445, 1160, 445, GRAY);
    DrawText("WASD / Setas: Mover   |   P / ESC: Pausar   |   TAB: Fechar", 460, 480, 22, LIGHTGRAY);
}

void DesenharVenceu() {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("PARABENS! TODAS AS FASES FORAM CONCLUIDAS!", 340, 400, 35, GREEN);
    DrawText("Pressione ENTER para voltar ao Menu", 570, 460, 22, LIGHTGRAY);
    EndDrawing();
}

void DesenharPerdeu(Save *jogo) {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("GAME OVER!", 650, 320, 50, RED);
    DrawText(TextFormat("Fase: %d | Tempo: %ds | Zumbis: %d | Kits: %d",
                        jogo->fase, jogo->mapa->tempoLimite,
                        jogo->mapa->qtdZumbis, jogo->mapa->qtdKits),
             480, 410, 24, WHITE);
    DrawText("Pressione ENTER para voltar ao Menu", 570, 470, 22, LIGHTGRAY);
    EndDrawing();
}

void DesenharErro() {
    BeginDrawing();
    ClearBackground(BLACK);
    DrawText("ERRO INESPERADO NO ESTADO DO JOGO!", 460, 400, 35, RED);
    DrawText("Pressione ENTER para voltar ao Menu", 560, 460, 24, RAYWHITE);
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