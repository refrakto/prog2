#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "bolsa.h"
#include "entidades.h"
#include "mapas.h"
#include "save.h"
#include "tipos.h"

#define TAM_ASSINATURA (sizeof(SAVE_ASSINATURA) - 1)
#define MAX_ENTIDADES (MAPA_LINHAS * MAPA_COLUNAS) // limite para validar

void LiberarPartida(Save *jogo) {
    if (jogo == NULL)
        return;

    LimparBolsa(&jogo->bolsa);
    free(jogo->zumbis);
    jogo->zumbis = NULL;
    free(jogo->estado_pacotes);
    jogo->estado_pacotes = NULL;

    if (jogo->fase != NULL) {
        LiberarMapa(jogo->fase);
        free(jogo->fase);
        jogo->fase = NULL;
    }
}

int IniciarFase(Save *jogo, int numero_fase, int pontuacao, int vidas) {
    if (jogo == NULL)
        return 1;

    // Libera a fase/partida anterior antes de sobrescrever a struct
    // (Secao 2.17: liberar memoria ao substituir fase ou partida)
    LiberarPartida(jogo);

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
        printf("Erro: mapa%d.txt nao encontrado ou invalido!\n", numero_fase);
        LiberarMapa(jogo->fase);
        free(jogo->fase);
        jogo->fase = NULL;
        return 1;
    }

    jogo->kitsPendentes = jogo->fase->qtdKits;
    jogo->fase->pontuacaoEntrada = pontuacao;
    jogo->tempo_jogo = jogo->fase->tempoLimite;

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

/* ===================== Salvamento em arquivo binario =====================
 * Ordem dos dados no arquivo (Secao 2.16). Nenhum ponteiro e gravado: os
 * vetores apontados sao gravados elemento a elemento e reconstruidos ao
 * carregar.
 *
 *  1. assinatura "ZRSAVE" + versao (int)
 *  2. numero da fase, tempo limite, mapa (20 linhas x 40 caracteres)
 *  3. vidas, pontos, pontuacao de entrada da fase
 *  4. tempo restante, estado dos portoes e tempo no ciclo dos portoes
 *  5. posicao inicial do jogador, posicao da saida, Entidade do jogador
 *     (posicao atual, direcao e intervalo parcial do movimento)
 *  6. qtd de zumbis, posicoes iniciais e Entidades dos zumbis
 *  7. qtd de kits, cada kit (id, tipo, posicao original) e seus estados
 *  8. qtd de kits na pilha e os ids da BASE para o TOPO
 * ======================================================================== */

// Escreve 'qtd' elementos e confere o retorno de fwrite
static bool Escrever(FILE *f, const void *dados, size_t tamanho, size_t qtd) {
    if (qtd == 0)
        return true;
    return fwrite(dados, tamanho, qtd, f) == qtd;
}

// Le 'qtd' elementos e confere o retorno de fread
static bool Ler(FILE *f, void *dados, size_t tamanho, size_t qtd) {
    if (qtd == 0)
        return true;
    return fread(dados, tamanho, qtd, f) == qtd;
}

static bool PosicaoValida(Posicao p) {
    return p.linha >= 0 && p.linha < MAPA_LINHAS && p.coluna >= 0 &&
           p.coluna < MAPA_COLUNAS;
}

static bool EntidadeValida(const Entidade *e) {
    return PosicaoValida(e->pos_atual) && PosicaoValida(e->pos_anterior) &&
           e->dir >= DIR_NONE && e->dir <= DIR_RIGHT;
}

