#ifndef CONTROL_H
#define CONTROL_H

#include "../header/defines.h"
#include "../header/player.h"

void flush_states(PPLAYER player);

void jump_control(PPLAYER player, int *frames, int *index);

void down_control(PPLAYER player, int *frames, int *index);

void move_left_control(PPLAYER player, int *frames, int *index);

void move_right_control(PPLAYER player, int *frames, int *index);

char attack_status(PPLAYER player, int frames);

void control(PPLAYER player1, PPLAYER player2, int keycode, int *frames1, int *frames2, int *mov1, int *mov2, int *index1, int *index2);

void low_punch_control(PPLAYER player, int *frames, int *index);

void mid_punch_control(PPLAYER player, int *frames, int *index);

void high_punch_control(PPLAYER player, int *frames, int *index);

void low_kick_control(PPLAYER player, int *frames, int *index);

void mid_kick_control(PPLAYER player, int *frames, int *index);

void high_kick_control(PPLAYER player, int *frames, int *index);

void fight_control(PPLAYER player1, PPLAYER player2, int keycode, int *frames1, int *frames2, int *mov1, int *mov2, int *index1, int *index2);

void hit_control(PPLAYER player1, PPLAYER player2, int *mov1, int *mov2, int indice_p1, int indice_p2, int *frame_atual_p1, int *frame_atual_p2);

#endif /* control.h */