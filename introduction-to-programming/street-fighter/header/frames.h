#ifndef FRAMES_H
#define FRAMES_H

#include "../header/defines.h"
#include "../header/player.h"
#include "../header/box.h"

void frame_for_jumping(PPLAYER player, int *mov, int *index, int *frame_atual);

void frame_for_crouching(PPLAYER player, int *mov, int *index, int *frame_atual);

void frame_update(PPLAYER player, int qtd_sprites, int *frame_atual, int frame_max, int *indice, int movimentation);

void pos_attack_state(PPLAYER player, int *frames, int *index);

void position_check(PPLAYER player, int indice, int mov);

void attacks_frames(PPLAYER player, int *frame_atual, int *indice, int mov, int frames, int framesD);

void hit_frames(PPLAYER player, int *frame_atual, int *indice, int mov, int penalty);

void block_frames(PPLAYER player, int *indice, int mov);

void frame_state(PPLAYER player, int *mov, int *index, int *frame_atual, int frame_max);

#endif /* frames.h */