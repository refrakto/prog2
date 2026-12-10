#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "save.h"
#include "tipos.h"

void LiberarMapa(Fase *fase) {
    if (fase == NULL)
        return;

    if (fase->mapa != NULL) {
        for (int i = 0; i < MAPA_LINHAS; i++)
            free(fase->mapa[i]);

        free(fase->mapa);
    }
    fase->mapa = NULL;
    free(fase->zumbis);
    fase->zumbis = NULL;
    free(fase->pacotes);
    fase->pacotes = NULL;
    fase->qtdZumbis = 0;
    fase->qtdKits = 0;
}

static int LerMapa(const char *caminhoArquivo, Fase *fase) {
    FILE *arquivo = fopen(caminhoArquivo, "r");
    if (arquivo == NULL)
        return 0;

    fase->mapa = NULL;
    fase->zumbis = NULL;
    fase->pacotes = NULL;
    fase->qtdZumbis = 0;
    fase->qtdKits = 0;
    fase->jogadorInicial.linha = -1;
    fase->jogadorInicial.coluna = -1;
    fase->saida.linha = -1;
    fase->saida.coluna = -1;

    if (fscanf(arquivo, "%d", &fase->tempoLimite) != 1 ||
        fase->tempoLimite <= 0) {
        fclose(arquivo);
        return 0;
    }

    int c;
    while ((c = fgetc(arquivo)) != '\n' && c != EOF)
        ;

    char linhas[MAPA_LINHAS][MAPA_COLUNAS + 1];
    char linhaBuffer[MAPA_COLUNAS + 3];
    for (int i = 0; i < MAPA_LINHAS; i++) {
        if (fgets(linhaBuffer, sizeof(linhaBuffer), arquivo) == NULL) {
            fclose(arquivo);
            return 0;
        }

        linhaBuffer[strcspn(linhaBuffer, "\r\n")] = '\0';

        if ((int)strlen(linhaBuffer) < MAPA_COLUNAS) {
            fclose(arquivo);
            return 0;
        }

        for (int j = 0; j < MAPA_COLUNAS; j++) {
            linhas[i][j] = linhaBuffer[j];
            if (linhas[i][j] == 'Z')
                fase->qtdZumbis++;
            else if (linhas[i][j] == 'a' || linhas[i][j] == 'b' ||
                     linhas[i][j] == 'c')
                fase->qtdKits++;
        }
        linhas[i][MAPA_COLUNAS] = '\0';
    }

    if (fase->qtdZumbis > 0) {
        fase->zumbis = calloc((size_t)fase->qtdZumbis, sizeof(*fase->zumbis));
        if (fase->zumbis == NULL) {
            fclose(arquivo);
            LiberarMapa(fase);
            return 0;
        }
    }

    if (fase->qtdKits > 0) {
        fase->pacotes = calloc((size_t)fase->qtdKits, sizeof(*fase->pacotes));
        if (fase->pacotes == NULL) {
            fclose(arquivo);
            LiberarMapa(fase);
            return 0;
        }
    }

    fase->mapa = calloc(MAPA_LINHAS, sizeof(*fase->mapa));
    if (fase->mapa == NULL) {
        fclose(arquivo);
        LiberarMapa(fase);
        return 0;
    }

    int indiceZumbi = 0;
    int indiceKit = 0;
    for (int i = 0; i < MAPA_LINHAS; i++) {
        fase->mapa[i] = calloc(MAPA_COLUNAS + 1, sizeof(*fase->mapa[i]));
        if (fase->mapa[i] == NULL) {
            fclose(arquivo);
            LiberarMapa(fase);
            return 0;
        }

        for (int j = 0; j < MAPA_COLUNAS; j++) {
            char ch = linhas[i][j];
            if (ch == 'P') {
                fase->jogadorInicial = (Posicao){.linha = i, .coluna = j};
                fase->mapa[i][j] = ' ';
            } else if (ch == 'Z') {
                fase->zumbis[indiceZumbi++] =
                    (Posicao){.linha = i, .coluna = j};
                fase->mapa[i][j] = ' ';
            } else if (ch == 'a' || ch == 'b' || ch == 'c') {
                fase->pacotes[indiceKit] = (Pacote){
                    .id = indiceKit,
                    .tipo = ch,
                    .posInicial = {.linha = i, .coluna = j},
                };
                indiceKit++;
                fase->mapa[i][j] = ' ';
            } else {
                if (ch == 'S')
                    fase->saida = (Posicao){.linha = i, .coluna = j};
                fase->mapa[i][j] = ch;
            }
        }
        fase->mapa[i][MAPA_COLUNAS] = '\0';
    }

    fclose(arquivo);

    // Validação obrigatória: todo mapa precisa ter Jogador (P) e Saída (S)
    if (fase->jogadorInicial.linha == -1 || fase->saida.linha == -1) {
        LiberarMapa(fase);
        return 0;
    }

    return 1;
}

int CarregarFase(int numeroFase, Fase *f) {
    if (f == NULL || numeroFase <= 0)
        return 0;

    char caminho[MAX_ELEMENTOS];

    // 1. Tenta primeiro na pasta raiz de execução (padrão da avaliação)
    snprintf(caminho, sizeof(caminho), "mapa%d.txt", numeroFase);

    if (LerMapa(caminho, f))
        return 1;

    // 2. Se não achar na raiz, tenta na pasta include/mapas/
    snprintf(caminho, sizeof(caminho), "include/mapas/mapa%d.txt", numeroFase);
    if (LerMapa(caminho, f))
        return 1;

    // 3. Quando o executavel e iniciado pela pasta saida/
    snprintf(caminho, sizeof(caminho), "../include/mapas/mapa%d.txt", numeroFase);
    return LerMapa(caminho, f);
}

void AtualizarPortoes(bool *portoes_abertos, float *tempo_portoes, float dt) {
    *tempo_portoes += dt;
    if (*tempo_portoes >= 4.0f) {
        *portoes_abertos = !(*portoes_abertos);
        *tempo_portoes -= 4.0f;
    }
}

bool AtualizarCronometro(float *tempo_restante, float dt) {
    if (tempo_restante == NULL)
        return false;

    *tempo_restante -= dt;
    if (*tempo_restante <= 0.0f) {
        *tempo_restante = 0.0f;
        return true;
    }
    return false;
}

bool ReiniciarFasePorTempo(Save *jogo) {
    if (jogo == NULL || jogo->fase == NULL)
        return false;

    jogo->jogador_vidas--;
    if (jogo->jogador_vidas <= 0) {
        jogo->jogador_vidas = 0;
        return false;
    }

    IniciarFase(jogo, jogo->numero_fase, jogo->pontos, jogo->jogador_vidas);
    return true;
}