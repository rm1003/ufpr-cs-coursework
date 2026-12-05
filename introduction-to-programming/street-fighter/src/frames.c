#include "../header/frames.h"

void frame_for_jumping(PPLAYER player, int *mov, int *index, int *frame_atual) {
    int qtd_sprites = player->qtd_sprites[*mov] - 1;
    int eh_par;
    
    *frame_atual += 1;

    eh_par = (qtd_sprites%2 == 0) ? 1 : 0;
    if (*frame_atual == 1 && !player->first_sprite_jumping) {
        player->first_sprite_jumping = true;
        *index = 1;
    }
    if (eh_par) {
        if (*frame_atual % (JUMP_FRAME/(qtd_sprites/2)) == 0 && player->first_sprite_jumping) {
            (*index)++;
        }
    } else {
        if ((*frame_atual % (JUMP_FRAME/((qtd_sprites/2) + 1)) == 0) && player->first_sprite_jumping) {
            (*index)++;
        }
    }
    return;
}

void frame_for_crouching(PPLAYER player, int *mov, int *index, int *frame_atual) {
    *frame_atual += 1;
    if (!player->first_sprite_crouching && *frame_atual >= CROUCH_FRAME) {
        player->first_sprite_crouching = true;
        *index = 1;
    }
    *frame_atual %= FRAMES;
    if (player->actual_state == STATE_CROUCHING) {
        player->y_position = INIT_POSITION_Y - (player->bitmap_position[*mov][*index].y1*FIGHTER_MULTIPLICATOR);
    }
    return;
}

void frame_update(PPLAYER player, int qtd_sprites, int *frame_atual, int frame_max, int *indice, int movimentation) {
    int frames_per_sprite = frame_max / qtd_sprites;
    *frame_atual += 1;
    if (*frame_atual >= frame_max) {
        *frame_atual = 1;
        *indice = 0;
    }
    if (*indice == 0) {
        player->y_position = INIT_POSITION_Y - (player->bitmap_position[movimentation][*indice].y1*FIGHTER_MULTIPLICATOR);
    }
    if (*frame_atual % (frames_per_sprite) == 0) {
        if (*indice + 1 < qtd_sprites) {
            (*indice)++;
            player->y_position = INIT_POSITION_Y - (player->bitmap_position[movimentation][*indice].y1*FIGHTER_MULTIPLICATOR);
        }
    }
    return;
}

void pos_attack_state(PPLAYER player, int *frames, int *index) {
    if (player->control->right && player->control->left) {
        player->actual_state = STATE_IDLE;
        player->states.attack = false;
        player->states.idle = true;
    } else if (player->control->right || player->control->left) {
        player->actual_state = STATE_WALKING;
        player->states.attack = false;
        player->states.walking = true;
    } else {
        player->actual_state = STATE_IDLE;
        player->states.attack = false;
        player->states.idle = true;
    }
    *frames = 0;
    *index = 0;
}

void position_check(PPLAYER player, int indice, int mov) {
    float tam = FIGHTER_MULTIPLICATOR;
    if (player->dir) player->x_position = player->x_current - player->bitmap_position[mov][indice].x1*tam;
}

void attacks_frames(PPLAYER player, int *frame_atual, int *indice, int mov, int frames, int framesD) {
    float tam = FIGHTER_MULTIPLICATOR;
    int index_hitbox = mov - FIGHTER_ATTACK_POSITION_INIT;
    if (*frame_atual == 0 && *indice == 0) {position_check(player, *indice, mov);}
    (*frame_atual)++;
    if (*frame_atual % frames == 0) {
        pos_attack_state(player, frame_atual, indice);
        player->x_position = player->x_current - player->bitmap_position[STATE_IDLE][0].x1*tam;
        return;
    }

    if (*frame_atual % framesD == 0) {
        if (*indice + 1 < player->qtd_sprites[mov]) {
            (*indice)++;
            player->y_position = INIT_POSITION_Y - (player->bitmap_position[mov][*indice].y1*tam);
            position_check(player, *indice, mov);
            if (*indice == player->qtd_sprites[mov]/2) {
                if (!player->dir) box_update(player->hurtbox, player->x_position, player->bitmap_position[mov][*indice].x1*tam - player->hitbox[index_hitbox]->x1*tam, player->y_position, player->bitmap_position[mov][*indice].y1*tam);
                else box_update(player->hurtbox, player->x_position + player->hitbox[index_hitbox]->x1*tam, player->bitmap_position[mov][*indice].x1*tam - player->hitbox[index_hitbox]->x1*tam, player->y_position, player->bitmap_position[mov][*indice].y1*tam);
            } else {
                box_update(player->hurtbox, player->x_position, player->bitmap_position[mov][*indice].x1*tam, player->y_position, player->bitmap_position[mov][*indice].y1*tam);
            }
        }
    }

    return;
}

