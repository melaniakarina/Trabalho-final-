#include "raylib.h"

#define MAX_LINHAS 20
#define MAX_COLUNAS 20

typedef enum {
    ESTADO_JOGANDO,
    ESTADO_FIM
} EstadoTela;

typedef enum {
    RES_NENHUM,
    RES_VITORIA,
    RES_DERROTA,
    RES_DESISTENCIA
} ResultadoPartida;

typedef struct {
    int linhas;
    int colunas;
    int energiaInicial;
    int minCristais;
    char matriz[MAX_LINHAS][MAX_COLUNAS + 1];
} DadosMapa;

typedef struct {
    int lin;
    int col;
    int energia;
    int cristais;
    int turnos;
    float tempoDecorrido;
    EstadoTela tela;
    ResultadoPartida resultado;
    char mensagem[128];
} Jogo;

/* mapa.c */
void InicializarJogo(Jogo *jogo);
void DesenharMapa(Jogo *jogo);
int CarregarMapa(const char *arquivo);
int ValidarMapa(void);

char ObterCelula(int lin, int col);
void AlterarCelula(int lin, int col, char simbolo);

int ObterLinhas(void);
int ObterColunas(void);
int ObterMinCristais(void);

/* jogador.c */
void AtualizarJogo(Jogo *jogo);
void TentarMover(Jogo *jogo, int dLin, int dCol);

/* eventos.c */
void ProcessarCelula(Jogo *jogo);
void DesenharTelaFinal(Jogo *jogo);
