static void DesenharTelaComandos() {
    DrawRectangle(250, 110, 1100, 660, Fade(DARKGRAY, 0.96f));
    DrawRectangleLines(250, 110, 1100, 660, GOLD);

    DrawText("COMANDOS DO JOGO", 580, 150, 40, GOLD);

    DrawText("W A S D  ou  SETAS   ->  Movimentar personagem", 340, 240, 28, RAYWHITE);
    DrawText("TAB                  ->  Abrir/Fechar painel de status e ajuda", 340, 295, 28, RAYWHITE);
    DrawText("R                    ->  Reiniciar a fase atual", 340, 350, 28, RAYWHITE);
    DrawText("P  ou  ESC           ->  Pausar o jogo", 340, 405, 28, RAYWHITE);
    DrawText("OBJETIVO             ->  Coletar kits (a,b,c), entregar nos abrigos (A,B,C)", 340, 480, 24, SKYBLUE);
    DrawText("                         e alcancar a saida (S) antes do tempo acabar!", 340, 515, 24, SKYBLUE);

    DrawText("Pressione ENTER, ESC ou clique para voltar", 530, 690, 24, LIGHTGRAY);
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

    DrawText("Use W/S, Setas ou Mouse | ENTER ou Clique para confirmar", 450, 780, 22, DARKGRAY);

    if (ctrl->vendo_comandos) {
        DesenharTelaComandos();
    }

    EndDrawing();
}

void DesenharPausa(const EstadoControles *ctrl) {
    BeginDrawing();
    ClearBackground(Fade(BLACK, 0.85f));

    DrawText("JOGO PAUSADO", 610, 180, 48, YELLOW);

    const char *opcoes[] = {"CONTINUAR", "REINICIAR FASE", "COMANDOS", "VOLTAR AO MENU"};
    for (int i = 0; i < 4; i++) {
        Color cor = (ctrl->opcao_pausa == i) ? GREEN : RAYWHITE;
        const char *seta = (ctrl->opcao_pausa == i) ? "> " : "  ";
        DrawText(TextFormat("%s%s", seta, opcoes[i]), 620, 340 + i * 65, 34, cor);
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
    DrawText("WASD/Setas: Mover | R: Reiniciar | P/ESC: Pausar | TAB: Fechar", 435, 480, 20, LIGHTGRAY);
}