void hit_frames(PPLAYER player, int *frame_atual, int *indice, int mov, int penalty) {
    float tam = FIGHTER_MULTIPLICATOR;
    (*frame_atual)++;
    if (*frame_atual % penalty == 0) {
        if (player->control->down) {
            player->actual_state = STATE_CROUCHING;
            player->states.hit = false;
            player->states.crouching = true;
            player->y_position = INIT_POSITION_Y - (player->bitmap_position[3][0].y1*tam);
        } else {
            player->actual_state = STATE_IDLE;
            player->states.hit = false;
            player->states.idle = true;
            player->y_position = INIT_POSITION_Y - (player->bitmap_position[0][0].y1*tam);
        }
        return;
    }
    if (player->control->down) {
        *indice = 1;
    } else {
        *indice = 0;
    }
    player->y_position = INIT_POSITION_Y - (player->bitmap_position[mov][*indice].y1*tam);
    return;
}

void block_frames(PPLAYER player, int *indice, int mov) {
    float tam = FIGHTER_MULTIPLICATOR;
    if (player->control->down) {
        *indice = 1;
    } else {
        *indice = 0;
    }
    player->y_position = INIT_POSITION_Y - (player->bitmap_position[mov][*indice].y1*tam);
    return;
}

void frame_state(PPLAYER player, int *mov, int *index, int *frame_atual, int frame_max) {
    float tam = FIGHTER_MULTIPLICATOR;
    if (player->actual_state == STATE_BLOCKING) {
        block_frames(player, index, *mov);
        return;
    }

    if (player->states.hit) {
        if (player->actual_state == STATE_HIT && player->actual_hitbox == HITBOX_LOW) {
            hit_frames(player, frame_atual, index, *mov, HIT_LOW_FRAMES);
        } else if (player->actual_state == STATE_HIT && player->actual_hitbox == HITBOX_MID) {
            hit_frames(player, frame_atual, index, *mov, HIT_MID_FRAMES);
        } else if (player->actual_state == STATE_HIT && player->actual_hitbox == HITBOX_HIGH) {
            hit_frames(player, frame_atual, index, *mov, HIT_HIGH_FRAMES);
        }
        return;
    }

    if (player->states.attack) {
        if (player->actual_state == STATE_LOW_PUNCH) {
            attacks_frames(player, frame_atual, index, *mov, LOW_PUNCH_FRAMES, LOW_PUNCH_FRAMES_D3);
        } else if (player->actual_state == STATE_MID_PUNCH) {
            attacks_frames(player, frame_atual, index, *mov, MID_PUNCH_FRAMES, MID_PUNCH_FRAMES_D3);
        } else if (player->actual_state == STATE_HIGH_PUNCH) {
            attacks_frames(player, frame_atual, index, *mov, HIGH_PUNCH_FRAMES, HIGH_PUNCH_FRAMES_D3);
        } else if (player->actual_state == STATE_LOW_KICK) {
            attacks_frames(player, frame_atual, index, *mov, LOW_KICK_FRAMES, LOW_KICK_FRAMES_D3);
        } else if (player->actual_state == STATE_MID_KICK) {
            attacks_frames(player, frame_atual, index, *mov, MID_KICK_FRAMES, MID_KICK_FRAMES_D3);
        } else if (player->actual_state == STATE_HIGH_KICK) {
            attacks_frames(player, frame_atual, index, *mov, HIGH_KICK_FRAMES, HIGH_KICK_FRAMES_D3);
        }
        return;
    }

    if (player->actual_state != STATE_CROUCHING && player->actual_state != STATE_JUMPING) {
        frame_update(player, player->qtd_sprites[*mov], frame_atual, frame_max, index, *mov);
    } else if (player->actual_state == STATE_CROUCHING) {
        frame_for_crouching(player, mov, index, frame_atual);
    } else if (player->actual_state == STATE_JUMPING) {
        frame_for_jumping(player, mov, index, frame_atual);
    }
    box_update(player->hurtbox, player->x_position, player->bitmap_position[*mov][*index].x1*tam, player->y_position, player->bitmap_position[*mov][*index].y1*tam);
    return;
}
