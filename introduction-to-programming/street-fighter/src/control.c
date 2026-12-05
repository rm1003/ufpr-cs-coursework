#include "../header/control.h"

void flush_states(PPLAYER player) {
    player->states.idle = false;
    player->states.walking = false;
    player->states.crouching = false;
    player->states.jump = false;
    player->states.attack = false;
    player->states.block = false;
    player->states.hit = false;
    return;
}

void jump_control(PPLAYER player, int *frames, int *index) {
    if (player->control->up && (player->actual_state == STATE_WALKING || player->actual_state == STATE_IDLE) && player->actual_state != STATE_JUMPING && player->actual_state != STATE_HIT) {
        player->actual_state = STATE_JUMPING;
        flush_states(player);
        player->states.jump = true;
        player->jump_info.y_drop_speed = 0;
        player->jump_info.jump_limit = player->y_position;
        *index = 0;
        *frames = 0;
    }
    return;
}

void down_control(PPLAYER player, int *frames, int *index) {
    if (player->control->down && (player->actual_state == STATE_IDLE || player->actual_state == STATE_WALKING) && player->actual_state != STATE_JUMPING && player->actual_state != STATE_HIT) {
        player->actual_state = STATE_CROUCHING;
        flush_states(player);
        player->states.crouching = true;
        *index = 0;
        *frames = 0;
    } else if (!player->control->down && player->actual_state != STATE_JUMPING && player->actual_state != STATE_HIT) {
        if (player->control->right && player->control->left) {
            player->actual_state = STATE_IDLE;
            flush_states(player);
            player->states.idle = true;
        } else if (player->control->right || player->control->left) {
            player->actual_state = STATE_WALKING;
            flush_states(player);
            player->states.walking = true;
        } else {
            player->actual_state = STATE_IDLE;
            flush_states(player);
            player->states.idle = true;
        }
        player->first_sprite_crouching = false;
        *index = 0;
        *frames = 0;
    }
}

void move_left_control(PPLAYER player, int *frames, int *index) {
    if (player->control->left && player->actual_state != STATE_JUMPING && player->actual_state != STATE_CROUCHING && player->actual_state != STATE_HIT && player->actual_state != STATE_BLOCKING) {
        if (player->control->right) {
            player->actual_state = STATE_IDLE;
            flush_states(player);
            player->states.idle = true;
        } else {
            player->actual_state = STATE_WALKING;
            flush_states(player);
            player->states.walking = true;
        }
        *index = 0;
        *frames = 0;
    } else if (!player->control->left && player->actual_state != STATE_JUMPING && player->actual_state != STATE_CROUCHING && player->actual_state != STATE_HIT && player->actual_state != STATE_BLOCKING) {
        if (player->control->right) {
            player->actual_state = STATE_WALKING;
            flush_states(player);
            player->states.walking = true;
        } else {
            player->actual_state = STATE_IDLE;
            flush_states(player);
            player->states.idle = true;
        }
        *index = 0;
        *frames = 0;
    }
}

void move_right_control(PPLAYER player, int *frames, int *index) {
    if (player->control->right && player->actual_state != STATE_JUMPING && player->actual_state != STATE_CROUCHING && player->actual_state != STATE_HIT && player->actual_state != STATE_BLOCKING) {
        if (player->control->left) {
            player->actual_state = STATE_IDLE;
            flush_states(player);
            player->states.idle = true;
        } else {
            player->actual_state = STATE_WALKING;
            flush_states(player);
            player->states.walking = true;
        }
        *index = 0;
        *frames = 0;
    } else if (!player->control->right && player->actual_state != STATE_JUMPING && player->actual_state != STATE_CROUCHING && player->actual_state != STATE_HIT && player->actual_state != STATE_BLOCKING) {
        if (player->control->left) {
            player->actual_state = STATE_WALKING;
            flush_states(player);
            player->states.walking = true;
        } else {
            player->actual_state = STATE_IDLE;
            flush_states(player);
            player->states.idle = true;
        }
        *index = 0;
        *frames = 0;
    }
}

