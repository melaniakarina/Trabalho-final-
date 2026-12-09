#include "jogo.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

extern char nomeMapa[64];

int SimboloValido(char s) {
    return s == '#' || s == '.' || s == 'P' ||
    s == 'C' || s == 'R' || s == 'A' ||
    s == 'E' || s == 'S';
}

Color CorDaCasa(char casa) {
    switch (casa) {
        case '#': return BLACK;
        case 'C': return GOLD;
        case 'R': return GREEN;
        case 'A': return RED;
        case 'E': return PURPLE;
        case 'S': return BLUE;
        default:  return GRAY;
    }
}

const char *TextoDaCasa(char casa) {
    switch (casa) {
        case 'C': return "C";
        case 'R': return "R";
        case 'A': return "A";
        case 'E': return "E";
        case 'S': return "S";
        default:  return "";
    }
}

#define DURACAO_COLETA 0.45f

static float coletaInicio = -100.0f;  
static int coletaLin = 0;
static int coletaCol = 0;

void IniciarAnimacaoColeta(int lin, int col, float tempo) {
    coletaInicio = tempo;
    coletaLin = lin;
    coletaCol = col;
}

static void DesenharPersonagem(Jogo *jogo) {

    Color corpo = {0, 190, 170, 255};
    Color escuro = {15, 40, 55, 255};

    float t = (*jogo).tempoDecorrido;
    float p = (t - coletaInicio) / DURACAO_COLETA;
    int comendo = (p >= 0.0f && p < 1.0f);
    float estica = 0.0f;

    if (comendo) {
        estica = sinf(p * PI);
    }

    int cx = (*jogo).col * TAM_CELULA + TAM_CELULA / 2;
    int cy = (*jogo).lin * TAM_CELULA + TAM_CELULA / 2 + (int)(sinf(t * 6.0f) * 2.0f);

    // corpo
    float raioH = 19.0f * (1.0f + 0.25f * estica);
    float raioV = 19.0f * (1.0f - 0.20f * estica);

    DrawEllipse(cx, cy, raioH, raioV, corpo);

    // olhos
    DrawCircle(cx - 7, cy - 4, 5, WHITE);
    DrawCircle(cx + 7, cy - 4, 5, WHITE);
    DrawCircle(cx - 7, cy - 4, 2.5f, escuro);
    DrawCircle(cx + 7, cy - 4, 2.5f, escuro);

    // boca
    if (comendo) {
        DrawEllipse(cx, cy + 8, 5.0f, 1.0f + 4.0f * estica, escuro);
    } else {
        DrawRectangle(cx - 4, cy + 8, 8, 2, escuro);
    }
    // texto +1 
    if (comendo) {
        int bx = coletaCol * TAM_CELULA + TAM_CELULA / 2;
        int by = coletaLin * TAM_CELULA + TAM_CELULA / 2;

        DrawText("+1", bx - 10, by - 26 - (int)(p * 26.0f), 22, Fade(WHITE, 1.0f - p));
    }
}

char ObterCelula(Jogo *jogo, int lin, int col) {
    return (*jogo).mapa.matriz[lin][col];
}

void AlterarCelula(Jogo *jogo, int lin, int col, char simbolo) {
    (*jogo).mapa.matriz[lin][col] = simbolo;
}

int ValidarMapa(Jogo *jogo) {
    int qtdP = 0;
    int qtdS = 0;

    for (int i = 0; i < jogo->mapa.linhas; i++) {
        for (int j = 0; j < jogo->mapa.colunas; j++) {
            char simbolo = jogo->mapa.matriz[i][j];

            if (!SimboloValido(simbolo)) {
                printf("Erro: simbolo invalido na linha %d, coluna %d.\n",
                       i + 1, j + 1);
                return 0;
            }

            if (simbolo == 'P') {
                qtdP++;
            } else if (simbolo == 'S') {
                qtdS++;
            }
        }
    }

    if (qtdP != 1) {
        printf("Erro: o mapa deve possuir exatamente um P.\n");
        return 0;
    }

    if (qtdS != 1) {
        printf("Erro: o mapa deve possuir exatamente um S.\n");
        return 0;
    }

    return 1;
}


