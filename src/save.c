#include <stdio.h>
#include <stdlib.h>

#include "bolsa.h"
#include "entidades.h"
#include "mapas.h"
#include "tipos.h"

int ProximaFase(Save *jogo, int numero_fase, int pontuacao, int vidas) {
    if (jogo == NULL)
        return 1;

    *jogo = (Save){
        .numero_fase = numero_fase,
        .jogador_totalPacotes = 0,
        .jogador_vidas = vidas,
        .portoes_abertos = true,
        .tempo_portoes = 0.0f,
        .pontos = pontuacao,
    };

    jogo->fase = calloc(1, sizeof(*jogo->fase));
    if (jogo->fase == NULL)
        return 1;

    InicializarBolsa(&jogo->bolsa);

    if (!CarregarFase(jogo->numero_fase, jogo->fase)) {
        printf("Erro critico: mapa1.txt nao encontrado ou invalido!\n");
        LiberarMapa(jogo->fase);
        free(jogo->fase);
        jogo->fase = NULL;
        return 1;
    }

    jogo->kitsPendentes = jogo->fase->qtdKits;
    jogo->fase->pontuacaoEntrada = pontuacao;

    if (jogo->fase->qtdZumbis > 0) {
        jogo->zumbis =
            calloc((size_t)jogo->fase->qtdZumbis, sizeof(*jogo->zumbis));
        if (jogo->zumbis == NULL)
            goto erro_alocacao;
    }

    if (jogo->fase->qtdKits > 0) {
        jogo->estado_pacotes =
            calloc((size_t)jogo->fase->qtdKits, sizeof(*jogo->estado_pacotes));
        if (jogo->estado_pacotes == NULL)
            goto erro_alocacao;

        for (int i = 0; i < jogo->fase->qtdKits; i++)
            jogo->estado_pacotes[i] = KIT_NO_CHAO;
    }

    ResetarEntidades(jogo);

    return 0;

erro_alocacao:
    free(jogo->zumbis);
    free(jogo->estado_pacotes);
    jogo->zumbis = NULL;
    jogo->estado_pacotes = NULL;
    LiberarMapa(jogo->fase);
    free(jogo->fase);
    jogo->fase = NULL;
    return 1;
}