char attack_status(PPLAYER player, int frames) {
    if (player->states.attack) {
        if (player->actual_state == STATE_LOW_PUNCH && frames <= LOW_PUNCH_FRAMES_D3*2) {
            return 0;
        } else if (player->actual_state == STATE_MID_PUNCH && frames <= MID_PUNCH_FRAMES_D3*2) {
            return 0;
        } else if (player->actual_state == STATE_HIGH_PUNCH && frames <= HIGH_PUNCH_FRAMES_D3*2) {
            return 0;
        } else if (player->actual_state == STATE_LOW_KICK && frames <= LOW_KICK_FRAMES_D3*2) {
            return 0;
        } else if (player->actual_state == STATE_MID_KICK && frames <= MID_KICK_FRAMES_D3*2) {
            return 0;
        } else if (player->actual_state == STATE_HIGH_KICK && frames <= HIGH_KICK_FRAMES_D3*2) {
            return 0;
        } else if (player->actual_state == STATE_HIT && player->actual_hitbox == HITBOX_LOW && frames <= HIT_LOW_FRAMES) {
            return 0;
        } else if (player->actual_state == STATE_HIT && player->actual_hitbox == HITBOX_MID && frames <= HIT_MID_FRAMES) {
            return 0;
        } else if (player->actual_state == STATE_HIT && player->actual_hitbox == HITBOX_HIGH && frames <= HIT_HIGH_FRAMES) {
            return 0;
        }
    }
    return 1;
}

void control(PPLAYER player1, PPLAYER player2, int keycode, int *frames1, int *frames2, int *mov1, int *mov2, int *index1, int *index2) {
    if (keycode == KEY_W) {
        joystick_up(player1->control);
        if (!attack_status(player1, *frames1)) return;
        jump_control(player1, frames1, index1);
    } else if (keycode == KEY_S) {
        joystick_down(player1->control);
        if (!attack_status(player1, *frames1)) return;
        down_control(player1, frames1, index1);
    } else if (keycode == KEY_A) {
        joystick_left(player1->control);
        if (!attack_status(player1, *frames1)) return;
        move_left_control(player1, frames1, index1);
    } else if (keycode == KEY_D) {
        joystick_right(player1->control);
        if (!attack_status(player1, *frames1)) return;
        move_right_control(player1, frames1, index1);
    } else if (keycode == KEY_UP) {
        joystick_up(player2->control);
        if (!attack_status(player2, *frames2)) return;
        jump_control(player2, frames2, index2);
    } else if (keycode == KEY_DOWN) {
        joystick_down(player2->control);
        if (!attack_status(player2, *frames2)) return;
        down_control(player2, frames2, index2);
    } else if (keycode == KEY_LEFT) {
        joystick_left(player2->control);
        if (!attack_status(player2, *frames2)) return;
        move_left_control(player2, frames2, index2);
    } else if (keycode == KEY_RIGHT) {
        joystick_right(player2->control);
        if (!attack_status(player2, *frames2)) return;
        move_right_control(player2, frames2, index2);
    }
    update_states(player1, mov1);
    update_states(player2, mov2);
    return;
}

void low_punch_control(PPLAYER player, int *frames, int *index) {
    if (player->control->l_punch && (player->actual_state == STATE_IDLE || player->actual_state == STATE_WALKING) && 
        player->actual_state != STATE_CROUCHING && player->actual_state != STATE_JUMPING && !player->states.attack && !player->states.hit) {
        player->x_current = player->x_position + player->bitmap_position[STATE_IDLE][0].x1*FIGHTER_MULTIPLICATOR;
        player->actual_state = STATE_LOW_PUNCH;
        flush_states(player);
        player->states.attack = true;
        *index = 0;
        *frames = 0;
    }
    return;
}

void mid_punch_control(PPLAYER player, int *frames, int *index) {
    if (player->control->m_punch && (player->actual_state == STATE_IDLE || player->actual_state == STATE_WALKING) &&
        player->actual_state != STATE_CROUCHING && player->actual_state != STATE_JUMPING && !player->states.attack && !player->states.hit) {
        player->x_current = player->x_position + player->bitmap_position[STATE_IDLE][0].x1*FIGHTER_MULTIPLICATOR;
        player->actual_state = STATE_MID_PUNCH;
        flush_states(player);
        player->states.attack = true;
        *index = 0;
        *frames = 0;
    }
    return;
}

void high_punch_control(PPLAYER player, int *frames, int *index) {
    if (player->control->h_punch && (player->actual_state == STATE_IDLE || player->actual_state == STATE_WALKING) && 
        player->actual_state != STATE_CROUCHING && player->actual_state != STATE_JUMPING && !player->states.attack && !player->states.hit) {
        player->x_current = player->x_position + player->bitmap_position[STATE_IDLE][0].x1*FIGHTER_MULTIPLICATOR;
        player->actual_state = STATE_HIGH_PUNCH;
        flush_states(player);
        player->states.attack = true;
        *index = 0;
        *frames = 0;
    }
    return;
}

void low_kick_control(PPLAYER player, int *frames, int *index) {
    if (player->control->l_kick && (player->actual_state == STATE_IDLE || player->actual_state == STATE_WALKING) && 
        player->actual_state != STATE_CROUCHING && player->actual_state != STATE_JUMPING && !player->states.attack && !player->states.hit) {
        player->x_current = player->x_position + player->bitmap_position[STATE_IDLE][0].x1*FIGHTER_MULTIPLICATOR;
        player->actual_state = STATE_LOW_KICK;
        flush_states(player);
        player->states.attack = true;
        *index = 0;
        *frames = 0;
    }
}

