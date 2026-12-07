#include "bolsa.h"
#include "save.h"
#include "tipos.h"
#include <raylib.h>
#include <stddef.h>

// Retorna o intervalo mínimo entre passos conforme a carga (Tabela 2 do PDF)
float ObterIntervaloPasso(int qtd_kits) {
    switch (qtd_kits) {
    case 0:
        return 0.25f; // 4 blocos/s
    case 1:
        return 0.33f; // 3 blocos/s
    case 2:
        return 0.50f; // 2 blocos/s
    case 3:
        return 1.00f; // 1 bloco/s
    default:
        return 0.25f;
    }
}

// Verifica se a célula está dentro da grade e não é obstáculo
bool PodeMover(char **mapa, int lin, int col, bool portoes_abertos) {
    if (mapa == NULL || lin < 0 || lin >= MAPA_LINHAS || col < 0 ||
        col >= MAPA_COLUNAS)
        return false; // Limites da matriz

    char celula = mapa[lin][col];
    if (celula == '#')
        return false; // Parede intransponível

    if (celula == 'D' && !portoes_abertos)
        return false; // Portão de contenção fechado

    return true; // Piso (' '), kits ('a','b','c'), abrigos ('A','B','C') e
                 // saída ('S') são transitáveis
}

// Função auxiliar para descobrir a direção oposta
Direcao DirecaoOposta(Direcao dir) {
    switch (dir) {
    case DIR_UP:
        return DIR_DOWN;
    case DIR_DOWN:
        return DIR_UP;
    case DIR_LEFT:
        return DIR_RIGHT;
    case DIR_RIGHT:
        return DIR_LEFT;
    default:
        return DIR_NONE;
    }
}

// Calcula a próxima coordenada dada uma direção
Posicao ProximaPosicao(Posicao atual, Direcao dir) {
    Posicao prox = atual;
    if (dir == DIR_UP)
        prox.linha--;
    if (dir == DIR_DOWN)
        prox.linha++;
    if (dir == DIR_LEFT)
        prox.coluna--;
    if (dir == DIR_RIGHT)
        prox.coluna++;
    return prox;
}

// Reinicia posição, direção e temporizador de qualquer entidade
void ResetarEntidades(Save *jogo) {

    jogo->jogador.pos_atual = jogo->fase->jogadorInicial;
    jogo->jogador.pos_anterior = jogo->fase->jogadorInicial;
    jogo->jogador.dir = DIR_NONE;
    jogo->jogador.tempo_acumulado = 0.0f;
    // adicionar fazer o jogador dropar as pilhas

    if (jogo->zumbis == NULL)
        return;

    for (int i = 0; i < jogo->fase->qtdZumbis; i++) {
        jogo->zumbis[i].pos_atual = jogo->fase->zumbis[i];
        jogo->zumbis[i].pos_anterior = jogo->fase->zumbis[i];
        jogo->zumbis[i].dir = DIR_NONE;
        jogo->zumbis[i].tempo_acumulado = 0.0f;
    }
}

// Lógica compartilhada de passo para qualquer entidade (jogador ou zumbi)
bool MoverEntidade(Entidade *ent, char **mapa, bool portoes_abertos) {
    if (ent == NULL || ent->dir == DIR_NONE)
        return false;

    Posicao destino = ProximaPosicao(ent->pos_atual, ent->dir);

    if (!PodeMover(mapa, destino.linha, destino.coluna, portoes_abertos))
        return false;

    ent->pos_anterior = ent->pos_atual;
    ent->pos_atual = destino;

    return true;
}

// Movimentação do jogador (estende MoverEntidade com leitura de teclas e
// intervalo por carga)
void AtualizarJogador(Save *jogo, float dt) {
    if (jogo == NULL)
        return;

    Entidade *ent = &jogo->jogador;
    float intervalo = ObterIntervaloPasso(jogo->jogador_totalPacotes);

    if (ent->tempo_acumulado < intervalo) {
        ent->tempo_acumulado += dt;
    }

    // 1. Prioridade fixa de direção (ex: Cima > Baixo > Esquerda > Direita) -
    // documentar no README
    Direcao dir_desejada = DIR_NONE;
    if (IsKeyDown(KEY_UP) || IsKeyDown(KEY_W))
        dir_desejada = DIR_UP;
    else if (IsKeyDown(KEY_DOWN) || IsKeyDown(KEY_S))
        dir_desejada = DIR_DOWN;
    else if (IsKeyDown(KEY_LEFT) || IsKeyDown(KEY_A))
        dir_desejada = DIR_LEFT;
    else if (IsKeyDown(KEY_RIGHT) || IsKeyDown(KEY_D))
        dir_desejada = DIR_RIGHT;

    ent->dir = dir_desejada;

    // Se nenhuma tecla está pressionada, não anda (mas preserva tempo_acumulado
    // para responder sem atraso)
    if (dir_desejada == DIR_NONE)
        return;

    // 2. Só tenta dar o passo se já cumpriu o tempo mínimo de espera
    if (ent->tempo_acumulado >= intervalo) {
        // Só consome o tempo se o movimento foi bem-sucedido (Seção 2.6)
        if (MoverEntidade(ent, jogo->fase->mapa, jogo->portoes_abertos))
            ent->tempo_acumulado = 0.0f;
    }
}

