#include "../header/player.h"



PPLAYER player_create(int col, int lin, float x_init, float y_init, bool direction) {

    if (col <= 0 || lin <= 0) return NULL;

    PPLAYER player = (PPLAYER) malloc(sizeof(PLAYER));
    if (player == NULL) {
        return NULL;
    }
    player->bitmap_position = (XY_POSITION **) malloc(sizeof(PXY_POSITION) * lin);
    if (player->bitmap_position == NULL) {
        return NULL;
    }
    for (int i = 0; i < lin; i++) {
        player->bitmap_position[i] = (PXY_POSITION) malloc(sizeof(XY_POSITION) * col);
        if (player->bitmap_position[i] == NULL) {
            for (int j = 0; j < i; j++) {
                free(player->bitmap_position[j]);
            }
            free(player->bitmap_position);
            free(player);
            return NULL;
        }
    }
    player->states.idle = true;
    player->states.walking = false;
    player->states.crouching = false;
    player->states.jump = false;
    player->states.drop = true;
    player->states.attack = false;
    player->states.block = false;
    player->states.hit = false;

    player->jump_info.y_drop_speed = 0;
    player->jump_info.y_jump_speed = JUMP_SPEED;
    player->jump_info.jump_limit = 0;

    player->control = joystick_create();
    player->actual_hitbox = HITBOX_LOW;
    player->hurtbox = box_create();
    for (int i = 0; i < FIGHTER_QTD_ATTACKS; i++) {
        player->hitbox[i] = box_create();
    }

    player->actual_state = STATE_IDLE;

    player->dir = direction;
    player->first_sprite_crouching = false;
    player->first_sprite_jumping = false;
    player->lin_sprites = lin;
    player->col_frames = col;

    for (int i = 0; i < QTD_SPRITES; i++) {
        player->qtd_sprites[i] = 0;
    }

    player->x_position = x_init;
    player->y_position = y_init;

    player->x_current = 0;

    player->life = INIT_LIFE;

    return player;
}

void flip_dir(PPLAYER player1, PPLAYER player2, int mov1, int mov2, int index1, int index2) {
    if (!player1->dir && player1->x_position > player2->x_position + player2->bitmap_position[mov2][index2].x1) player1->dir = true;
    else if (player1->dir && player1->x_position + player1->bitmap_position[mov1][index1].x1 < player2->x_position) player1->dir = false;
    if (!player2->dir && player2->x_position > player1->x_position + player1->bitmap_position[mov1][index1].x1) player2->dir = true;
    else if (player2->dir && player2->x_position + player2->bitmap_position[mov2][index2].x1 < player1->x_position) player2->dir = false;

    // player1->dir = (player1->x_position + player1->bitmap_position[mov1][index1].x1/2 < player2->x_position + player2->bitmap_position[mov2][index2].x1/2) ? false : true;
    // player2->dir = (player2->x_position + player2->bitmap_position[mov2][index2].x1/2 < player1->x_position + player1->bitmap_position[mov1][index1].x1/2) ? false : true;
    return;
}

unsigned char jump_collision(PPLAYER player, int max_y) {
    if (player->y_position >= max_y) return 1;
    return 0;
}


unsigned char collision(PPLAYER player1, PPLAYER player2, int *mov1, int *mov2, int *index1, int *index2) {
    float tam = FIGHTER_MULTIPLICATOR;
    if (player1->x_position < player2->x_position + player2->bitmap_position[*mov2][*index2].x1*tam && 
        player1->x_position + player1->bitmap_position[*mov1][*index1].x1*tam > player2->x_position &&
        player1->y_position - JUMP_COLLISION < player2->y_position + player2->bitmap_position[*mov2][*index2].y1*tam &&
        player1->y_position + player1->bitmap_position[*mov1][*index1].y1*tam > player2->y_position - JUMP_COLLISION) return 1;

    return 0;
}

