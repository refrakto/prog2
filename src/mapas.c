#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "tipos.h"

void LiberarMapa(Mapa *dados) {
    if (dados == NULL || dados->terreno == NULL) {
        return;
    }
    for (int i = 0; i < MAPA_LINHAS; i++) {
        free(dados->terreno[i]);
    }
    free(dados->terreno);
    dados->terreno = NULL;
    dados->qtdKits = 0;
}

static int LerArquivoMapa(const char *caminhoArquivo, Mapa *dados) {
    FILE *arquivo = fopen(caminhoArquivo, "r");
    if (arquivo == NULL) {
        return 0;
    }

    dados->terreno = NULL;
    dados->qtdZumbis = 0;
    dados->qtdKits = 0;
    dados->portoesAbertos = 0;
    dados->jogadorInicial.linha = -1;
    dados->jogadorInicial.coluna = -1;
    dados->saida.linha = -1;
    dados->saida.coluna = -1;

    if (fscanf(arquivo, "%d", &dados->tempoLimite) != 1 ||
        dados->tempoLimite <= 0) {
        fclose(arquivo);
        return 0;
    }

    int c;
    while ((c = fgetc(arquivo)) != '\n' && c != EOF)
        ;

    dados->terreno = (char **)malloc(MAPA_LINHAS * sizeof(char *));
    if (dados->terreno == NULL) {
        fclose(arquivo);
        return 0;
    }

    for (int i = 0; i < MAPA_LINHAS; i++) {
        dados->terreno[i] = (char *)malloc((MAPA_COLUNAS + 1) * sizeof(char));
        if (dados->terreno[i] == NULL) {
            for (int k = 0; k < i; k++)
                free(dados->terreno[k]);
            free(dados->terreno);
            dados->terreno = NULL;
            fclose(arquivo);
            return 0;
        }
    }

    char linhaBuffer[MAX_ELEMENTOS];
    for (int i = 0; i < MAPA_LINHAS; i++) {
        if (fgets(linhaBuffer, sizeof(linhaBuffer), arquivo) == NULL) {
            LiberarMapa(dados);
            fclose(arquivo);
            return 0;
        }

        linhaBuffer[strcspn(linhaBuffer, "\r\n")] = '\0';

        if ((int)strlen(linhaBuffer) < MAPA_COLUNAS) {
            LiberarMapa(dados);
            fclose(arquivo);
            return 0;
        }

        for (int j = 0; j < MAPA_COLUNAS; j++) {
            char ch = linhaBuffer[j];

            if (ch == 'P') {
                dados->jogadorInicial.linha = i;
                dados->jogadorInicial.coluna = j;
                dados->terreno[i][j] = ' ';
            } else if (ch == 'Z') {
                if (dados->qtdZumbis < MAX_ELEMENTOS) {
                    dados->zumbis[dados->qtdZumbis].linha = i;
                    dados->zumbis[dados->qtdZumbis].coluna = j;
                    dados->qtdZumbis++;
                }
                dados->terreno[i][j] = ' ';
            } else if (ch == 'a' || ch == 'b' || ch == 'c') {
                if (dados->qtdKits < MAX_ELEMENTOS) {
                    dados->pacotes[dados->qtdKits].id = dados->qtdKits;
                    dados->pacotes[dados->qtdKits].pos.linha = i;
                    dados->pacotes[dados->qtdKits].pos.coluna = j;
                    dados->pacotes[dados->qtdKits].tipo = ch;
                    dados->pacotes[dados->qtdKits].estado = KIT_NO_CHAO;
                    dados->qtdKits++;
                }
                dados->terreno[i][j] = ' ';
            } else {
                if (ch == 'S') {
                    dados->saida.linha = i;
                    dados->saida.coluna = j;
                }
                dados->terreno[i][j] = ch;
            }
        }
        dados->terreno[i][MAPA_COLUNAS] = '\0';
    }

    fclose(arquivo);

    // Validação obrigatória: todo mapa precisa ter Jogador (P) e Saída (S)
    if (dados->jogadorInicial.linha == -1 || dados->saida.linha == -1) {
        LiberarMapa(dados);
        return 0;
    }

    return 1;
}

int CarregarFase(int numeroFase, Mapa *dados) {
    if (dados == NULL || numeroFase <= 0)
        return 0;

    char caminho[MAX_ELEMENTOS];

    // 1. Tenta primeiro na pasta raiz de execução (padrão da avaliação)
    snprintf(caminho, sizeof(caminho), "mapa%d.txt", numeroFase);
    if (LerArquivoMapa(caminho, dados)) {
        return 1;
    }

    // 2. Se não achar na raiz, tenta na pasta include/mapas/
    snprintf(caminho, sizeof(caminho), "include/mapas/mapa%d.txt", numeroFase);
    return LerArquivoMapa(caminho, dados);
}

void AtualizarPortoes(bool *portoes_abertos, float *tempo_portoes, float dt) {
    *tempo_portoes += dt;
    if (*tempo_portoes >= 4.0f) {
        *portoes_abertos = !(*portoes_abertos);
        *tempo_portoes -= 4.0f;
    }
}