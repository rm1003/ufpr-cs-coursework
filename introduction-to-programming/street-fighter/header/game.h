#ifndef GAME_H
#define GAME_H

#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>

#include "../header/background.h"

struct Game {
    PBACKGROUND background;
    char mode;
};

typedef struct Game GAME, *PGAME;

PGAME alloc_game();

PGAME init_game();

void free_game(PGAME game);

#endif /* game.h */