unsigned char hit_collision(PPLAYER player1, PPLAYER player2, int mov1, int mov2, int index1, int index2) {
    float tam = FIGHTER_MULTIPLICATOR;
    if (player1->states.attack && index1 == player1->qtd_sprites[mov1]/2) {
        if (player1->x_position+(player1->hitbox[mov1-FIGHTER_ATTACK_POSITION_INIT]->x0*tam*(1-player1->dir))+(player1->hitbox[mov1-FIGHTER_ATTACK_POSITION_INIT]->x1*tam) > player2->hurtbox->x0 &&
            player1->x_position+(player1->hitbox[mov1-FIGHTER_ATTACK_POSITION_INIT]->x1*tam*(1-player1->dir)) < player2->hurtbox->x1 && 
            player1->y_position+(player1->hitbox[mov1-FIGHTER_ATTACK_POSITION_INIT]->y0*tam)+(player1->hitbox[mov1-FIGHTER_ATTACK_POSITION_INIT]->y1*tam) > player2->hurtbox->y0 &&
            player1->y_position+(player1->hitbox[mov1-FIGHTER_ATTACK_POSITION_INIT]->y0*tam) < player2->hurtbox->y1) return 1;
    } else if (player2->states.attack && index2 == player2->qtd_sprites[mov2]/2) {
        if (player2->x_position+(player2->hitbox[mov2-FIGHTER_ATTACK_POSITION_INIT]->x0*tam*(1-(player2->dir)))+(player2->hitbox[mov2-FIGHTER_ATTACK_POSITION_INIT]->x1*tam) > player1->hurtbox->x0 &&
            player2->x_position+(player2->hitbox[mov2-FIGHTER_ATTACK_POSITION_INIT]->x1*tam*(1-(player2->dir))) < player1->hurtbox->x1 && 
            player2->y_position+(player2->hitbox[mov2-FIGHTER_ATTACK_POSITION_INIT]->y0*tam)+(player2->hitbox[mov2-FIGHTER_ATTACK_POSITION_INIT]->y1*tam) > player1->hurtbox->y0 &&
            player2->y_position+(player2->hitbox[mov2-FIGHTER_ATTACK_POSITION_INIT]->y0*tam) < player1->hurtbox->y1) return 1;
    }
    return 0;
}


void jump(PPLAYER player) {
    if (player->states.jump && player->y_position > player->jump_info.jump_limit - JUMP_LIMIT) {
        player->jump_info.y_drop_speed -= player->jump_info.y_jump_speed;
        player->y_position += player->jump_info.y_drop_speed;
    } else if (player->states.drop) {
        player->states.jump = false;
        player->jump_info.y_drop_speed += GRAVIDADE;
        player->y_position += player->jump_info.y_drop_speed;
    } else {
        player->states.jump = false;
        player->jump_info.y_drop_speed = 0;
    }
    player->states.drop = true;
}


void player_move(PPLAYER player, int steps, unsigned char trajectory, unsigned short max_x, int mov, int index) {
    float tam = FIGHTER_MULTIPLICATOR;
    if (trajectory == 1) {
        if (((player->x_position + (player->bitmap_position[mov][index].x1*tam)) + (steps * PLAYER_STEP)) <= max_x)
            player->x_position += steps * PLAYER_STEP; // movimentacao para direita
    } else if (trajectory == 3) {
        if ((player->x_position*tam - steps * PLAYER_STEP) >= 0) 
            player->x_position -= steps * PLAYER_STEP; // movimentacao para esquerda
    } else if (trajectory == 2) {
        //erro esta aqui
        if (!player->dir) {
            if (((player->x_position + (player->bitmap_position[mov][index].x1*tam)) + (steps * PLAYER_STEP)) >= max_x) {
                player->x_position -= steps * (2*PLAYER_STEP);
            } else {
                player->x_position += steps * (2*PLAYER_STEP);
            }
        } else {
            if ((player->x_position - steps * PLAYER_STEP) <= 0) {
                player->x_position += steps * (2*PLAYER_STEP);
            } else {
                player->x_position -= steps * (2*PLAYER_STEP);
            }
        }
    }
}