void mid_kick_control(PPLAYER player, int *frames, int *index) {
    if (player->control->m_kick && (player->actual_state == STATE_IDLE || player->actual_state == STATE_WALKING) && 
        player->actual_state != STATE_CROUCHING && player->actual_state != STATE_JUMPING && !player->states.attack && !player->states.hit) {
        player->x_current = player->x_position + player->bitmap_position[STATE_IDLE][0].x1*FIGHTER_MULTIPLICATOR;
        player->actual_state = STATE_MID_KICK;
        flush_states(player);
        player->states.attack = true;
        *index = 0;
        *frames = 0;
    }
}

void high_kick_control(PPLAYER player, int *frames, int *index) {
    if (player->control->h_kick && (player->actual_state == STATE_IDLE || player->actual_state == STATE_WALKING) && 
        player->actual_state != STATE_CROUCHING && player->actual_state != STATE_JUMPING && !player->states.attack && !player->states.hit) {
        player->x_current = player->x_position + player->bitmap_position[STATE_IDLE][0].x1*FIGHTER_MULTIPLICATOR;
        player->actual_state = STATE_HIGH_KICK;
        flush_states(player);
        player->states.attack = true;
        *index = 0;
        *frames = 0;
    }
}

void fight_control(PPLAYER player1, PPLAYER player2, int keycode, int *frames1, int *frames2, int *mov1, int *mov2, int *index1, int *index2) {
    switch (keycode)
    {
    case KEY_U:
        joystick_l_kick(player1->control);
        low_kick_control(player1, frames1, index1);
        update_states(player1, mov1);
        break;
    case KEY_I:
        joystick_m_kick(player1->control);
        mid_kick_control(player1, frames1, index1);
        update_states(player1, mov1);
        break;
    case KEY_O:
        joystick_h_kick(player1->control);
        high_kick_control(player1, frames1, index1);
        update_states(player1, mov1);
        break;
    case KEY_J:
        joystick_l_punch(player1->control);
        low_punch_control(player1, frames1, index1);
        update_states(player1, mov1);
        break;
    case KEY_K:
        joystick_m_punch(player1->control);
        mid_punch_control(player1, frames1, index1);
        update_states(player1, mov1);
        break;
    case KEY_L:
        joystick_h_punch(player1->control);
        high_punch_control(player1, frames1, index1);
        update_states(player1, mov1);
        break;
    case KEY_7_PAD:
        joystick_l_kick(player2->control);
        low_kick_control(player2, frames2, index2);
        update_states(player2, mov2);
        break;
    case KEY_8_PAD:
        joystick_m_kick(player2->control);
        mid_kick_control(player2, frames2, index2);
        update_states(player2, mov2);
        break;
    case KEY_9_PAD:
        joystick_h_kick(player2->control);
        high_kick_control(player2, frames2, index2);
        update_states(player2, mov2);
        break;
    case KEY_4_PAD:
        joystick_l_punch(player2->control);
        low_punch_control(player2, frames2, index2);
        update_states(player2, mov2);
        break;
    case KEY_5_PAD:
        joystick_m_punch(player2->control);
        mid_punch_control(player2, frames2, index2);
        update_states(player2, mov2);
        break;
    case KEY_6_PAD:
        joystick_h_punch(player2->control);
        high_punch_control(player2, frames2, index2);
        update_states(player2, mov2);
        break;
    default:
        break;
    }
}

