#ifndef PLAYER_H
#define PLAYER_H

#include <stdlib.h>
#include <stdbool.h>

#include "../header/background.h"
#include "../header/defines.h"
#include "../header/joystick.h"
#include "../header/box.h"

struct player_jump_info {
    float y_drop_speed;
    float y_jump_speed;
    float jump_limit;
};

typedef struct player_jump_info PLAYER_JUMP, *PPLAYER_JUMP;

struct player_states_info {
    bool idle;
    bool walking;
    bool crouching;
    bool drop;
    bool jump;
    bool attack;
    bool block;
    bool hit;
};

typedef struct player_states_info PLAYER_STATES, *PPLAYER_STATES;

struct xy_position {
    float x0;
    float x1;
    float y0;
    float y1;
};

typedef struct xy_position XY_POSITION, *PXY_POSITION;

struct player_info {
    XY_POSITION **bitmap_position;
    PJOYSTICK control;
    PLAYER_STATES states;
    PLAYER_JUMP jump_info;
    PlayerState actual_state;
    Hitbox actual_hitbox;
    PBOX hurtbox;
    PBOX hitbox[FIGHTER_QTD_ATTACKS];
    bool dir; // true = right, false = left
    bool first_sprite_crouching;
    bool first_sprite_jumping;
    int lin_sprites;
    int col_frames;
    int qtd_sprites[QTD_SPRITES];
    float x_position;
    float y_position;
    float x_current;
    float life;
};

typedef struct player_info PLAYER, *PPLAYER;

PPLAYER player_create(int col, int lin, float x_init, float y_init, bool direction);

void flip_dir(PPLAYER player1, PPLAYER player2, int mov1, int mov2, int index1, int index2);

unsigned char jump_collision(PPLAYER player, int max_y);

unsigned char collision(PPLAYER player1, PPLAYER player2, int *mov1, int *mov2, int *index1, int *index2);

unsigned char hit_collision(PPLAYER player1, PPLAYER player2, int mov1, int mov2, int index1, int index2);

void jump(PPLAYER player);

void player_move(PPLAYER player, int steps, unsigned char trajectory, unsigned short max_x, int mov, int index);

void update_states(PPLAYER player, int *mov);

void update_player(PBACKGROUND backgroud ,PPLAYER player1, PPLAYER player2, int *mov1, int *mov2, int *index1, int *index2);

PPLAYER fighter_init
(
    PBACKGROUND background, int max_sprites, int qtd_sprites,
    float init_x, float init_y, float fighter_x, float fighter_y, bool direction
);

PPLAYER player_init(PBACKGROUND background, int x, bool direction);

void free_player(PPLAYER player);

#endif /* player.h */