void update_states(PPLAYER player, int *mov) {
    if (player->states.idle) {
        *mov = 0;
    } else if (player->states.crouching) {
        *mov = 3;
    } else if (player->states.walking) {
        *mov = 1;
    } else if (player->states.jump) {
        *mov = 2;
    } else if (player->states.attack) {
        if (player->actual_state == STATE_LOW_PUNCH) {
            *mov = 6;
        } else if (player->actual_state == STATE_MID_PUNCH) {
            *mov = 7;
        } else if (player->actual_state == STATE_HIGH_PUNCH) {
            *mov = 8;
        } else if (player->actual_state == STATE_LOW_KICK) {
            *mov = 9;
        } else if (player->actual_state == STATE_MID_KICK) {
            *mov = 10;
        } else if (player->actual_state == STATE_HIGH_KICK) {
            *mov = 11;
        }
    } else if (player->states.block) {
        *mov = 4;
    } else if (player->states.hit) {
        *mov = 5;
    }
    return;
}


void update_player(PBACKGROUND backgroud ,PPLAYER player1, PPLAYER player2, int *mov1, int *mov2, int *index1, int *index2) {
    
    if (player1->actual_state != STATE_WALKING && player1->actual_state != STATE_JUMPING && player1->actual_state != STATE_CROUCHING && !player1->states.attack && !player1->states.hit && player1->actual_state != STATE_BLOCKING) {
        player1->states.walking = false;
        player1->states.crouching = false;
        player1->states.jump = false;
        player1->states.idle = true;
        player1->actual_state = STATE_IDLE;
    } else if (player1->actual_state != STATE_CROUCHING && !player1->states.attack && !player1->states.hit && player1->actual_state != STATE_BLOCKING) {
        // estado andando ou pulando
        if (player1->actual_state == STATE_JUMPING) {
            jump(player1);
            flip_dir(player1, player2, *mov1, *mov2, *index1, *index2);
            if (collision(player1, player2, mov1, mov2, index1, index2)) player_move(player1, -1, 2, backgroud->screen_x_size, *mov1, *index1);
            if (jump_collision(player1, player1->jump_info.jump_limit)) {
                if (player1->control->right && player1->control->left) {
                    player1->actual_state = STATE_IDLE;
                    player1->states.idle = true;
                } else if (player1->control->right || player1->control->left) {
                    player1->actual_state = STATE_WALKING;
                    player1->states.walking = true;
                } else {
                    player1->actual_state = STATE_IDLE;
                    player1->states.idle = true;
                }
                player1->states.jump = false;
                player1->first_sprite_jumping = false;
                player1->jump_info.y_drop_speed = 0;
                *index1 = 0;
            }
        }
        if (player1->control->right) {
            player_move(player1, 1, 1, backgroud->screen_x_size, *mov1, *index1);
            if (collision(player1, player2, mov1, mov2, index1, index2)) {
                if ((player1->x_position + PLAYER_STEP) - player2->x_position < 0)
                    player_move(player1, -1, 1, backgroud->screen_x_size, *mov1, *index1);
            }
        }
        if (player1->control->left) {
            player_move(player1, 1, 3, backgroud->screen_x_size, *mov1, *index1);
            if (collision(player1, player2, mov1, mov2, index1, index2)) {
                if ((player1->x_position + PLAYER_STEP) - player2->x_position > 0)
                    player_move(player1, -1, 3, backgroud->screen_x_size, *mov1, *index1);
            }
        }
    }

    if (player2->actual_state != STATE_WALKING && player2->actual_state != STATE_JUMPING && player2->actual_state != STATE_CROUCHING && !player2->states.attack && !player2->states.hit && player2->actual_state != STATE_BLOCKING) {
        player2->states.walking = false;
        player2->states.crouching = false;
        player2->states.jump = false;
        player2->states.idle = true;
        player2->actual_state = STATE_IDLE;
    } else if (player2->actual_state != STATE_CROUCHING && !player2->states.attack && !player2->states.hit && player2->actual_state != STATE_BLOCKING) {
        // estado andando ou pulando
        if (player2->actual_state == STATE_JUMPING) {
            jump(player2);
            flip_dir(player1, player2, *mov1, *mov2, *index1, *index2);
            if (collision(player1, player2, mov1, mov2, index1, index2)) player_move(player2, -1, 2, backgroud->screen_x_size, *mov2, *index2);
            if (jump_collision(player2, player2->jump_info.jump_limit)) {
                if (player2->control->right && player2->control->left) {
                    player2->actual_state = STATE_IDLE;
                    player2->states.idle = true;
                } else if (player2->control->right || player2->control->left) {
                    player2->actual_state = STATE_WALKING;
                    player2->states.walking = true;
                } else {
                    player2->actual_state = STATE_IDLE;
                    player2->states.idle = true;
                }
                player2->states.jump = false;
                player2->first_sprite_jumping = false;
                player2->jump_info.y_drop_speed = 0;
                *index2 = 0;
            }
        }
        if (player2->control->right) {
            player_move(player2, 1, 1, backgroud->screen_x_size, *mov2, *index2);
            if (collision(player1, player2, mov1, mov2, index1, index2)) {
                if ((player2->x_position + PLAYER_STEP) - player1->x_position < 0)
                    player_move(player2, -1, 1, backgroud->screen_x_size, *mov2, *index2);
            }
        }
        if (player2->control->left) {
            player_move(player2, 1, 3, backgroud->screen_x_size, *mov2, *index2);
            if (collision(player1, player2, mov1, mov2, index1, index2)) {
                if ((player2->x_position + PLAYER_STEP) - player1->x_position > 0)
                    player_move(player2, -1, 3, backgroud->screen_x_size, *mov2, *index2);
            }
        }
    }
    update_states(player1, mov1);
    update_states(player2, mov2);
    return; 
}

