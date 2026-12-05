#ifndef BACKGROUND_H
#define BACKGROUND_H

#include <allegro5/allegro5.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_primitives.h>

#include <stdio.h>
#include <stdbool.h>

#include "../header/keyboard.h"
#include "../header/defines.h"

struct Background {
    ALLEGRO_DISPLAY *display;
    bool full_screen;
    int screen_x_size;
    int screen_y_size;
    int full_screen_x_size;
    int full_screen_y_size;
    float scale;
    float scale_full_screen;
    ALLEGRO_FONT *normal_font;
    ALLEGRO_FONT *normal_font_full_screen;
    ALLEGRO_FONT *font;
    ALLEGRO_FONT *font_full_screen;
};

typedef struct Background BACKGROUND, *PBACKGROUND;

PBACKGROUND alloc_background();

PBACKGROUND init_background();

void free_background(PBACKGROUND background);



#endif /* background.h */