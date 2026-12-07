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

// Reinicia posição, direção e temporizador de qualquer entidade para o estado
// inicial.
void ResetarEntidades(Save *jogo);

// Tenta mover uma entidade uma célula na direção atual (retorna true se o passo
// ocorreu).
bool MoverEntidade(Entidade *ent, char **mapa, bool portoes_abertos);

// Atualiza o jogador conforme entrada do teclado e intervalo baseado na carga.
void AtualizarJogador(Save *jogo, float dt);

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

bool ColetarKit(Save *jogo);

bool EntregarKit(Save *jogo);

bool VerificarColisaoZumbis(const Entidade *jogador, const Entidade *zumbis,
                            int qtd_zumbis);

bool TratarColisaoZumbi(Save *jogo, Tela *tela);

bool PassarFase(Save *jogo);

#endif
