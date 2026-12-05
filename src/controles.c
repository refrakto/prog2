#include "controles.h"
#include <raylib.h>

void InicializarControles(EstadoControles *ctrl) {
    ctrl->opcao_menu = 0;
    ctrl->opcao_pausa = 0;
    ctrl->vendo_comandos = false;
    ctrl->painel_tab = false;
    ctrl->reiniciar_fase = false;
    ctrl->sair_jogo = false;
}

static void ExecutarAcaoMenuInicial(Tela *tela, EstadoControles *ctrl) {
    if (ctrl->opcao_menu == 0) {
        *tela = JOGO;
    } else if (ctrl->opcao_menu == 1) {
        ctrl->vendo_comandos = true;
    } else if (ctrl->opcao_menu == 2) {
        ctrl->sair_jogo = true;
    }
}

static void ExecutarAcaoMenuPausa(Tela *tela, EstadoControles *ctrl) {
    if (ctrl->opcao_pausa == 0) {
        *tela = JOGO;
    } else if (ctrl->opcao_pausa == 1) {
        ctrl->reiniciar_fase = true;
        *tela = JOGO;
    } else if (ctrl->opcao_pausa == 2) {
        ctrl->vendo_comandos = true;
    } else if (ctrl->opcao_pausa == 3) {
        ctrl->opcao_menu = 0;
        *tela = MENU_INICIAL;
    }
}

void ProcessarControles(Save *jogo, Tela *tela, EstadoControles *ctrl) {
    (void)jogo;
    Vector2 mouse = GetMousePosition();

    switch (*tela) {
        case MENU_INICIAL:
            if (ctrl->vendo_comandos) {
                if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) ||
                    IsKeyPressed(KEY_BACKSPACE) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    ctrl->vendo_comandos = false;
                }
                return;
            }

            // Teclado
            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
                ctrl->opcao_menu = (ctrl->opcao_menu + 1) % 3;
            }
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
                ctrl->opcao_menu = (ctrl->opcao_menu - 1 + 3) % 3;
            }
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                ExecutarAcaoMenuInicial(tela, ctrl);
            }

            // Mouse (retângulos alinhados com DesenharInicio: y = 380 + i * 70)
            for (int i = 0; i < 3; i++) {
                Rectangle areaBotao = { 660, (float)(370 + i * 70), 300, 50 };
                if (CheckCollisionPointRec(mouse, areaBotao)) {
                    ctrl->opcao_menu = i;
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        ExecutarAcaoMenuInicial(tela, ctrl);
                    }
                }
            }
            break;

        case JOGO:
            // Tecla TAB: Abre/fecha painel de status e ajuda rápida
            if (IsKeyPressed(KEY_TAB)) {
                ctrl->painel_tab = !ctrl->painel_tab;
            }

            // Tecla R: Reinício rápido da fase atual
            if (IsKeyPressed(KEY_R)) {
                ctrl->reiniciar_fase = true;
            }

            // Tecla P ou ESC: Pausa o jogo
            if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
                ctrl->opcao_pausa = 0;
                *tela = MENU_PAUSA;
            }
            break;

        case MENU_PAUSA:
            if (ctrl->vendo_comandos) {
                if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) ||
                    IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    ctrl->vendo_comandos = false;
                }
                return;
            }

            // Teclado (4 opções: Continuar, Reiniciar Fase, Comandos, Menu Inicial)
            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
                ctrl->opcao_pausa = (ctrl->opcao_pausa + 1) % 4;
            }
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
                ctrl->opcao_pausa = (ctrl->opcao_pausa - 1 + 4) % 4;
            }
            if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
                *tela = JOGO;
            }
            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                ExecutarAcaoMenuPausa(tela, ctrl);
            }

            // Mouse (alinhado com DesenharPausa: y = 340 + i * 65)
            for (int i = 0; i < 4; i++) {
                Rectangle areaBotao = { 600, (float)(330 + i * 65), 420, 48 };
                if (CheckCollisionPointRec(mouse, areaBotao)) {
                    ctrl->opcao_pausa = i;
                    if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                        ExecutarAcaoMenuPausa(tela, ctrl);
                    }
                }
            }
            break;

        case FIM_VENCEU:
        case FIM_PERDEU:
        case FIM_ERRO:
            if (IsKeyPressed(KEY_ENTER) || IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                ctrl->opcao_menu = 0;
                *tela = MENU_INICIAL;
            }
            break;
    }
}