void hit_control(PPLAYER player1, PPLAYER player2, int *mov1, int *mov2, int indice_p1, int indice_p2, int *frame_atual_p1, int *frame_atual_p2) {

    if (player1->states.attack && !player2->states.hit && !player1->states.hit) {
        if (hit_collision(player1, player2, *mov1, *mov2, indice_p1, indice_p2)) {
            if (player1->dir && !player2->dir && (player2->states.walking || player2->states.crouching) && player2->control->left && 
                player1->actual_state != STATE_HIGH_PUNCH && player1->actual_state != STATE_HIGH_KICK && player2->actual_state != STATE_JUMPING) {
                flush_states(player2);
                player2->states.block = true;
                player2->actual_state = STATE_BLOCKING;
                *frame_atual_p2 = 0;
                update_states(player2, mov2);
            } else if (!player1->dir && player2->dir && (player2->states.walking || player2->states.crouching) && player2->control->right && 
                        (player1->actual_state != STATE_HIGH_PUNCH && player1->actual_state != STATE_HIGH_KICK) && player2->actual_state != STATE_JUMPING) {
                flush_states(player2);
                player2->states.block = true;
                player2->actual_state = STATE_BLOCKING;
                *frame_atual_p2 = 0;
                update_states(player2, mov2);
            } else if (player2->actual_state != STATE_BLOCKING) {
                if (player1->actual_state == STATE_LOW_PUNCH || player1->actual_state == STATE_LOW_KICK) {
                    player2->actual_hitbox = HITBOX_LOW;
                    player2->life -= LOW_DAMAGE;
                } else if (player1->actual_state == STATE_MID_PUNCH || player1->actual_state == STATE_MID_KICK) {
                    player2->actual_hitbox = HITBOX_MID;
                    player2->life -= MID_DAMAGE;
                } else if (player1->actual_state == STATE_HIGH_PUNCH || player1->actual_state == STATE_HIGH_KICK) {
                    player2->actual_hitbox = HITBOX_HIGH;
                    player2->life -= HIGH_DAMAGE;
                }
                if (player2->states.attack) player2->x_position = player2->x_current - player2->bitmap_position[STATE_IDLE][0].x1*FIGHTER_MULTIPLICATOR;

                flush_states(player2);
                player2->states.hit = true;
                player2->actual_state = STATE_HIT;
                *frame_atual_p2 = 0;
                update_states(player2, mov2);
            }
        } else if (!player2->states.hit && player2->actual_state != STATE_HIT) {
            if (player2->states.block) {
                if (!player2->control->down) {
                    flush_states(player2);
                    player2->actual_state = STATE_IDLE;
                    player2->states.idle = true;
                    *frame_atual_p2 = 0;
                } else {
                    flush_states(player2);
                    player2->actual_state = STATE_CROUCHING;
                    player2->states.crouching = true;
                    *frame_atual_p2 = 0;
                }
                player2->states.block = false;
            }
            update_states(player2, mov2);
        }
    }

    if (player2->states.attack && !player1->states.hit && !player2->states.hit) {
        if (hit_collision(player1, player2, *mov1, *mov2, indice_p1, indice_p2)) {
            if (player2->dir && !player1->dir && (player1->states.walking || player1->states.crouching) && player1->control->left && 
                (player2->actual_state != STATE_HIGH_PUNCH && player2->actual_state != STATE_HIGH_KICK) && player1->actual_state != STATE_JUMPING) {
                flush_states(player1);
                player1->states.block = true;
                player1->actual_state = STATE_BLOCKING;
                *frame_atual_p1 = 0;
                update_states(player1, mov1);
            } else if (!player2->dir && player1->dir && (player1->states.walking || player1->states.crouching) && player1->control->right && 
                        (player2->actual_state != STATE_HIGH_PUNCH && player2->actual_state != STATE_HIGH_KICK) && player1->actual_state != STATE_JUMPING) {
                flush_states(player1);
                player1->states.block = true;
                player1->actual_state = STATE_BLOCKING;
                *frame_atual_p1 = 0;
                update_states(player1, mov1);
            } else if (player1->actual_state != STATE_BLOCKING) {
                if (player2->actual_state == STATE_LOW_PUNCH || player2->actual_state == STATE_LOW_KICK) {
                    player1->actual_hitbox = HITBOX_LOW;
                    player1->life -= LOW_DAMAGE;
                } else if (player2->actual_state == STATE_MID_PUNCH || player2->actual_state == STATE_MID_KICK) {
                    player1->actual_hitbox = HITBOX_MID;
                    player1->life -= MID_DAMAGE;
                } else if (player2->actual_state == STATE_HIGH_PUNCH || player2->actual_state == STATE_HIGH_KICK) {
                    player1->actual_hitbox = HITBOX_HIGH;
                    player1->life -= HIGH_DAMAGE;
                }
                if (player1->states.attack) player1->x_position = player1->x_current - player1->bitmap_position[STATE_IDLE][0].x1*FIGHTER_MULTIPLICATOR;

                flush_states(player1);
                player1->states.hit = true;
                player1->actual_state = STATE_HIT;
                *frame_atual_p1 = 0;
                update_states(player1, mov1);
            }
        }
    } else if (!player1->states.hit && player1->actual_state != STATE_HIT) {
        if (player1->states.block) {
            if (!player1->control->down) {
                flush_states(player1);
                player1->actual_state = STATE_IDLE;
                player1->states.idle = true;
                *frame_atual_p1 = 0;
            } else {
                flush_states(player1);
                player1->actual_state = STATE_CROUCHING;
                player1->states.crouching = true;
                *frame_atual_p1 = 0;
            }
            player1->states.block = false;
        }
        update_states(player1, mov1);
    }
    return;
}