PPLAYER fighter_init
(
    PBACKGROUND background, int max_sprites, int qtd_sprites,
    float init_x, float init_y, float fighter_x, float fighter_y, bool direction
)
{
    PPLAYER player;
    if (!direction) player = player_create(max_sprites, qtd_sprites, init_x, init_y - fighter_y, direction);
    else player = player_create(max_sprites, qtd_sprites, background->screen_x_size - init_x - (fighter_x*FIGHTER_MULTIPLICATOR),
                                init_y - fighter_y, direction);
    return player;
}



PPLAYER player_init(PBACKGROUND background, int x, bool direction) {
    PPLAYER p;
    float tam = FIGHTER_MULTIPLICATOR;
    // aqui arrumar 
    switch (x) {
    case 1:
        // BALROG
        p = fighter_init(background, BALROG_QTD_MAX_SPRITES, BALROG_QTD_SPRITES, 
                    INIT_POSITION_X, INIT_POSITION_Y, BALROG_INIT_TAM_X, BALROG_INIT_TAM_Y*tam, direction);
        if (p == NULL) return NULL;
        break;
    case 2:
        // CHUNLI
        p = fighter_init(background, CHUNLI_QTD_MAX_SPRITES, CHUNLI_QTD_SPRITES, 
                    INIT_POSITION_X, INIT_POSITION_Y, CHUNLI_INIT_TAM_X, CHUNLI_INIT_TAM_Y*tam, direction);
        if (p == NULL) return NULL;
        break;
    case 3:
        // FEILONG
        p = fighter_init(background, FEILONG_QTD_MAX_SPRITES, FEILONG_QTD_SPRITES, 
                    INIT_POSITION_X, INIT_POSITION_Y, FEILONG_INIT_TAM_X, FEILONG_INIT_TAM_Y*tam, direction);
        if (p == NULL) return NULL;
        break;
    case 4:
        // KEN
        p = fighter_init(background, KEN_QTD_MAX_SPRITES, KEN_QTD_SPRITES, 
                    INIT_POSITION_X, INIT_POSITION_Y, KEN_INIT_TAM_X, KEN_INIT_TAM_Y*tam, direction);
        if (p == NULL) return NULL;
        break;
    case 5:
        // RYU
        p = fighter_init(background, RYU_QTD_MAX_SPRITES, RYU_QTD_SPRITES, 
                    INIT_POSITION_X, INIT_POSITION_Y, RYU_INIT_TAM_X, RYU_INIT_TAM_Y*tam, direction);
        if (p == NULL) return NULL;
        break;
    default:
        return NULL;
    }
    return p;
}



void free_player(PPLAYER player) {
    if (!player) return;

    if (player->bitmap_position != NULL) {
        for (int i = 0; i < player->lin_sprites; i++)
            if (player->bitmap_position[i] != NULL) free(player->bitmap_position[i]);
        free(player->bitmap_position);
    }

    if (player->control) joystick_destroy(player->control);
    free(player);
}