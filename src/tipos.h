#ifndef TIPOS_H
#define TIPOS_H

#include <raylib.h>
#include <stdbool.h>

#define MAPA_LINHAS 20
#define MAPA_COLUNAS 40
#define TAMANHO_BLOCO 40
#define MAX_ELEMENTOS 100
#define CAPACIDADE_PILHA 3
#define QTD_DIRECOES 5

#define MENU_INICIAL_Y 400
#define MENU_INICIAL_ESPACAMENTO 65
#define MENU_PAUSA_Y 320
#define MENU_PAUSA_ESPACAMENTO 60

typedef enum {
    TELA_INICIAL,
    TELA_JOGO,
    TELA_PAUSA,
    TELA_VENCEU,
    TELA_PERDEU,
    TELA_ERRO,
} Tela;

typedef enum {
    DERROTA_ZUMBI,
    DERROTA_TEMPO,
} MotivoDerrota;

typedef struct {
    int opcao_selecionada; // Índice destacado no menu atual
    bool partida_ativa;  // true quando há partida em andamento (habilita S e V)
    bool acao_novo_jogo; // Flag: inicia mapa1.txt (3 vidas, 0 pontos, carga
                         // vazia)
    bool acao_carregar; // Flag: restaura save binário (permanece no menu até V)
    bool acao_salvar;   // Flag: grava save binário (permanece no menu)
    char mensagem_menu[64]; // Feedback visual (ex: "Jogo salvo!", "Save
                            // carregado!")
} EstadoControles;

// Exigência 2.17: struct obrigatória com linha e coluna
typedef struct {
    int linha;
    int coluna;
} Posicao;

// Relacionado ao kit
typedef enum { KIT_NO_CHAO, KIT_TRANSPORTADO, KIT_ENTREGUE } EstadoPacote;

typedef struct {
    int id;
    char tipo;
    Posicao posInicial;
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
    int tempoLimite, qtdZumbis, qtdKits, portoesAbertos, pontuacaoEntrada;
    Posicao jogadorInicial, saida, *zumbis;
    Pacote *pacotes;
} Fase;

typedef enum { DIR_NONE, DIR_UP, DIR_DOWN, DIR_LEFT, DIR_RIGHT } Direcao;

typedef struct {
    Posicao pos_atual, pos_anterior;
    Direcao dir;
    float tempo_acumulado; // Controla o intervalo entre passos
} Entidade;

typedef struct {
    int numero_fase, jogador_vidas, jogador_totalPacotes, pontos, kitsPendentes;
    bool portoes_abertos;
    float tempo_portoes, tempo_jogo;
    Bolsa bolsa;
    Entidade jogador, *zumbis;
    Fase *fase;
    EstadoPacote *estado_pacotes;
} Save;

typedef struct {
    Texture jogador[QTD_DIRECOES];
    Texture zumbi[QTD_DIRECOES];
} Sprites;

#endif
