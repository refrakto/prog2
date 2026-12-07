#include "entidades.h"
#include "save.h"
#include "tipos.h"

#include <raylib.h>
#include <string.h>

void InicializarControles(EstadoControles *ctrl) {
    ctrl->opcao_selecionada = 0;
    ctrl->partida_ativa = false;
    ctrl->acao_novo_jogo = false;
    ctrl->acao_carregar = false;
    ctrl->acao_salvar = false;
    ctrl->mensagem_menu[0] = '\0';
}

static void ExecutarNovoJogo(Tela *tela, EstadoControles *ctrl, Save *jogo) {
    ctrl->acao_novo_jogo = true;
    ctrl->partida_ativa = true;
    ctrl->mensagem_menu[0] = '\0';
    *tela = TELA_JOGO;
    IniciarFase(jogo, 1, 0, 3);
}

static void ExecutarCarregar(EstadoControles *ctrl, Save *jogo) {
    ctrl->acao_carregar = true;
    ctrl->partida_ativa = true; // Após carregar, Voltar (V) fica disponível
    CarregarJogo(jogo);
    strcpy(ctrl->mensagem_menu,
           "Partida carregada! Pressione [V] para voltar.");
}

static void ExecutarSalvar(EstadoControles *ctrl, Save *jogo) {
    if (!ctrl->partida_ativa)
        return;
    ctrl->acao_salvar = true;
    SalvarJogo(jogo);
    strcpy(ctrl->mensagem_menu, "Partida salva com sucesso!");
}

void ProcessarControles(Save *jogo, Tela *tela, EstadoControles *ctrl) {
    Vector2 mouse = GetMousePosition();

    switch (*tela) {
    case TELA_JOGO:
        // Tecla TAB abre o menu e pausa imediatamente cronômetro, portões e
        // movimentos
        if (IsKeyPressed(KEY_TAB)) {
            ctrl->opcao_selecionada = 4; // Destaca V - Voltar por padrão
            ctrl->mensagem_menu[0] = '\0';
            *tela = TELA_PAUSA;
        }

        if (IsKeyPressed(KEY_SPACE)) {
            ColetarKit(jogo);
            EntregarKit(jogo);
            if (PassarFase(jogo) < 0)
                *tela = TELA_VENCEU;
        }

        break;
    case TELA_INICIAL:
    case TELA_VENCEU:
    case TELA_PERDEU: {
        // Sem partida ativa: apenas N (Novo Jogo), C (Carregar) e Q (Sair)
        ctrl->partida_ativa = false;

        if (IsKeyPressed(KEY_N)) {
            ExecutarNovoJogo(tela, ctrl, jogo);
            return;
        }
        if (IsKeyPressed(KEY_C)) {
            ExecutarCarregar(ctrl, jogo);
            *tela = TELA_PAUSA; // Permanece no menu agora com V disponível
            ctrl->opcao_selecionada = 4; // Destaca "V - Voltar"
            return;
        }

        // Navegação opcional por Setas + ENTER ou Mouse (3 opções: 0=N, 1=C,
        // 2=Q)
        if (IsKeyPressed(KEY_DOWN))
            ctrl->opcao_selecionada = (ctrl->opcao_selecionada + 1) % 3;
        if (IsKeyPressed(KEY_UP))
            ctrl->opcao_selecionada = (ctrl->opcao_selecionada + 2) % 3;

        for (int i = 0; i < 3; i++) {
            Rectangle btn = {
                580, (float)(MENU_INICIAL_Y + i * MENU_INICIAL_ESPACAMENTO),
                440, 46};
            if (CheckCollisionPointRec(mouse, btn)) {
                ctrl->opcao_selecionada = i;
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    if (i == 0)
                        ExecutarNovoJogo(tela, ctrl, jogo);
                    else if (i == 1) {
                        ExecutarCarregar(ctrl, jogo);
                        *tela = TELA_PAUSA;
                        ctrl->opcao_selecionada = 4;
                    } else if (i == 2)
                        CloseWindow();
                    return;
                }
            }
        }

        if (IsKeyPressed(KEY_ENTER)) {
            if (ctrl->opcao_selecionada == 0)
                ExecutarNovoJogo(tela, ctrl, jogo);
            else if (ctrl->opcao_selecionada == 1) {
                ExecutarCarregar(ctrl, jogo);
                *tela = TELA_PAUSA;
                ctrl->opcao_selecionada = 4;
            } else if (ctrl->opcao_selecionada == 2)
                CloseWindow();
        }
        break;
    }
    case TELA_PAUSA: {
        // Com partida ativa: N, C, S, Q, V funcionam aqui no menu
        if (IsKeyPressed(KEY_N)) {
            ExecutarNovoJogo(tela, ctrl, jogo);
            return;
        }
        if (IsKeyPressed(KEY_C)) {
            ExecutarCarregar(ctrl, jogo);
            return; // Permanece no menu até V
        }
        if (IsKeyPressed(KEY_S)) {
            ExecutarSalvar(ctrl, jogo);
            return; // Permanece no menu
        }
        if (IsKeyPressed(KEY_V) || IsKeyPressed(KEY_TAB)) {
            ctrl->mensagem_menu[0] = '\0';
            *tela = TELA_JOGO;
            return;
        }

        // Navegação opcional por Setas + ENTER ou Mouse (5 opções: 0=N, 1=C,
        // 2=S, 3=Q, 4=V)
        if (IsKeyPressed(KEY_DOWN))
            ctrl->opcao_selecionada = (ctrl->opcao_selecionada + 1) % 5;
        if (IsKeyPressed(KEY_UP))
            ctrl->opcao_selecionada = (ctrl->opcao_selecionada + 4) % 5;

        for (int i = 0; i < 5; i++) {
            Rectangle btn = {580,
                             (float)(MENU_PAUSA_Y + i * MENU_PAUSA_ESPACAMENTO),
                             440, 46};
            if (CheckCollisionPointRec(mouse, btn)) {
                ctrl->opcao_selecionada = i;
                if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON)) {
                    if (i == 0)
                        ExecutarNovoJogo(tela, ctrl, jogo);
                    else if (i == 1)
                        ExecutarCarregar(ctrl, jogo);
                    else if (i == 2)
                        ExecutarSalvar(ctrl, jogo);
                    else if (i == 3)
                        CloseWindow();
                    else if (i == 4) {
                        ctrl->mensagem_menu[0] = '\0';
                        *tela = TELA_JOGO;
                    }
                    return;
                }
            }
        }

        if (IsKeyPressed(KEY_ENTER)) {
            if (ctrl->opcao_selecionada == 0)
                ExecutarNovoJogo(tela, ctrl, jogo);
            else if (ctrl->opcao_selecionada == 1)
                ExecutarCarregar(ctrl, jogo);
            else if (ctrl->opcao_selecionada == 2)
                ExecutarSalvar(ctrl, jogo);
            else if (ctrl->opcao_selecionada == 3)
                CloseWindow();
            else if (ctrl->opcao_selecionada == 4) {
                ctrl->mensagem_menu[0] = '\0';
                *tela = TELA_JOGO;
            }
        }
        break;
    }

    case TELA_ERRO:
        if (IsKeyPressed(KEY_Q))
            CloseWindow();
        if (IsKeyPressed(KEY_N) || IsKeyPressed(KEY_ENTER)) {
            ctrl->opcao_selecionada = 0;
            *tela = TELA_INICIAL;
        }
        break;
    }
}