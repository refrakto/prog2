#ifndef ENTIDADES_H
#define ENTIDADES_H

#include "tipos.h"
#include <stdbool.h>

// Retorna o intervalo mínimo entre passos (em segundos) conforme a carga do
// jogador.
float ObterIntervaloPasso(int qtd_kits);

// Verifica se a célula está dentro da grade e não é obstáculo.
bool PodeMover(char **mapa, int lin, int col, bool portoes_abertos);

// Função auxiliar para descobrir a direção oposta.
Direcao DirecaoOposta(Direcao dir);

// Calcula a próxima coordenada dada uma direção.
Posicao ProximaPosicao(Posicao atual, Direcao dir);

// Reinicia posições, direção, bolsa e temporizadores das entidades.
void ResetarEntidades(Mapa *mapa, Jogador *jogador, Entidade *zumbis);

// Executa a coleta de kit se o jogador pressionar ESPAÇO sobre um kit no chão.
// Retorna true se houve tentativa de coleta (sucesso ou carga cheia).
bool ColetarKit(Jogador *jogador, Mapa *mapa, char *mensagem,
                      int tam_msg);

// Executa a entrega do kit do topo se o jogador pressionar ESPAÇO sobre um
// abrigo ('A', 'B' ou 'C'). Retorna true se houve interação com abrigo.
bool EntregarKit(Jogador *jogador, Mapa *mapa, int *pontuacao,
                       char *mensagem, int tam_msg);

// Retorna o total de kits pendentes (no chão + transportados).
int ContarKitsPendentes(const Mapa *mapa);

// Tenta mover uma entidade uma célula na direção atual (retorna true se o passo
// ocorreu).
bool MoverEntidade(Entidade *ent, char **mapa, bool portoes_abertos);

// Atualiza o jogador conforme entrada do teclado e intervalo baseado na carga.
void AtualizarJogador(Jogador *jogador, char **mapa, bool portoes_abertos,
                      float dt);

// Escolhe uma direção válida respeitando a regra de evitar reversão.
Direcao EscolherDirecaoZumbi(Posicao pos, Direcao dir_atual, char **mapa,
                             bool portoes_abertos);

// Inicializa ou reposiciona um zumbi (usado ao carregar mapa ou após colisão).
void ResetarZumbi(Entidade *z, char **mapa, bool portoes_abertos);

// Atualiza um zumbi conforme a lógica automática do PDF (2 blocos/s).
void AtualizarZumbi(Entidade *zumbi, char **mapa, bool portoes_abertos,
                    float dt);

// Atualiza todos os zumbis do vetor a cada frame.
void AtualizarZumbis(Entidade *zumbis, int total_zumbis, char **mapa,
                     bool portoes_abertos, float dt);

#endif
