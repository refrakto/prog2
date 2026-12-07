#ifndef SAVE_H
#define SAVE_H

#include "tipos.h"

#define SAVE_ARQUIVO "save.bin"
#define SAVE_TEMPORARIO "save.bin.tmp"
#define SAVE_ASSINATURA "ZRSAVE" // identifica o formato do arquivo
#define SAVE_VERSAO 1

typedef enum {
    ARQUIVO_OK,
    ARQUIVO_NAO_ENCONTRADO, // nao existe salvamento
    ARQUIVO_ERRO,           // falha de leitura/escrita ou arquivo invalido
} ResultadoArquivo;

// Libera a fase atual (se houver) e carrega mapaN.txt. Retorna 0 em caso de
// sucesso e 1 em caso de falha (jogo->fase fica NULL).
int IniciarFase(Save *jogo, int numero_fase, int pontuacao, int vidas);

// Libera toda a memoria dinamica da partida (mapa, kits, zumbis e bolsa).
// Seguro de chamar com a partida zerada ou ja liberada.
void LiberarPartida(Save *jogo);

// Grava o estado pausado em save.bin (Secao 2.16). So retorna ARQUIVO_OK se
// TODOS os dados foram gravados; em caso de falha o save anterior e mantido.
ResultadoArquivo SalvarJogo(const Save *jogo);

// Reconstroi a partida a partir de save.bin. Em caso de falha, 'jogo' NAO e
// alterado (o estado atual continua em memoria).
ResultadoArquivo CarregarJogo(Save *jogo);

#endif
