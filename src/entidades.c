#include <raylib.h>
#include "tipos.h"
#include <stddef.h>
#include <stdio.h>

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
        col >= MAPA_COLUNAS) {
        return false; // Limites da matriz
    }
    char celula = mapa[lin][col];
    if (celula == '#') {
        return false; // Parede intransponível
    }
    if (celula == 'D' && !portoes_abertos) {
        return false; // Portão de contenção fechado
    }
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
void ResetarEntidades(Mapa *mapa, Jogador *jogador, Entidade *zumbis) {
    if (mapa == NULL || jogador == NULL)
        return;

    jogador->base.pos_atual = mapa->jogadorInicial;
    jogador->base.pos_anterior = mapa->jogadorInicial;
    jogador->base.dir = DIR_NONE;
    jogador->base.tempo_acumulado = 0.0f;

    // Devolve kits transportados à posição original e esvazia a pilha
    for (int i = 0; i < mapa->qtdKits; i++) {
        if (mapa->pacotes[i].estado == KIT_TRANSPORTADO) {
            mapa->pacotes[i].estado = KIT_NO_CHAO;
        }
    }
    LimparBolsa(&jogador->bolsa);
    jogador->qtd_kits = 0;

    if (zumbis != NULL) {
        for (int i = 0; i < mapa->qtdZumbis; i++) {
            zumbis[i].pos_atual = mapa->zumbis[i];
            zumbis[i].pos_anterior = mapa->zumbis[i];
            zumbis[i].dir = DIR_NONE;
            zumbis[i].tempo_acumulado = 0.0f;
        }
    }
}

// Coleta explícita de kit ao pressionar ESPAÇO sobre um kit no chão (Seções 2.7 e 2.8)
bool ColetarKit(Jogador *jogador, Mapa *mapa, char *mensagem,
                      int tam_msg) {
    if (jogador == NULL || mapa == NULL || !IsKeyPressed(KEY_SPACE)) {
        return false;
    }

    for (int i = 0; i < mapa->qtdKits; i++) {
        Pacote *kit = &mapa->pacotes[i];
        if (kit->estado == KIT_NO_CHAO &&
            kit->pos.linha == jogador->base.pos_atual.linha &&
            kit->pos.coluna == jogador->base.pos_atual.coluna) {

            if (BolsaCheia(&jogador->bolsa)) {
                if (mensagem != NULL && tam_msg > 0) {
                    snprintf(mensagem, tam_msg, "Carga cheia! (3/3)");
                    return false;
                }
            }

            REGISTRO reg = {.chave = kit->id, .kit = kit->tipo};
            if (InserirKit(&jogador->bolsa, reg)) {
                kit->estado = KIT_TRANSPORTADO;
                jogador->qtd_kits = TamanhoBolsa(&jogador->bolsa);
                if (mensagem != NULL && tam_msg > 0) {
                    snprintf(mensagem, tam_msg, "Kit %c coletado! (%d/3)",
                             kit->tipo - 'a' + 'A', jogador->qtd_kits);
                }
            }
            return true;
        }
    }

    return false;
}

// Entrega explícita do kit do topo ao pressionar ESPAÇO sobre um abrigo (Seções 2.7 e 2.14)
bool EntregarKit(Jogador *jogador, Mapa *mapa, int *pontuacao,
                       char *mensagem, int tam_msg) {
    if (jogador == NULL || mapa == NULL || mapa->terreno == NULL ||
        !IsKeyPressed(KEY_SPACE)) {
        return false;
    }

    int lin = jogador->base.pos_atual.linha;
    int col = jogador->base.pos_atual.coluna;
    if (lin < 0 || lin >= MAPA_LINHAS || col < 0 || col >= MAPA_COLUNAS) {
        return false;
    }

    char celula = mapa->terreno[lin][col];
    if (celula != 'A' && celula != 'B' && celula != 'C') {
        return false;
    }

    if (BolsaVazia(&jogador->bolsa)) {
        if (mensagem != NULL && tam_msg > 0) {
            snprintf(mensagem, tam_msg, "A Bolsa esta Vazia");
        }
        return true;
    }

    char tipoTopo = VerificarTopo(&jogador->bolsa);
    int idTopo = ConsultarTopo(&jogador->bolsa);
    char tipoEsperado = (char)(celula - 'A' + 'a');

    if (tipoTopo != tipoEsperado) {
        if (mensagem != NULL && tam_msg > 0) {
            snprintf(mensagem, tam_msg,
                     "Abrigo incorreto! Tipo do kit: %c",
                     (char)(tipoTopo - 'a' + 'A'));
        }
        return true;
    }

    if (DesempilharKit(&jogador->bolsa)) {
        jogador->qtd_kits = TamanhoBolsa(&jogador->bolsa);

        if (idTopo >= 0 && idTopo < mapa->qtdKits &&
            mapa->pacotes[idTopo].id == idTopo) {
            mapa->pacotes[idTopo].estado = KIT_ENTREGUE;
        } else {
            for (int i = 0; i < mapa->qtdKits; i++) {
                if (mapa->pacotes[i].id == idTopo) {
                    mapa->pacotes[i].estado = KIT_ENTREGUE;
                    break;
                }
            }
        }

        if (pontuacao != NULL) {
            *pontuacao += 100;
        }
        if (mensagem != NULL && tam_msg > 0) {
            snprintf(mensagem, tam_msg, "Kit %c entregue! +100 pts (%d/3)",
                     celula, jogador->qtd_kits);
        }
    }

    return true;
}

