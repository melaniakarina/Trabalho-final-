#include "jogo.h"

int main() {
    Jogo jogo = {0};

    InitWindow(900, 600, "Jogo do trabalho final ");
    SetTargetFPS(60);

    SetExitKey(KEY_NULL);

    while (!WindowShouldClose() && jogo.sair != 1) {
        if (!EscolherMapa(&jogo)) {
            break;
        }

        while (!WindowShouldClose() && jogo.sair == 0) {
            AtualizarJogo(&jogo);

            BeginDrawing();
            ClearBackground(RAYWHITE);

            if (jogo.tela == ESTADO_JOGANDO) {
                DesenharMapa(&jogo);
            } else {
                DesenharTelaFinal(&jogo);
            }
            EndDrawing();
        }
    }
    CloseWindow();
    return 0;
}