// Coleta explícita de kit ao pressionar ESPAÇO sobre um kit no chão (Seções 2.7
// e 2.8)
bool ColetarKit(Save *jogo) {
    if (jogo == NULL || jogo->fase == NULL || BolsaCheia(&jogo->bolsa)) {
        return false;
    }
    EstadoPacote *estados = jogo->estado_pacotes;
    Pacote *pacotes = jogo->fase->pacotes;
    Posicao *pos_jogador = &jogo->jogador.pos_atual;

    for (int i = 0; i < jogo->fase->qtdKits; i++) {
        if (estados[i] == KIT_NO_CHAO &&
            pacotes[i].posInicial.linha == pos_jogador->linha &&
            pacotes[i].posInicial.coluna == pos_jogador->coluna) {

            Pacote pkg = {i, pacotes[i].tipo, pacotes[i].posInicial};
            if (InserirPacote(&jogo->bolsa, pkg)) {
                estados[i] = KIT_TRANSPORTADO;
                jogo->jogador_totalPacotes = TamanhoBolsa(&jogo->bolsa);
            }
            return true;
        }
    }

    return false;
}

// Entrega explícita do kit do topo ao pressionar ESPAÇO sobre um abrigo
// (Seções 2.7 e 2.14)
bool EntregarKit(Save *jogo) {
    if (jogo == NULL || jogo->fase == NULL || jogo->fase->mapa == NULL) {
        return false;
    }

    int lin = jogo->jogador.pos_atual.linha;
    int col = jogo->jogador.pos_atual.coluna;
    if (lin < 0 || lin >= MAPA_LINHAS || col < 0 || col >= MAPA_COLUNAS) {
        return false;
    }

    char celula = jogo->fase->mapa[lin][col];
    if (celula != 'A' && celula != 'B' && celula != 'C') {
        return false;
    }

    if (BolsaVazia(&jogo->bolsa)) {
        return false;
    }

    Pacote *topo = &jogo->bolsa.topo->pkg;
    char tipoEsperado = (char)(celula - 'A' + 'a');
    // seja qual for a letra na célula, esse calculo transforma na versão
    // minúscula dela.

    if (topo->tipo != tipoEsperado) {
        return false;
    }

    if (topo->id < 0 || topo->id >= jogo->fase->qtdKits ||
        jogo->estado_pacotes == NULL ||
        jogo->fase->pacotes[topo->id].id != topo->id ||
        jogo->fase->pacotes[topo->id].tipo != topo->tipo ||
        jogo->estado_pacotes[topo->id] != KIT_TRANSPORTADO) {
        return false;
    }

    int idTopo = topo->id;
    if (!DesempilharPacote(&jogo->bolsa))
        return false;

    jogo->estado_pacotes[idTopo] = KIT_ENTREGUE;
    jogo->jogador_totalPacotes = TamanhoBolsa(&jogo->bolsa);
    jogo->pontos += 100;
    jogo->kitsPendentes -= 1;

    return true;
}

// Kits pendentes = kits no chão + kits transportados (Seção 2.5)
int ContarKitsPendentes(const Save *jogo) {
    if (jogo == NULL) {
        return 0;
    }
    int pendentes = 0;
    for (int i = 0; i < jogo->fase->qtdKits; i++) {
        if (jogo->estado_pacotes[i] != KIT_ENTREGUE) {
            pendentes++;
        }
    }
    return pendentes;
}

bool PosicoesIguais(Posicao a, Posicao b) {
    return (a.linha == b.linha && a.coluna == b.coluna);
}

