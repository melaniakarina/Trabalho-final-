#include "jogo.h"
#include <stdio.h>
#include <string.h>

//Tempo mínimo necessario para disponibilidade do evento E
#define TEMPO_EVENTO_E 30.0f

void ProcessarCelula(Jogo *jogo) {

    char celula = ObterCelula(jogo, (*jogo).lin, (*jogo).col);

    if (celula == 'C') {
        // cristal
        (*jogo).cristais++;
        AlterarCelula(jogo, (*jogo).lin, (*jogo).col, '.');
        IniciarAnimacaoColeta((*jogo).lin, (*jogo).col, (*jogo).tempoDecorrido);
        strcpy((*jogo).mensagem, "Cristal coletado! +1 cristal.");

    } else if (celula == 'R') {
        // recuperacao de energia
        (*jogo).energia += ENERGIA_RECUPERADA;
        AlterarCelula(jogo, (*jogo).lin, (*jogo).col, '.');
        strcpy((*jogo).mensagem, "Recuperacao: +3 de energia!");

    } else if (celula == 'A') {
        // armadilha:
        (*jogo).energia -= ENERGIA_PERDIDA;
        if ((*jogo).energia < 0) {
            (*jogo).energia = 0;
        }
        AlterarCelula(jogo, (*jogo).lin, (*jogo).col, '.');
        strcpy((*jogo).mensagem, "Armadilha! -3 de energia.");

    } else if (celula == 'E') {

        // verifica se o evento ja esta disponivel
        if ((*jogo).tempoDecorrido >= TEMPO_EVENTO_E) {

            AlterarCelula(jogo, (*jogo).lin, (*jogo).col, '.');

            // calcula a posicao diagonal (baixo e direita)
            int novaLin = (*jogo).lin + 1;
            int novaCol = (*jogo).col + 1;

            if (novaLin < (*jogo).mapa.linhas && novaCol < (*jogo).mapa.colunas) {

                if (ObterCelula(jogo, novaLin, novaCol) != '#') {

                    (*jogo).lin = novaLin;
                    (*jogo).col = novaCol;

                    strcpy((*jogo).mensagem, "Evento E: Ativado, movimento diagonal!");

                    ProcessarCelula(jogo);
                    return;

                } else {
                    strcpy((*jogo).mensagem, "Evento E: movimento diagonal bloqueado por obstaculo.");
                }

            } else {
                strcpy((*jogo).mensagem, "Evento E: movimento diagonal fora dos limites!");
            }

        } else {
            strcpy((*jogo).mensagem, "Evento E ainda indisponivel! Aguarde 30 segundos.");
        }
    } else if (celula == 'S') {
        // saida
        if ((*jogo).cristais >= (*jogo).mapa.mincristais) {
            (*jogo).resultado = VITORIA;
            (*jogo).tela = ESTADO_FIM;
            return;
        } else {
            sprintf((*jogo).mensagem, "Saida bloqueada! Precisa de %d cristais no total.",
                    (*jogo).mapa.mincristais);
        }
    }

    if ((*jogo).energia <= 0) {
        (*jogo).energia = 0;
        (*jogo).resultado = PERDA;
        (*jogo).tela = ESTADO_FIM;
    }
}

void DesenharTelaFinal(Jogo *jogo) {

    const char *resultado = "DESISTENCIA";
    int minutos = (int)(*jogo).tempoDecorrido / 60;
    int segundos = (int)(*jogo).tempoDecorrido % 60;

    if ((*jogo).resultado == VITORIA) {
        resultado = "VITORIA!";
    } else if ((*jogo).resultado == PERDA) {
        resultado = "DERROTA!";
    }

    ClearBackground((Color){25, 28, 35, 255});

    DrawText("PARTIDA ENCERRADA", 40, 45, 34, WHITE);

    if ((*jogo).resultado == VITORIA) {
        DrawText(resultado, 40, 110, 30, GREEN);
    } else {
        DrawText(resultado, 40, 110, 30, ORANGE);
    }

    DrawText(TextFormat("Cristais: %d / %d", (*jogo).cristais, (*jogo).mapa.mincristais),
             40, 175, 22, RAYWHITE);
    DrawText(TextFormat("Turnos jogados: %d", (*jogo).turnos),
             40, 215, 22, RAYWHITE);
    DrawText(TextFormat("Energia restante: %d", (*jogo).energia),
             40, 255, 22, RAYWHITE);
    DrawText(TextFormat("Tempo: %02d:%02d", minutos, segundos),
             40, 295, 22, RAYWHITE);

    DrawText("{R} Voltar ao menu de mapas", 40, 360, 22, LIGHTGRAY);
    DrawText("{Q} Sair", 40, 400, 22, LIGHTGRAY);
}