ResultadoArquivo SalvarJogo(const Save *jogo) {
    if (jogo == NULL || jogo->fase == NULL || jogo->fase->mapa == NULL)
        return ARQUIVO_ERRO;

    const Fase *fase = jogo->fase;

    // Grava primeiro num arquivo temporario: se algo falhar no meio, o
    // save.bin anterior continua intacto.
    FILE *f = fopen(SAVE_TEMPORARIO, "wb");
    if (f == NULL)
        return ARQUIVO_ERRO;

    int versao = SAVE_VERSAO;
    bool ok = Escrever(f, SAVE_ASSINATURA, 1, TAM_ASSINATURA) &&
              Escrever(f, &versao, sizeof(versao), 1);

    // 2. fase e mapa
    ok = ok && Escrever(f, &jogo->numero_fase, sizeof(int), 1) &&
         Escrever(f, &fase->tempoLimite, sizeof(int), 1);
    for (int i = 0; i < MAPA_LINHAS && ok; i++)
        ok = Escrever(f, fase->mapa[i], sizeof(char), MAPA_COLUNAS);

    // 3. placar
    ok = ok && Escrever(f, &jogo->jogador_vidas, sizeof(int), 1) &&
         Escrever(f, &jogo->pontos, sizeof(int), 1) &&
         Escrever(f, &fase->pontuacaoEntrada, sizeof(int), 1);

    // 4. tempos (duracoes, nunca horario do sistema)
    ok = ok && Escrever(f, &jogo->tempo_jogo, sizeof(float), 1) &&
         Escrever(f, &jogo->portoes_abertos, sizeof(bool), 1) &&
         Escrever(f, &jogo->tempo_portoes, sizeof(float), 1);

    // 5. jogador e saida
    ok = ok && Escrever(f, &fase->jogadorInicial, sizeof(Posicao), 1) &&
         Escrever(f, &fase->saida, sizeof(Posicao), 1) &&
         Escrever(f, &jogo->jogador, sizeof(Entidade), 1);

    // 6. zumbis
    ok = ok && Escrever(f, &fase->qtdZumbis, sizeof(int), 1) &&
         Escrever(f, fase->zumbis, sizeof(Posicao), (size_t)fase->qtdZumbis) &&
         Escrever(f, jogo->zumbis, sizeof(Entidade), (size_t)fase->qtdZumbis);

    // 7. kits
    ok = ok && Escrever(f, &fase->qtdKits, sizeof(int), 1) &&
         Escrever(f, fase->pacotes, sizeof(Pacote), (size_t)fase->qtdKits) &&
         Escrever(f, jogo->estado_pacotes, sizeof(EstadoPacote),
                  (size_t)fase->qtdKits);

    // 8. pilha (somente os ids, da base para o topo)
    Pacote pilha[CAPACIDADE_PILHA];
    int qtdPilha = ListarBolsa(&jogo->bolsa, pilha);
    ok = ok && Escrever(f, &qtdPilha, sizeof(int), 1);
    for (int i = 0; i < qtdPilha && ok; i++)
        ok = Escrever(f, &pilha[i].id, sizeof(int), 1);

    // fclose tambem pode falhar (ex.: disco cheio ao descarregar o buffer)
    if (fclose(f) != 0)
        ok = false;

    if (!ok) {
        remove(SAVE_TEMPORARIO);
        return ARQUIVO_ERRO;
    }

#ifdef _WIN32
    remove(SAVE_ARQUIVO); // no Windows, rename nao substitui arquivo existente
#endif
    if (rename(SAVE_TEMPORARIO, SAVE_ARQUIVO) != 0) {
        remove(SAVE_TEMPORARIO);
        return ARQUIVO_ERRO;
    }
    return ARQUIVO_OK;
}

