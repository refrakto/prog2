#ifndef TIPOS_H
#define TIPOS_H

#include <stdbool.h>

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
    int id;
    char tipo;            // 'a', 'b' ou 'c'
    Posicao pos;          // Posição atual na grade
    Posicao pos_original; // Posição de origem no mapa 
    EstadoPacote estado;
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
    Entidade base;
    int vidas;
    int pilha[CAPACIDADE_PILHA]; // IDs dos kits carregados (base -> topo)
    int qtd_kits;                // Contador da pilha (0 a 3)
    int pontuacao;
    int pontuacao_entrada_fase;  
} Jogador;

typedef struct {
    int fase;
    bool portoes_abertos;
    float tempo_portoes;
    float tempo_restante;
    MotivoDerrota motivo_derrota;
    Jogador jogador;
    Entidade *zumbis;
    Mapa *mapa;
} Save;
#endif