bool VerificarColisaoZumbis(const Entidade *jogador, const Entidade *zumbis,
                            int qtd_zumbis) {
    if (jogador == NULL || zumbis == NULL)
        return false;

    for (int i = 0; i < qtd_zumbis; i++) {
        bool mesma_celula =
            PosicoesIguais(jogador->pos_atual, zumbis[i].pos_atual);
        bool cruzou_aresta =
            PosicoesIguais(jogador->pos_atual, zumbis[i].pos_anterior) &&
            PosicoesIguais(jogador->pos_anterior, zumbis[i].pos_atual);

        if (mesma_celula || cruzou_aresta) {
            return true; // Máximo de 1 perda de vida por atualização
        }
    }
    return false;
}

bool TratarColisaoZumbi(Save *jogo, Tela *tela) {
    if (jogo == NULL || jogo->fase == NULL)
        return false;

    jogo->jogador_vidas--;
    jogo->pontos -= 50;
    if (jogo->pontos < 0)
        jogo->pontos = 0;

    if (jogo->jogador_vidas <= 0) {
        jogo->jogador_vidas = 0;
        *tela = TELA_PERDEU;
        return false;
    }

    for (int i = 0; i < jogo->fase->qtdKits; i++)
        if (jogo->estado_pacotes[i] == KIT_TRANSPORTADO) {
            jogo->estado_pacotes[i] = KIT_NO_CHAO;
            LimparBolsa(&jogo->bolsa);
        }

    ResetarEntidades(jogo);

    return true;
}

int PassarFase(Save *jogo) {
    char celula = jogo->fase->mapa[jogo->jogador.pos_atual.linha]
                                  [jogo->jogador.pos_atual.coluna];
    if (celula == 'S' && jogo->kitsPendentes == 0) {
        jogo->pontos += jogo->tempo_jogo;
        if (IniciarFase(jogo, jogo->numero_fase + 1, jogo->pontos,
                    jogo->jogador_vidas)) return -1;
        return true;
    }
    return false;
}

// Escolhe uma direção válida respeitando a regra de evitar reversão
Direcao EscolherDirecaoZumbi(Posicao pos, Direcao dir_atual, char **mapa,
                             bool portoes_abertos) {
    Direcao todas[4] = {DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT};
    Direcao validas_sem_reversao[4];
    int qtd_sem_reversao = 0;

    Direcao oposta = DirecaoOposta(dir_atual);
    bool pode_reverter = false;

    for (int i = 0; i < 4; i++) {
        Posicao teste = ProximaPosicao(pos, todas[i]);
        // Reutiliza a mesma PodeMover do jogador (#, bordas e D fechado
        // bloqueiam)
        if (PodeMover(mapa, teste.linha, teste.coluna, portoes_abertos)) {
            if (todas[i] == oposta) {
                pode_reverter = true;
            } else {
                validas_sem_reversao[qtd_sem_reversao++] = todas[i];
            }
        }
    }

    // Prioridade: escolhe aleatoriamente entre as direções que não sejam voltar
    // atrás
    if (qtd_sem_reversao > 0) {
        int sorteio = GetRandomValue(0, qtd_sem_reversao - 1);
        return validas_sem_reversao[sorteio];
    }

    // Beco sem saída: só resta voltar
    if (pode_reverter)
        return oposta;

    // Totalmente cercado (ex: preso por portões fechados)
    return DIR_NONE;
}

void AtualizarZumbi(Entidade *zumbi, char **mapa, bool portoes_abertos,
                    float dt) {
    const float INTERVALO_ZUMBI = 0.5f; // 2 blocos/s

    if (zumbi == NULL)
        return;

    zumbi->tempo_acumulado += dt;

    if (zumbi->tempo_acumulado >= INTERVALO_ZUMBI) {
        zumbi->tempo_acumulado -= INTERVALO_ZUMBI; // Mantém precisão temporal

        // Tenta continuar na direção atual; se bloqueado ou parado, sorteia
        // nova direção
        if (!MoverEntidade(zumbi, mapa, portoes_abertos)) {
            zumbi->dir = EscolherDirecaoZumbi(zumbi->pos_atual, zumbi->dir,
                                              mapa, portoes_abertos);

            // Executa o passo se houver direção válida; caso contrário fica
            // parado até o próximo intervalo
            if (!MoverEntidade(zumbi, mapa, portoes_abertos))
                zumbi->pos_anterior = zumbi->pos_atual;
        }
    }
}

// Atualiza TODOS os zumbis do vetor a cada frame
void AtualizarZumbis(Entidade *zumbis, int total_zumbis, char **mapa,
                     bool portoes_abertos, float dt) {
    if (zumbis == NULL)
        return;

    for (int i = 0; i < total_zumbis; i++)
        AtualizarZumbi(&zumbis[i], mapa, portoes_abertos, dt);
}