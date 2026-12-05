#include "controles.h"
#include <raylib.h>

void InicializarControles(EstadoControles *ctrl) {
    ctrl->opcao_menu = 0;
    ctrl->opcao_pausa = 0;
    ctrl->vendo_comandos = false;
    ctrl->painel_tab = false;
    ctrl->sair_jogo = false;
}

void ProcessarControles(Save *jogo, Tela *tela, EstadoControles *ctrl) {
    (void)jogo; // Evita aviso de variável não usada caso ainda não precise

    switch (*tela) {
        case MENU_INICIAL:
            if (ctrl->vendo_comandos) {
                if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_BACKSPACE)) {
                    ctrl->vendo_comandos = false;
                }
                return;
            }

            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
                ctrl->opcao_menu = (ctrl->opcao_menu + 1) % 3;
            }
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
                ctrl->opcao_menu = (ctrl->opcao_menu - 1 + 3) % 3;
            }

            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                if (ctrl->opcao_menu == 0) {
                    *tela = JOGO;
                } else if (ctrl->opcao_menu == 1) {
                    ctrl->vendo_comandos = true;
                } else if (ctrl->opcao_menu == 2) {
                    ctrl->sair_jogo = true;
                }
            }
            break;

        case JOGO:
            // Tecla TAB: Abre/fecha painel de ajuda rápida e status dos kits
            if (IsKeyPressed(KEY_TAB)) {
                ctrl->painel_tab = !ctrl->painel_tab;
            }

            // Tecla P ou ESC: Pausa o jogo
            if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
                ctrl->opcao_pausa = 0;
                *tela = MENU_PAUSA;
            }
            break;

        case MENU_PAUSA:
            if (ctrl->vendo_comandos) {
                if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_ENTER)) {
                    ctrl->vendo_comandos = false;
                }
                return;
            }

            if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
                ctrl->opcao_pausa = (ctrl->opcao_pausa + 1) % 3;
            }
            if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
                ctrl->opcao_pausa = (ctrl->opcao_pausa - 1 + 3) % 3;
            }
            if (IsKeyPressed(KEY_P) || IsKeyPressed(KEY_ESCAPE)) {
                *tela = JOGO;
            }

            if (IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) {
                if (ctrl->opcao_pausa == 0) {
                    *tela = JOGO;
                } else if (ctrl->opcao_pausa == 1) {
                    ctrl->vendo_comandos = true;
                } else if (ctrl->opcao_pausa == 2) {
                    ctrl->opcao_menu = 0;
                    *tela = MENU_INICIAL;
                }
            }
            break;

        case FIM_VENCEU:
        case FIM_PERDEU:
        case FIM_ERRO:
            if (IsKeyPressed(KEY_ENTER)) {
                ctrl->opcao_menu = 0;
                *tela = MENU_INICIAL;
            }
            break;
    }
}
