#ifndef SCREEN_H
#define SCREEN_H

#include <allegro5/allegro5.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>

#include <stdbool.h>

#include "../header/background.h"
#include "../header/keyboard.h"
#include "../header/game.h"
#include "../header/utils.h"

void draw_bitmap(PBACKGROUND background, ALLEGRO_BITMAP *bitmap);

void full_or_not_full_screen(PBACKGROUND background);

char choise_screen(PBACKGROUND background, ALLEGRO_EVENT_QUEUE *queue, ALLEGRO_EVENT event);

char home_screen(PBACKGROUND background, ALLEGRO_EVENT_QUEUE *queue, ALLEGRO_EVENT event); 

int pause_screen(PGAME game, ALLEGRO_EVENT_QUEUE *queue, ALLEGRO_TIMER *timer, ALLEGRO_EVENT event);

#endif /* screen.h */