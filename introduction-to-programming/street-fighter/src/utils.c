#include "../header/utils.h"

// Aqui aparece a tela
void fade_in(ALLEGRO_DISPLAY *display, ALLEGRO_BITMAP *bitmap, float speed) {
    for (float alpha = 0; alpha <= 1.0; alpha += speed) {
        al_draw_scaled_bitmap(  bitmap, 0, 0, al_get_bitmap_width(bitmap), 
                                al_get_bitmap_height(bitmap), 0, 0, al_get_display_width(display), 
                                al_get_display_height(display), 0);
        al_draw_filled_rectangle(0, 0, al_get_display_width(display), al_get_display_height(display), al_map_rgba_f(0, 0, 0, 1 - alpha));
        al_flip_display();
        al_rest(FADE);
    }
}


// Aqui desaparece a tela
void fade_out(ALLEGRO_DISPLAY *display, ALLEGRO_BITMAP *bitmap, float speed) {
    for (float alpha = 1.0; alpha >= 0; alpha -= speed) {
        al_draw_scaled_bitmap(  bitmap, 0, 0, al_get_bitmap_width(bitmap), 
                                al_get_bitmap_height(bitmap), 0, 0, al_get_display_width(display),
                                al_get_display_height(display), 0);
        al_draw_filled_rectangle(0, 0, al_get_display_width(display), al_get_display_height(display), al_map_rgba_f(0, 0, 0, 1 - alpha));
        al_flip_display();
        al_rest(FADE);
    }
}



int position_update(int x, int op) {
    // 0 = cima -+- 1 = direita -+- 2 = baixo -+- 3 = esquerda
    if (op == 0) return ((x % 2 == 0) ? x : x - 1);
    if (op == 1) return ((x == 4 || x == 5) ? x : x + 2);
    if (op == 2) return ((x % 2 != 0) ? x : x + 1);
    if (op == 3) return ((x == 0 || x == 1) ? x : x - 2);
    return ERROR;
}



float rectangle_position_update(float value, int op, float scale, bool full_screen, float destination, float distance) {
    // 0 = cima -+- 1 = direita -+- 2 = baixo -+- 3 = esquerda
    if (op == 0) {
        if (!full_screen) return ((value == destination) ? value : value - distance);
        else return ((value == (destination * scale)) ? value : value - (distance * scale));
    }
    if (op == 1) {
        if (!full_screen) return ((value == destination + (2 * distance)) ? value : value + distance);
        else return ((value == ((destination * scale) + (2 * (distance * scale)))) ? value : value + (distance * scale));
    }
    if (op == 2) {
        if (!full_screen) return ((value == destination + distance) ? value : value + distance);
        else return ((value == ((destination * scale) + (distance * scale))) ? value : value + (distance * scale));
    }
    if (op == 3) {
        if (!full_screen) return ((value == destination) ? value : value - distance);
        else return ((value == (destination * scale)) ? value : value - (distance * scale));
    }
    return ERROR;
}



void rectangle_info_update
(
    float *x0, float *x1, float *x0_full, float *x1_full, 
    float scale, float screen_size, float destination, float distance, int op
)
{
    *x0 = rectangle_position_update(*x0, op, scale, false, destination, distance);
    *x1 = *x0 + screen_size;
    *x0_full = rectangle_position_update(*x0_full, op, scale, true, destination, distance);
    *x1_full = *x0_full + (screen_size * scale);
    return;
}



void init_rectangle
(
    float *x0, float *x1, float *y0, float *y1, float *x0_full, 
    float *x1_full, float *y0_full, float *y1_full, float scale, 
    float x_init, float x_tam, float y_init, float y_tam
) 
{
    *x0 = x_init;
    *x1 = x_init + x_tam;
    *y0 = y_init;
    *y1 = y_init + y_tam;
    *x0_full = x_init * scale;
    *x1_full = (x_init + x_tam) * scale;
    *y0_full = y_init * scale;
    *y1_full = (y_init + y_tam) * scale;
}