int CarregarMapa(Jogo *jogo, char *arquivo) {
    FILE *fp = fopen(arquivo, "r");
    char linhaTexto[MAX_COLUNAS + 4];
    int ch;

    if (fp == NULL) {
        printf("Erro, nao foi possivel abrir o mapa\n");
        return 0;
    }

    // dimensoes
    if (fscanf(fp, "%d %d", &(*jogo).mapa.linhas, &(*jogo).mapa.colunas) != 2) {
        printf("Erro, dimensoes invalidas.\n");
        fclose(fp);
        return 0;
    }

    if ((*jogo).mapa.linhas < 6 || (*jogo).mapa.colunas < 8 ||
        (*jogo).mapa.linhas > MAX_LINHAS || (*jogo).mapa.colunas > MAX_COLUNAS) {
        printf("Erro, dimensoes fora dos limites\n");
        fclose(fp);
        return 0;
    }

    // energia inicial e minimo de cristais
    if (fscanf(fp, "%d %d", &(*jogo).mapa.energiainicial, &(*jogo).mapa.mincristais) != 2) {
        printf("Erro, energia ou minimo de cristais invalido.\n");
        fclose(fp);
        return 0;
    }

    if ((*jogo).mapa.energiainicial <= 0 || (*jogo).mapa.mincristais < 1) {
        printf("Erro, valores iniciais invalidos.\n");
        fclose(fp);
        return 0;
    }

    // quebra de linha do mapa
    do {
        ch = fgetc(fp);
    } while (ch != '\n' && ch != EOF);

    // matriz do mapa
    for (int i = 0; i < (*jogo).mapa.linhas; i++) {

        if (fgets(linhaTexto, sizeof(linhaTexto), fp) == NULL) {
            printf("Erro: fim inesperado do arquivo de mapa.\n");
            fclose(fp);
            return 0;
        }

        // tira \n e \r
        size_t tam = strcspn(linhaTexto, "\r\n");
        linhaTexto[tam] = '\0';
        if (tam != (size_t)(*jogo).mapa.colunas) {
            printf("Erro: tamanho incorreto na linha %d.\n", i + 1);
            fclose(fp);
            return 0;
        }

        for (int j = 0; j < (*jogo).mapa.colunas; j++) {
            if (!SimboloValido(linhaTexto[j])) {
                printf("Erro, simbolo invalido '%c' na linha %d, coluna %d.\n",
                       linhaTexto[j], i + 3, j + 1);
                fclose(fp);
                return 0;
            }
            (*jogo).mapa.matriz[i][j] = linhaTexto[j];
        }
        (*jogo).mapa.matriz[i][(*jogo).mapa.colunas] = '\0';
    }
    fclose(fp);

    if (!ValidarMapa(jogo)) {
        return 0;
    }

    // guarda e troca o P por chao
    for (int i = 0; i < (*jogo).mapa.linhas; i++) {
        for (int j = 0; j < (*jogo).mapa.colunas; j++) {
            if ((*jogo).mapa.matriz[i][j] == 'P') {
                (*jogo).lin = i;
                (*jogo).col = j;
                (*jogo).mapa.matriz[i][j] = '.';
            }
        }
    }
    return 1;
}


int InicializarJogo(Jogo *jogo, char *arquivo) {

    if (!CarregarMapa(jogo, arquivo)) {
        return 0;
    }
    (*jogo).energia = (*jogo).mapa.energiainicial;
    (*jogo).cristais = 0;
    (*jogo).turnos = 0;
    (*jogo).tempoDecorrido = 0;
    (*jogo).tela = ESTADO_JOGANDO;
    (*jogo).resultado = NENHUM;
    (*jogo).sair = 0;

    strcpy((*jogo).mensagem, "Colete os cristais e alcance a saida!");
    coletaInicio = -100.0f;   // sem animacao no inicio da partida

    // verifica se o mapa cabe na tela
    int larguraNecessaria =
        (*jogo).mapa.colunas * TAM_CELULA + PAINEL;

    int alturaNecessaria =
        (*jogo).mapa.linhas * TAM_CELULA;

    int larguraTela = GetMonitorWidth(GetCurrentMonitor());
    int alturaTela = GetMonitorHeight(GetCurrentMonitor());

    if (larguraNecessaria > larguraTela ||
        alturaNecessaria > alturaTela) {

        printf("Erro: resolucao da tela insuficiente para este mapa.\n");
        return 0;
    }

    // ajusta a janela ao tamanho do mapa
    SetWindowSize(larguraNecessaria, alturaNecessaria);

    return 1;
}


void DesenharMapa(Jogo *jogo) {

    int larguraMapa = (*jogo).mapa.colunas * TAM_CELULA;
    int alturaMapa = (*jogo).mapa.linhas * TAM_CELULA;
    int minutos = (int)(*jogo).tempoDecorrido / 60;
    int segundos = (int)(*jogo).tempoDecorrido % 60;

    ClearBackground((Color){25, 28, 35, 255});

    // casas do mapa
    for (int i = 0; i < (*jogo).mapa.linhas; i++) {
        for (int j = 0; j < (*jogo).mapa.colunas; j++) {
            int x = j * TAM_CELULA;
            int y = i * TAM_CELULA;
            char casa = ObterCelula(jogo, i, j);

            DrawRectangle(x, y, TAM_CELULA - 1, TAM_CELULA - 1, CorDaCasa(casa));
            DrawText(TextoDaCasa(casa), x + 23, y + 17, 28, BLACK);
        }
    }
    DesenharPersonagem(jogo);

    // painel lateral de estatisticas
    DrawRectangle(larguraMapa, 0, PAINEL, alturaMapa, (Color){40, 45, 55, 255});
    DrawText("ESTATISTICAS", larguraMapa + 18, 22, 22, WHITE);
    DrawText(TextFormat("Mapa: %s", nomeMapa), larguraMapa + 18, 55, 18, BLUE);
    DrawText(TextFormat("Energia: %d", (*jogo).energia), larguraMapa + 18, 88, 20, WHITE);
    DrawText(TextFormat("Cristais: %d / %d", (*jogo).cristais, (*jogo).mapa.mincristais),
             larguraMapa + 18, 124, 20, WHITE);
    DrawText(TextFormat("Tempo: %02d:%02d", minutos, segundos), larguraMapa + 18, 196, 20, WHITE);
    DrawText(TextFormat("Turnos: %d", (*jogo).turnos), larguraMapa + 18, 160, 20, WHITE);

    if ((*jogo).mensagem[0] != '\0') {
        DrawRectangle(8, alturaMapa - 42, larguraMapa - 16, 34, (Color){0, 0, 0, 190});
        DrawText((*jogo).mensagem, 16, alturaMapa - 34, 18, WHITE);
    }

    // controles
    DrawText("CONTROLES", larguraMapa + 18, 250, 20, WHITE);
    DrawText("Setas / WASD ", larguraMapa + 18, 284, 16, LIGHTGRAY);
    DrawText("Q: desistir", larguraMapa + 18, 308, 16, LIGHTGRAY);
}