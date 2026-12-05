#ifndef TIPOS_H
#define TIPOS_H

#include <stdbool.h>
#include "bolsa.h"

#define MAPA_LINHAS 20
#define MAPA_COLUNAS 40
#define TAMANHO_BLOCO 40
#define MAX_ELEMENTOS 100
#define CAPACIDADE_PILHA 3

typedef enum {
    MENU_INICIAL,
    JOGO,
    MENU_PAUSA,
    FIM_VENCEU,
    FIM_PERDEU,
    FIM_ERRO,
} Tela;

// Exigência 2.17: struct obrigatória com linha e coluna
typedef struct {
    int linha;
    int coluna;
} Posicao;

// Relacionado ao kit
typedef enum { KIT_NO_CHAO, KIT_TRANSPORTADO, KIT_ENTREGUE } EstadoPacote;

typedef struct {
    int id;              // Identidade única (ex: índice 0, 1, 2... no vetor)
    char tipo;           // 'a', 'b' ou 'c'
    Posicao pos;         // Posição na grade enquanto estiver no chão
    EstadoPacote estado; // NO_CHAO, TRANSPORTADO ou ENTREGUE
} Pacote;

typedef struct {
    char **terreno;
    int tempoLimite;
    Posicao jogadorInicial;
    Posicao saida;
    Posicao zumbis[MAX_ELEMENTOS];
    int qtdZumbis;
    Pacote pacotes[MAX_ELEMENTOS];
    int qtdKits;
    int portoesAbertos;
} Mapa;

typedef enum { DIR_NONE, DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT } Direcao;

typedef struct {
    Posicao pos_atual;    // Posição atual na matriz
    Posicao pos_anterior; // Exigência 2.11: detectar cruzamento de aresta entre
                          // jogador e zumbi
    Direcao dir;          // Direção atual do movimento
    float tempo_acumulado; // Controla o intervalo entre passos
} Entidade;

typedef struct {
    Entidade base; // "Superclasse" com posições, direção e temporizador
    int vidas;
    int qtd_kits; // 0 a 3 (define a velocidade na Tabela 2)
    BOLSA bolsa;  // Pilha LIFO com os kits transportados (máx. 3)
} Jogador;

typedef struct {
    int fase;
    int pontuacao;
    float tempo_restante;
    bool portoes_abertos;
    Jogador jogador;
    Entidade *zumbis;
    Mapa *mapa;
    char mensagem_hud[64];
    float tempo_mensagem;
} Save;
#endif
