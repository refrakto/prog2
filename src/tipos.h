#ifndef TIPOS_H
#define TIPOS_H

#include <stdbool.h>
#include <raylib.h>

#define MAPA_LINHAS 20
#define MAPA_COLUNAS 40
#define TAMANHO_BLOCO 40
#define MAX_ELEMENTOS 100
#define CAPACIDADE_PILHA 3
#define QTD_DIRECOES 5

typedef enum {
    MENU_INICIAL,
    JOGO,
    MENU_PAUSA,
    FIM_VENCEU,
    FIM_PERDEU,
    FIM_ERRO,
} Tela;

// Relacionado ao kit
typedef enum { KIT_NO_CHAO, KIT_TRANSPORTADO, KIT_ENTREGUE } EstadoPacote;

// Exigência 2.17: struct obrigatória com linha e coluna
typedef struct {
    int linha;
    int coluna;
} Posicao;

typedef struct {
    int id;
    char tipo;
    Posicao pos;
    EstadoPacote estado;
} Pacote;

typedef struct aux {
    Pacote pkg;
    struct aux *prox;
} Elemento;

typedef Elemento *Pont;

typedef struct {
    Pont topo;
} Bolsa;

typedef struct {
    char **mapa;
    int tempoLimite, qtdZumbis, qtdKits, portoesAbertos;
    Posicao jogadorInicial, saida, zumbis[MAX_ELEMENTOS];
    Pacote pacotes[MAX_ELEMENTOS];
} Fase;

typedef enum { DIR_NONE, DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT } Direcao;

typedef struct {
    Posicao pos_atual, pos_anterior;
    Direcao dir;
    float tempo_acumulado; // Controla o intervalo entre passos
} Entidade;

typedef struct {
    int numero_fase, jogador_vidas, jogador_totalPacotes, pontos;
    bool portoes_abertos;
    float tempo_portoes;
    Bolsa bolsa;
    Entidade jogador, *zumbis;
    Fase *fase;
} Save;

typedef struct {
    Texture jogador[QTD_DIRECOES];
    Texture zumbi[QTD_DIRECOES];
} Sprites;

#endif
