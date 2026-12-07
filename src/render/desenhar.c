#include "desenhar.h"
#include "../bolsa.h"
#include "../tipos.h"

#include <raylib.h>

void DesenharCelula(const Save *jogo, const char celula, const Posicao pos) {
    switch (celula) {
    case '#':
        DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                      DARKGRAY);
        return;
    case 'A':
        DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                      SKYBLUE);
        DrawText("A", pos.linha + 12, pos.coluna + 10, 20, DARKBLUE);
        return;
    case 'B':
        DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                      LIME);
        DrawText("B", pos.linha + 12, pos.coluna + 10, 20, DARKGREEN);
        return;
    case 'C':
        DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                      GOLD);
        DrawText("C", pos.linha + 12, pos.coluna + 10, 20, ORANGE);
        return;
    case 'S':
        DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                      PURPLE);
        DrawText("S", pos.linha + 12, pos.coluna + 10, 20, WHITE);
        return;
    default:
        DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                      RAYWHITE);
        DrawRectangleLines(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                           LIGHTGRAY);
        if (celula != 'D')
            return;
        if (jogo->portoes_abertos) {
            // portao aberto
            DrawRectangleLines(pos.linha + 2, pos.coluna + 2, TAMANHO_BLOCO - 4,
                               TAMANHO_BLOCO - 4, BROWN);
        } else {
            // portao fechado
            DrawRectangle(pos.linha, pos.coluna, TAMANHO_BLOCO, TAMANHO_BLOCO,
                          BROWN);
            DrawText("D", pos.linha + 12, pos.coluna + 10, 20, WHITE);
        }
    }
}

void DesenharPacotes(const Save *jogo) {
    Posicao pos;
    for (int i = 0; i < jogo->fase->qtdKits; i++) {
        pos = jogo->fase->pacotes[i].posInicial;
        if (jogo->estado_pacotes[i] != KIT_NO_CHAO)
            continue;

        pos.coluna *= TAMANHO_BLOCO;
        pos.linha *= TAMANHO_BLOCO;
        pos.coluna += TAMANHO_BLOCO/2;
        pos.linha += TAMANHO_BLOCO/2;
        switch (jogo->fase->pacotes[i].tipo) {
        case 'a':
            DrawCircle(pos.coluna,
                       pos.linha, 16,
                       SKYBLUE);
            DrawText("a", pos.coluna-6, pos.linha-12, 24, BLUE );
            break;
        case 'b':
            DrawCircle(pos.coluna,
                       pos.linha, 16, LIME);
            DrawText("b", pos.coluna-6, pos.linha-12, 24, GREEN );
            break;
        case 'c':
            DrawCircle(pos.coluna,
                       pos.linha, 16, GOLD);
            DrawText("c", pos.coluna-6, pos.linha-12, 24, YELLOW );
            break;
        }
    }
}

void DesenharEntidade(const Texture *sprite, const Entidade *ent) {
    DrawTexture(sprite[ent->dir], ent->pos_atual.coluna * TAMANHO_BLOCO,
                ent->pos_atual.linha * TAMANHO_BLOCO, WHITE);
}

void DesenharHUD(const Save *jogo) {
    DrawRectangle(0, LINHA_HUD, 1600, 80, PURPLE);

    int tempoRestante = jogo->tempo_jogo > 0.0f ? (int)jogo->tempo_jogo : 0;
    int minutos = tempoRestante / 60;
    int segundos = tempoRestante % 60;

    const char *coluna1 =
        TextFormat("VIDAS %d   PONTOS %06d   FASE %d    TEMPO %02d:%02d   KITS "
                   "PENDENTES %d",
                   jogo->jogador_vidas, jogo->pontos, jogo->numero_fase, minutos, segundos,
                   jogo->kitsPendentes
                   // a implementar: calculo de tempo e kits pendentes
        );
    const char *coluna2 = TextFormat(
        "BOLSA %d/3   PORTOES %8s, TAB: menu ESPAÇO: coletar / entregar",
        TamanhoBolsa(&jogo->bolsa),
        jogo->portoes_abertos ? "abertos " : "fechados");

    DrawText(coluna1, 8, LINHA_HUD + 4, 32, WHITE);
    DrawText(coluna2, 8, LINHA_HUD + 44, 32, WHITE);
}

void DesenharOpcoes(const EstadoControles *ctrl, int yBase, bool partidaAtiva) {
    const char *opcoesInativas[] = {"[N] - Novo Jogo", "[C] - Carregar",
                                    "[Q] - Sair"};
    const char *opcoesAtivas[] = {"[N] - Novo Jogo", "[C] - Carregar",
                                  "[S] - Salvar", "[Q] - Sair", "[V] - Voltar"};
    const char **opcoes;
    int quantidade, espacamento;

    if (partidaAtiva) {
        opcoes = opcoesAtivas;
        quantidade = 5;
        espacamento = MENU_PAUSA_ESPACAMENTO;
    } else {
        opcoes = opcoesInativas;
        quantidade = 3;
        espacamento = MENU_INICIAL_ESPACAMENTO;
        DrawText("Salvar [S] e Voltar [V] indisponiveis sem partida ativa", 480,
                 yBase + 225, 22, DARKGRAY);
    }

    for (int i = 0; i < quantidade; i++) {
        Color cor = (ctrl->opcao_selecionada == i) ? YELLOW : RAYWHITE;
        const char *seta = (ctrl->opcao_selecionada == i) ? "> " : "  ";
        DrawText(TextFormat("%s%s", seta, opcoes[i]), 600,
                 yBase + i * espacamento, 34, cor);
    }
}