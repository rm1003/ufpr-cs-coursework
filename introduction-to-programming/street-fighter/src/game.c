#include "../header/game.h"

PGAME alloc_game() {

    PGAME game;

    game = malloc(sizeof(GAME));
    if (!game) {
        perror("Erro na alocacao de struct game.\n");
        return NULL;
    }

    game->background = NULL;
    game->mode = 0;

    return game;
    
}

PGAME init_game() {

    PGAME game = alloc_game();
    PBACKGROUND screen = init_background();
    if (!screen) return NULL;

    game->background = screen;

    return game;
}

void free_game(PGAME game) {
    if (!game) return;
    if (game->background) free_background(game->background);
    free(game);
}