#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tipos.h"

void LiberarMapa(Fase *fase) {
    if (fase == NULL || fase->mapa == NULL)
        return;

    for (int i = 0; i < MAPA_LINHAS; i++)
        free(fase->mapa[i]);

    free(fase->mapa);
    fase->mapa = NULL;
}

static int LerMapa(const char *caminhoArquivo, Fase *fase) {
    FILE *arquivo = fopen(caminhoArquivo, "r");
    if (arquivo == NULL)
        return 0;

    fase->mapa = NULL;
    fase->qtdZumbis = 0;
    fase->qtdKits = 0;
    fase->jogadorInicial.linha = -1;
    fase->jogadorInicial.coluna = -1;
    fase->saida.linha = -1;
    fase->saida.coluna = -1;

    if (fscanf(arquivo, "%d", &fase->tempoLimite) != 1 || fase->tempoLimite <= 0) {
        fclose(arquivo);
        return 0;
    }

    int c;
    while ((c = fgetc(arquivo)) != '\n' && c != EOF)
        ;

    fase->mapa = (char **)malloc(MAPA_LINHAS * sizeof(char *));
    if (fase->mapa == NULL) {
        fclose(arquivo);
        return 0;
    }

    for (int i = 0; i < MAPA_LINHAS; i++) {
        fase->mapa[i] = (char *)malloc((MAPA_COLUNAS + 1) * sizeof(char));
        if (fase->mapa[i] == NULL) {
            for (int k = 0; k < i; k++)
                free(fase->mapa[k]);
            free(fase->mapa);
            fase->mapa = NULL;
            fclose(arquivo);
            return 0;
        }
    }

    char linhaBuffer[MAX_ELEMENTOS];
    for (int i = 0; i < MAPA_LINHAS; i++) {
        if (fgets(linhaBuffer, sizeof(linhaBuffer), arquivo) == NULL) {
            LiberarMapa(fase);
            fclose(arquivo);
            return 0;
        }

        linhaBuffer[strcspn(linhaBuffer, "\r\n")] = '\0';

        if ((int)strlen(linhaBuffer) < MAPA_COLUNAS) {
            LiberarMapa(fase);
            fclose(arquivo);
            return 0;
        }

        for (int j = 0; j < MAPA_COLUNAS; j++) {
            char ch = linhaBuffer[j];

            if (ch == 'P') {
                fase->jogadorInicial.linha = i;
                fase->jogadorInicial.coluna = j;
                fase->mapa[i][j] = ' ';
            } else if (ch == 'Z') {
                if (fase->qtdZumbis < MAX_ELEMENTOS) {
                    fase->zumbis[fase->qtdZumbis].linha = i;
                    fase->zumbis[fase->qtdZumbis].coluna = j;
                    fase->qtdZumbis++;
                }
                fase->mapa[i][j] = ' ';
            } else if (ch == 'a' || ch == 'b' || ch == 'c') {
                if (fase->qtdKits < MAX_ELEMENTOS) {
                    fase->pacotes[fase->qtdKits].pos.linha = i;
                    fase->pacotes[fase->qtdKits].pos.coluna = j;
                    fase->pacotes[fase->qtdKits].tipo = ch;
                    fase->pacotes[fase->qtdKits].estado = KIT_NO_CHAO;
                    fase->qtdKits++;
                }
                fase->mapa[i][j] = ' ';
            } else {
                if (ch == 'S') {
                    fase->saida.linha = i;
                    fase->saida.coluna = j;
                }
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
    return LerMapa(caminho, f);
}

void AtualizarPortoes(bool *portoes_abertos, float *tempo_portoes, float dt) {
    *tempo_portoes += dt;
    if (*tempo_portoes >= 4.0f) {
        *portoes_abertos = !(*portoes_abertos);
        *tempo_portoes -= 4.0f;
    }
}