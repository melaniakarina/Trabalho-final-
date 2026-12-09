#ifndef JOGO_H
#define JOGO_H
#include "raylib.h"

#define MAX_LINHAS 30
#define MAX_COLUNAS 30
#define TAM_CELULA 64
#define PAINEL 240
#define ENERGIA_RECUPERADA 3
#define ENERGIA_PERDIDA 3

typedef enum {
    ESTADO_JOGANDO,
    ESTADO_FIM
} EstadoTela;

typedef enum {
    NENHUM,
    VITORIA,
    PERDA,
    DESISTENCIA
} ResultadoPartida;

typedef struct {
    int linhas;
    int colunas;
    char matriz[MAX_LINHAS][MAX_COLUNAS + 1];
    int energiainicial;
    int mincristais;
} DadosMapa;

typedef struct {
    DadosMapa mapa;
    int lin;
    int col;
    int energia;
    int cristais;
    int turnos;
    float tempoDecorrido;
    EstadoTela tela;
    ResultadoPartida resultado;
    int sair;
    char mensagem[128];
} Jogo;

// funçoes do mapa

int InicializarJogo(Jogo *jogo, char *arquivo);

int CarregarMapa(Jogo *jogo, char *arquivo);

int ValidarMapa(Jogo *jogo);

char ObterCelula(Jogo *jogo, int lin, int col);

void AlterarCelula(Jogo *jogo, int lin, int col, char simbolo);

void DesenharMapa(Jogo *jogo);

// animacao de coleta de cristal
void IniciarAnimacaoColeta(int lin, int col, float tempo);


// funçoes do jogador

void AtualizarJogo(Jogo *jogo);

void Movimentar(Jogo *jogo, int dLin, int dCol);


// funçoes de evento

void ProcessarCelula(Jogo *jogo);

void DesenharTelaFinal(Jogo *jogo);


// funçao do menu (menu.c)
// campo sair: 0 = jogando, 1 = fechar o programa, 2 = voltar ao menu

int EscolherMapa(Jogo *jogo);

#endif