void update_infos(PRECTANGLE_INFO info, float scale, float tam, float destination, float distance, int op, int *position) {
    switch (op) {
    case 0:
        *position = position_update(*position, 0);
        rectangle_info_update(&info->rec_y0, &info->rec_y1, &info->rec_y0_full, &info->rec_y1_full, scale, tam, destination, distance, 0);
        break;
    case 1:
        *position = position_update(*position, 1);
        rectangle_info_update(&info->rec_x0, &info->rec_x1, &info->rec_x0_full, &info->rec_x1_full, scale, tam, destination, distance, 1);
        break;
    case 2:
        *position = position_update(*position, 2);
        rectangle_info_update(&info->rec_y0, &info->rec_y1, &info->rec_y0_full, &info->rec_y1_full, scale, tam, destination, distance, 2);
        break;
    case 3:
        *position = position_update(*position, 3);
        rectangle_info_update(&info->rec_x0, &info->rec_x1, &info->rec_x0_full, &info->rec_x1_full, scale, tam, destination, distance, 3);
        break;
    default:
        break;
    }
    return;
}

void draw_scaled_bitmaps(ALLEGRO_BITMAP *bitmap, float x0, float y0, float x1, float y1) {
    al_draw_scaled_bitmap(bitmap, 0, 0, al_get_bitmap_width(bitmap), al_get_bitmap_height(bitmap), x0, y0, x1, y1, 0);
    return;
}


PRECTANGLE_INFO init_rectangle_info(PGAME game, float x_destination, float x_tam, float y_destination, float y_tam) {
    PRECTANGLE_INFO info = (PRECTANGLE_INFO) malloc(sizeof(RECTANGLE_INFO));
    if (!info) {
        return NULL;
    }
    init_rectangle( &info->rec_x0, &info->rec_x1, &info->rec_y0, &info->rec_y1, &info->rec_x0_full,
                    &info->rec_x1_full, &info->rec_y0_full, &info->rec_y1_full, game->background->scale_full_screen, 
                    x_destination, x_tam, y_destination, y_tam);
    return info;
}


ALLEGRO_BITMAP *capture_screen() {
    ALLEGRO_BITMAP *backbuffer = al_get_backbuffer(al_get_current_display());
    ALLEGRO_BITMAP *screenshot = al_clone_bitmap(backbuffer);
    return screenshot;
}

