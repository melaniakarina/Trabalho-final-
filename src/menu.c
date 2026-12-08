#include "jogo.h"
#include <string.h>

#define MAX_MAPAS 100
#define LINHAS_VISIVEIS 10

char nomeMapa[64] = "";

static char caminhos[MAX_MAPAS][256];
static int qtdMapas = 0;

static void ListarMapas(void) {
    FilePathList arquivos = LoadDirectoryFilesEx("mapas", ".txt", false);
    qtdMapas = 0;

    for (int i = 0; i < arquivos.count && qtdMapas < MAX_MAPAS; i++) {
        if (strlen(arquivos.paths[i]) < sizeof(caminhos[0])) {
            strcpy(caminhos[qtdMapas], arquivos.paths[i]);
            qtdMapas++;
        }
    }

    UnloadDirectoryFiles(arquivos);

    // ordena pelo caminho (troca simples)
    for (int i = 0; i < qtdMapas - 1; i++) {
        for (int j = i + 1; j < qtdMapas; j++) {
            if (strcmp(caminhos[i], caminhos[j]) > 0) {
                char temp[256];
                strcpy(temp, caminhos[i]);
                strcpy(caminhos[i], caminhos[j]);
                strcpy(caminhos[j], temp);
            }
        }
    }
}


int EscolherMapa(Jogo *jogo) {

    int selecionado = 0;
    int inicio = 0;          // primeiro item visivel da lista
    char aviso[128] = "";

    // o menu usa uma janela fixa (o jogo ajusta o tamanho ao mapa)
    SetWindowSize(900, 600);

    ListarMapas();

    while (!WindowShouldClose()) {

        // mover a selecao
        if (IsKeyPressed(KEY_DOWN) || IsKeyPressed(KEY_S)) {
            if (selecionado < qtdMapas - 1) {
                selecionado++;
            }
        }
        if (IsKeyPressed(KEY_UP) || IsKeyPressed(KEY_W)) {
            if (selecionado > 0) {
                selecionado--;
            }
        }

        // mantem o item selecionado dentro da parte visivel da lista
        if (selecionado < inicio) {
            inicio = selecionado;
        }
        if (selecionado >= inicio + LINHAS_VISIVEIS) {
            inicio = selecionado - LINHAS_VISIVEIS + 1;
        }

        if (IsKeyPressed(KEY_Q)) {
            return 0;
        }

        if ((IsKeyPressed(KEY_ENTER) || IsKeyPressed(KEY_SPACE)) && qtdMapas > 0) {

            if (InicializarJogo(jogo, caminhos[selecionado])) {
                strncpy(nomeMapa, GetFileName(caminhos[selecionado]), sizeof(nomeMapa) - 1);
                nomeMapa[sizeof(nomeMapa) - 1] = '\0';
                return 1;
            }

            strcpy(aviso, "Mapa invalido! Veja o motivo no terminal.");
        }

        BeginDrawing();
        ClearBackground((Color){25, 28, 35, 255});

        DrawText("Escolha um mapa:", 40, 90, 24, BLUE);

        for (int i = 0; i < LINHAS_VISIVEIS && inicio + i < qtdMapas; i++) {
            int indice = inicio + i;
            int y = 140 + i * 34;

            if (indice == selecionado) {
                DrawRectangle(30, y - 4, 500, 32, (Color){60, 90, 140, 255});
                DrawText(TextFormat("> %s", GetFileName(caminhos[indice])), 40, y, 22, WHITE);
            } else {
                DrawText(GetFileName(caminhos[indice]), 40, y, 22, LIGHTGRAY);
            }
        }

        if (qtdMapas > LINHAS_VISIVEIS) {
            DrawText(TextFormat("%d / %d", selecionado + 1, qtdMapas), 560, 140, 20, LIGHTGRAY);
        }
        DrawText(aviso, 40, 500, 20, RED);
        DrawText("Setas: escolher    Enter: jogar   Q: sair",
                 40, 550, 18, LIGHTGRAY);
        EndDrawing();
    }
    return 0;
}