ResultadoArquivo CarregarJogo(Save *jogo) {

    FILE *f = fopen(SAVE_ARQUIVO, "rb");
    if (f == NULL)
        return ARQUIVO_NAO_ENCONTRADO;

    // Monta a partida numa struct separada: so substitui a atual no final,
    // se tudo der certo.
    Save novo = {0};
    novo.fase = calloc(1, sizeof(*novo.fase));
    Fase *fase = novo.fase;
    bool ok = (fase != NULL);

    // 1. assinatura e versao
    char assinatura[TAM_ASSINATURA];
    int versao = 0;
    ok = ok && Ler(f, assinatura, 1, TAM_ASSINATURA) &&
         memcmp(assinatura, SAVE_ASSINATURA, TAM_ASSINATURA) == 0 &&
         Ler(f, &versao, sizeof(versao), 1) && versao == SAVE_VERSAO;

    // 2. fase e mapa
    ok = ok && Ler(f, &novo.numero_fase, sizeof(int), 1) &&
         novo.numero_fase >= 1 && Ler(f, &fase->tempoLimite, sizeof(int), 1) &&
         fase->tempoLimite > 0;
    if (ok) {
        fase->mapa = calloc(MAPA_LINHAS, sizeof(*fase->mapa));
        ok = (fase->mapa != NULL);
    }
    for (int i = 0; i < MAPA_LINHAS && ok; i++) {
        fase->mapa[i] = calloc(MAPA_COLUNAS + 1, sizeof(char));
        ok = (fase->mapa[i] != NULL) &&
             Ler(f, fase->mapa[i], sizeof(char), MAPA_COLUNAS);
    }

    // 3. placar
    ok = ok && Ler(f, &novo.jogador_vidas, sizeof(int), 1) &&
         novo.jogador_vidas > 0 && Ler(f, &novo.pontos, sizeof(int), 1) &&
         novo.pontos >= 0 && Ler(f, &fase->pontuacaoEntrada, sizeof(int), 1) &&
         fase->pontuacaoEntrada >= 0;

    // 4. tempos
    ok = ok && Ler(f, &novo.tempo_jogo, sizeof(float), 1) &&
         novo.tempo_jogo > 0.0f &&
         Ler(f, &novo.portoes_abertos, sizeof(bool), 1) &&
         Ler(f, &novo.tempo_portoes, sizeof(float), 1) &&
         novo.tempo_portoes >= 0.0f && novo.tempo_portoes < 4.0f;

    // 5. jogador e saida
    ok = ok && Ler(f, &fase->jogadorInicial, sizeof(Posicao), 1) &&
         PosicaoValida(fase->jogadorInicial) &&
         Ler(f, &fase->saida, sizeof(Posicao), 1) &&
         PosicaoValida(fase->saida) &&
         Ler(f, &novo.jogador, sizeof(Entidade), 1) &&
         EntidadeValida(&novo.jogador);

    // 6. zumbis: confere a quantidade ANTES de alocar
    ok = ok && Ler(f, &fase->qtdZumbis, sizeof(int), 1) &&
         fase->qtdZumbis >= 0 && fase->qtdZumbis <= MAX_ENTIDADES;
    if (ok && fase->qtdZumbis > 0) {
        size_t n = (size_t)fase->qtdZumbis;
        fase->zumbis = calloc(n, sizeof(Posicao));
        novo.zumbis = calloc(n, sizeof(Entidade));
        ok = fase->zumbis != NULL && novo.zumbis != NULL &&
             Ler(f, fase->zumbis, sizeof(Posicao), n) &&
             Ler(f, novo.zumbis, sizeof(Entidade), n);
        for (int i = 0; i < fase->qtdZumbis && ok; i++)
            ok = PosicaoValida(fase->zumbis[i]) &&
                 EntidadeValida(&novo.zumbis[i]);
    }

    // 7. kits: confere a quantidade ANTES de alocar
    ok = ok && Ler(f, &fase->qtdKits, sizeof(int), 1) && fase->qtdKits >= 0 &&
         fase->qtdKits <= MAX_ENTIDADES;
    if (ok && fase->qtdKits > 0) {
        size_t n = (size_t)fase->qtdKits;
        fase->pacotes = calloc(n, sizeof(Pacote));
        novo.estado_pacotes = calloc(n, sizeof(EstadoPacote));
        ok = fase->pacotes != NULL && novo.estado_pacotes != NULL &&
             Ler(f, fase->pacotes, sizeof(Pacote), n) &&
             Ler(f, novo.estado_pacotes, sizeof(EstadoPacote), n);
        for (int i = 0; i < fase->qtdKits && ok; i++)
            ok = fase->pacotes[i].id == i &&
                 PosicaoValida(fase->pacotes[i].posInicial) &&
                 novo.estado_pacotes[i] >= KIT_NO_CHAO &&
                 novo.estado_pacotes[i] <= KIT_ENTREGUE;
    }

    // 8. pilha: reconstroi empilhando da base para o topo
    int qtdPilha = 0;
    ok = ok && Ler(f, &qtdPilha, sizeof(int), 1) && qtdPilha >= 0 &&
         qtdPilha <= CAPACIDADE_PILHA;
    InicializarBolsa(&novo.bolsa);
    for (int i = 0; i < qtdPilha && ok; i++) {
        int id = -1;
        ok = Ler(f, &id, sizeof(int), 1) && id >= 0 && id < fase->qtdKits &&
             novo.estado_pacotes[id] == KIT_TRANSPORTADO &&
             InserirPacote(&novo.bolsa, fase->pacotes[id]);
    }

    fclose(f);

    // Coerencia: os kits marcados como transportados sao os da pilha, e os
    // pendentes (chao + carga) sao recalculados a partir dos estados.
    if (ok) {
        int transportados = 0;
        novo.kitsPendentes = 0;
        for (int i = 0; i < fase->qtdKits; i++) {
            if (novo.estado_pacotes[i] == KIT_TRANSPORTADO)
                transportados++;
            if (novo.estado_pacotes[i] != KIT_ENTREGUE)
                novo.kitsPendentes++;
        }
        ok = (transportados == qtdPilha);
        novo.jogador_totalPacotes = qtdPilha;
    }

    if (!ok) {
        LiberarPartida(&novo); // descarta o que foi montado
        return ARQUIVO_ERRO;
    }

    // Sucesso: troca a partida atual pela carregada
    LiberarPartida(jogo);
    *jogo = novo;
    return ARQUIVO_OK;
}