// Kits pendentes = kits no chão + kits transportados (Seção 2.5)
int ContarKitsPendentes(const Mapa *mapa) {
    if (mapa == NULL) {
        return 0;
    }
    int pendentes = 0;
    for (int i = 0; i < mapa->qtdKits; i++) {
        if (mapa->pacotes[i].estado != KIT_ENTREGUE) {
            pendentes++;
        }
    }
    return pendentes;
}

// Lógica compartilhada de passo para qualquer entidade (jogador ou zumbi)
bool MoverEntidade(Entidade *ent, char **mapa, bool portoes_abertos) {
    if (ent == NULL || ent->dir == DIR_NONE) {
        return false;
    }

    Posicao destino = ProximaPosicao(ent->pos_atual, ent->dir);
    if (!PodeMover(mapa, destino.linha, destino.coluna, portoes_abertos)) {
        return false;
    }

    ent->pos_anterior = ent->pos_atual;
    ent->pos_atual = destino;
    return true;
}

// Movimentação do jogador (estende MoverEntidade com leitura de teclas e
// intervalo por carga)
void AtualizarJogador(Jogador *jogador, char **mapa, bool portoes_abertos,
                      float dt) {
    if (jogador == NULL) {
        return;
    }

    Entidade *ent = &jogador->base;
    float intervalo = ObterIntervaloPasso(jogador->qtd_kits);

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
    if (dir_desejada == DIR_NONE) {
        return;
    }

    // 2. Só tenta dar o passo se já cumpriu o tempo mínimo de espera
    if (ent->tempo_acumulado >= intervalo) {
        if (MoverEntidade(ent, mapa, portoes_abertos)) {
            // Só consome o tempo se o movimento foi bem-sucedido (Seção 2.6)
            ent->tempo_acumulado = 0.0f;
        }
    }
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
    if (pode_reverter) {
        return oposta;
    }

    // Totalmente cercado (ex: preso por portões fechados)
    return DIR_NONE;
}

/* Inicializa ou reposiciona um zumbi (usado ao carregar mapa ou após colisão)
void ResetarZumbi(Entidade *z, char **mapa, bool portoes_abertos) {
    if (z == NULL) {
        return;
    }
    ResetarEntidade(z); // Garante que o 1º passo ocorra após 0.5s
    z->dir =
        EscolherDirecaoZumbi(z->pos_atual, DIR_NONE, mapa, portoes_abertos);
}
*/

// Movimentação de um zumbi (estende MoverEntidade com direção automática e
// intervalo fixo de 0.5s)
void AtualizarZumbi(Entidade *zumbi, char **mapa, bool portoes_abertos,
                    float dt) {
    const float INTERVALO_ZUMBI = 0.5f; // 2 blocos/s

    if (zumbi == NULL) {
        return;
    }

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
            if (!MoverEntidade(zumbi, mapa, portoes_abertos)) {
                zumbi->pos_anterior = zumbi->pos_atual;
            }
        }
    }
}

// Atualiza TODOS os zumbis do vetor a cada frame
void AtualizarZumbis(Entidade *zumbis, int total_zumbis, char **mapa,
                     bool portoes_abertos, float dt) {
    if (zumbis == NULL) {
        return;
    }

    for (int i = 0; i < total_zumbis; i++) {
        AtualizarZumbi(&zumbis[i], mapa, portoes_abertos, dt);
    }
}
