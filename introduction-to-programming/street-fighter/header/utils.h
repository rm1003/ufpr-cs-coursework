#ifndef UTILS_H
#define UTILS_H

#include <allegro5/allegro5.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>

#include <stdio.h>

#include "../header/defines.h"
#include "../header/game.h"
#include "../header/player.h"
#include "../header/bitmapPositions.h"
// #include "../header/gameplay.h"

struct rectangle_info {
    float rec_x0;
    float rec_y0;
    float rec_x1;
    float rec_y1;
    float rec_x0_full;
    float rec_y0_full;
    float rec_x1_full;
    float rec_y1_full;
};

typedef struct rectangle_info RECTANGLE_INFO, *PRECTANGLE_INFO;

void fade_in(ALLEGRO_DISPLAY *display, ALLEGRO_BITMAP *bitmap, float speed);

void fade_out(ALLEGRO_DISPLAY *display, ALLEGRO_BITMAP *bitmap, float speed);

int position_update(int x, int op);

float rectangle_position_update(float value, int op, float scale, bool full_screen, float destination, float distance);

void rectangle_info_update
(
    float *x0, float *x1, float *x0_full, float *x1_full, 
    float scale, float screen_size, float destination, float distance, int op
);

void init_rectangle
(
    float *x0, float *x1, float *y0, float *y1, 
    float *x0_full, float *x1_full, float *y0_full, float *y1_full,
    float scale, float x_init, float x_tam, float y_init, float y_tam
);

void update_infos(PRECTANGLE_INFO info, float scale, float tam, float destination, float distance, int op, int *position);

void draw_scaled_bitmaps(ALLEGRO_BITMAP *bitmap, float x0, float y0, float x1, float y1);

PRECTANGLE_INFO init_rectangle_info(PGAME game, float x_destination, float x_tam, float y_destination, float y_tam);

ALLEGRO_BITMAP *capture_screen();

void fighter_bitmap_position_init(PPLAYER player, int id);

void flip_direction(PPLAYER player);

#endif /* utils.c */