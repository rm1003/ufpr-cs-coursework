#ifndef GAMEPLAY_H
#define GAMEPLAY_H 

#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_font.h>

#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

#include "../header/defines.h"
#include "../header/game.h"
#include "../header/player.h"
#include "../header/bitmapPositions.h"
#include "../header/screen.h"
#include "../header/utils.h"
#include "../header/joystick.h"
#include "../header/frames.h"
#include "../header/control.h"
#include "../header/box.h"

struct gameplay {
    ALLEGRO_BITMAP *scene;
    ALLEGRO_BITMAP *fighter_1;
    ALLEGRO_BITMAP *fighter_2;
    PPLAYER player_1;
    PPLAYER player_2;
    int p1_wins;
    int p2_wins;
    int fighter_1_id, fighter_2_id;
};

typedef struct gameplay GAMEPLAY, *PGAMEPLAY;

PGAMEPLAY gameplay_create();

void gameplay_destroy(PGAMEPLAY gameplay);

int init_fight(PGAME game, PGAMEPLAY gameplay, ALLEGRO_TIMER *timer);

int choise_fighter(PGAME game, PGAMEPLAY gameplay, ALLEGRO_EVENT_QUEUE *queue, ALLEGRO_EVENT event);

int choise_scene(PGAME game, PGAMEPLAY gameplay, ALLEGRO_EVENT_QUEUE *queue, ALLEGRO_EVENT event);

short init_gameplay_multi(ALLEGRO_EVENT_QUEUE *queue, ALLEGRO_EVENT event, PGAME game, ALLEGRO_TIMER *timer);

#endif /* gameplay.h */