void fighter_bitmap_position_init(PPLAYER player, int id) {
    switch (id)
    {
    case 1:
        Balrog_positions(player);
        Balrog_hitbox(player);
        player->qtd_sprites[IDLE_BALROG] = IDLE_BALROG_SPRITES;
        player->qtd_sprites[WALK_BALROG] = WALK_BALROG_SPRITES;
        player->qtd_sprites[JUMP_BALROG] = JUMP_BALROG_SPRITES;
        player->qtd_sprites[CROUCH_BALROG] = CROUCH_BALROG_SPRITES;
        player->qtd_sprites[BLOCK_BALROG] = BLOCK_BALROG_SPRITES;
        player->qtd_sprites[HIT_BALROG] = HIT_BALROG_SPRITES;
        player->qtd_sprites[PUNCH_LOW_BALROG] = PUNCH_LOW_BALROG_SPRITES;
        player->qtd_sprites[PUNCH_MID_BALROG] = PUNCH_MID_BALROG_SPRITES;
        player->qtd_sprites[PUNCH_HIGH_BALROG] = PUNCH_HIGH_BALROG_SPRITES;
        player->qtd_sprites[KICK_LOW_BALROG] = KICK_LOW_BALROG_SPRITES;
        player->qtd_sprites[KICK_MID_BALROG] = KICK_MID_BALROG_SPRITES;
        player->qtd_sprites[KICK_HIGH_BALROG] = KICK_HIGH_BALROG_SPRITES;
        break;
    case 2:
        Chunli_positions(player);
        Chunli_hitbox(player);
        player->qtd_sprites[IDLE_CHUNLI] = IDLE_CHUNLI_SPRITES;
        player->qtd_sprites[WALK_CHUNLI] = WALK_CHUNLI_SPRITES;
        player->qtd_sprites[JUMP_CHUNLI] = JUMP_CHUNLI_SPRITES;
        player->qtd_sprites[CROUCH_CHUNLI] = CROUCH_CHUNLI_SPRITES;
        player->qtd_sprites[BLOCK_CHUNLI] = BLOCK_CHUNLI_SPRITES;
        player->qtd_sprites[HIT_CHUNLI] = HIT_CHUNLI_SPRITES;
        player->qtd_sprites[PUNCH_LOW_CHUNLI] = PUNCH_LOW_CHUNLI_SPRITES;
        player->qtd_sprites[PUNCH_MID_CHUNLI] = PUNCH_MID_CHUNLI_SPRITES;
        player->qtd_sprites[PUNCH_HIGH_CHUNLI] = PUNCH_HIGH_CHUNLI_SPRITES;
        player->qtd_sprites[KICK_LOW_CHUNLI] = KICK_LOW_CHUNLI_SPRITES;
        player->qtd_sprites[KICK_MID_CHUNLI] = KICK_MID_CHUNLI_SPRITES;
        player->qtd_sprites[KICK_HIGH_CHUNLI] = KICK_HIGH_CHUNLI_SPRITES;
        break;
    case 3:
        Feilong_positions(player);
        Feilong_hitbox(player);
        player->qtd_sprites[IDLE_FEILONG] = IDLE_FEILONG_SPRITES;
        player->qtd_sprites[WALK_FEILONG] = WALK_FEILONG_SPRITES;
        player->qtd_sprites[JUMP_FEILONG] = JUMP_FEILONG_SPRITES;
        player->qtd_sprites[CROUCH_FEILONG] = CROUCH_FEILONG_SPRITES;
        player->qtd_sprites[BLOCK_FEILONG] = BLOCK_FEILONG_SPRITES;
        player->qtd_sprites[HIT_FEILONG] = HIT_FEILONG_SPRITES;
        player->qtd_sprites[PUNCH_LOW_FEILONG] = PUNCH_LOW_FEILONG_SPRITES;
        player->qtd_sprites[PUNCH_MID_FEILONG] = PUNCH_MID_FEILONG_SPRITES;
        player->qtd_sprites[PUNCH_HIGH_FEILONG] = PUNCH_HIGH_FEILONG_SPRITES;
        player->qtd_sprites[KICK_LOW_FEILONG] = KICK_LOW_FEILONG_SPRITES;
        player->qtd_sprites[KICK_MID_FEILONG] = KICK_MID_FEILONG_SPRITES;
        player->qtd_sprites[KICK_HIGH_FEILONG] = KICK_HIGH_FEILONG_SPRITES;
        break;
    case 4:
        KEN_positions(player);
        KEN_hitbox(player);
        player->qtd_sprites[IDLE_KEN] = IDLE_KEN_SPRITES;
        player->qtd_sprites[WALK_KEN] = WALK_KEN_SPRITES;
        player->qtd_sprites[JUMP_KEN] = JUMP_KEN_SPRITES;
        player->qtd_sprites[CROUCH_KEN] = CROUCH_KEN_SPRITES;
        player->qtd_sprites[BLOCK_KEN] = BLOCK_KEN_SPRITES;
        player->qtd_sprites[HIT_KEN] = HIT_KEN_SPRITES;
        player->qtd_sprites[PUNCH_LOW_KEN] = PUNCH_LOW_KEN_SPRITES;
        player->qtd_sprites[PUNCH_MID_KEN] = PUNCH_MID_KEN_SPRITES;
        player->qtd_sprites[PUNCH_HIGH_KEN] = PUNCH_HIGH_KEN_SPRITES;
        player->qtd_sprites[KICK_LOW_KEN] = KICK_LOW_KEN_SPRITES;
        player->qtd_sprites[KICK_MID_KEN] = KICK_MID_KEN_SPRITES;
        player->qtd_sprites[KICK_HIGH_KEN] = KICK_HIGH_KEN_SPRITES;
        break;
    case 5:
        RYU_positions(player);
        RYU_hitbox(player);
        player->qtd_sprites[IDLE_RYU] = IDLE_RYU_SPRITES;
        player->qtd_sprites[WALK_RYU] = WALK_RYU_SPRITES;
        player->qtd_sprites[JUMP_RYU] = JUMP_RYU_SPRITES;
        player->qtd_sprites[CROUCH_RYU] = CROUCH_RYU_SPRITES;
        player->qtd_sprites[BLOCK_RYU] = BLOCK_RYU_SPRITES;
        player->qtd_sprites[HIT_RYU] = HIT_RYU_SPRITES;
        player->qtd_sprites[PUNCH_LOW_RYU] = PUNCH_LOW_RYU_SPRITES;
        player->qtd_sprites[PUNCH_MID_RYU] = PUNCH_MID_RYU_SPRITES;
        player->qtd_sprites[PUNCH_HIGH_RYU] = PUNCH_HIGH_RYU_SPRITES;
        player->qtd_sprites[KICK_LOW_RYU] = KICK_LOW_RYU_SPRITES;
        player->qtd_sprites[KICK_MID_RYU] = KICK_MID_RYU_SPRITES;
        player->qtd_sprites[KICK_HIGH_RYU] = KICK_HIGH_RYU_SPRITES;
        break;
    default:
        break;
    }
    return;
}


void flip_direction(PPLAYER player) {
    player->dir = !player->dir;
    return;
}