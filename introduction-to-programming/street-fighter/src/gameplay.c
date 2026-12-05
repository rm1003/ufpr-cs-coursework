#include "../header/gameplay.h"

PGAMEPLAY gameplay_create() {
    PGAMEPLAY gameplay = (PGAMEPLAY) malloc(sizeof(GAMEPLAY));
    if (gameplay == NULL) {
        return NULL;
    }

    gameplay->scene = NULL;
    gameplay->player_1 = NULL;
    gameplay->player_2 = NULL;
    gameplay->fighter_1 = 0;
    gameplay->fighter_2 = 0;
    gameplay->p1_wins = 0;
    gameplay->p2_wins = 0;

    return gameplay;
}

void gameplay_destroy(PGAMEPLAY gameplay) {
    if (!gameplay) return;

    if(gameplay->scene) al_destroy_bitmap(gameplay->scene);
    if(gameplay->fighter_1) al_destroy_bitmap(gameplay->fighter_1);
    if(gameplay->fighter_2) al_destroy_bitmap(gameplay->fighter_2);

    free(gameplay);
}

int init_fight(PGAME game, PGAMEPLAY gameplay, ALLEGRO_TIMER *timer) {
    if (!game || !gameplay) return 0;
    int mov1, mov2,frame_atual_p1, frame_atual_p2, indice_p1, indice_p2;
    int frame_max = FRAMES;
    float tam = FIGHTER_MULTIPLICATOR;
    float scale = game->background->scale_full_screen;

    mov1 = mov2 = frame_atual_p1 = frame_atual_p2 = indice_p1 = indice_p2 = 0;

    ALLEGRO_EVENT gameplay_event;
    ALLEGRO_EVENT_QUEUE *gameplay_queue = al_create_event_queue();

    al_register_event_source(gameplay_queue, al_get_keyboard_event_source());
    al_register_event_source(gameplay_queue, al_get_display_event_source(game->background->display));
    al_register_event_source(gameplay_queue, al_get_timer_event_source(timer));

    al_start_timer(timer);
    while (1) {
        al_wait_for_event(gameplay_queue, &gameplay_event);

        if (gameplay_event.type == ALLEGRO_EVENT_KEY_DOWN || gameplay_event.type == ALLEGRO_EVENT_KEY_UP) {
            if (gameplay_event.keyboard.keycode == KEY_ESC && gameplay_event.type != ALLEGRO_EVENT_KEY_UP) {
                if (pause_screen(game, gameplay_queue, timer, gameplay_event)) {
                    continue;
                } else {
                    al_destroy_event_queue(gameplay_queue);
                    return 0;
                }
            }
            control(gameplay->player_1, gameplay->player_2, gameplay_event.keyboard.keycode, &frame_atual_p1, &frame_atual_p2, &mov1, &mov2, &indice_p1, &indice_p2);
            fight_control(gameplay->player_1, gameplay->player_2, gameplay_event.keyboard.keycode, &frame_atual_p1, &frame_atual_p2, &mov1, &mov2, &indice_p1, &indice_p2);
        }

        if (gameplay_event.type == ALLEGRO_EVENT_TIMER) {
            al_clear_to_color(al_map_rgb(0, 0, 0));

            draw_bitmap(game->background, gameplay->scene);
            hit_control(gameplay->player_1, gameplay->player_2, &mov1, &mov2, indice_p1, indice_p2, &frame_atual_p1, &frame_atual_p2);
            frame_state(gameplay->player_1, &mov1, &indice_p1, &frame_atual_p1, frame_max);
            frame_state(gameplay->player_2, &mov2, &indice_p2, &frame_atual_p2, frame_max);
            update_player(game->background, gameplay->player_1, gameplay->player_2, &mov1, &mov2, &indice_p1, &indice_p2);

            if (gameplay->player_1->life <= 0) {
                gameplay->player_1->life = 0;
                gameplay->p2_wins++;
            }
            else if (gameplay->player_2->life <= 0) {
                gameplay->player_2->life = 0;
                gameplay->p1_wins++;
            }


            // printf("STATE: %d\n", gameplay->player_1->state);
            //printf("State: %d\n", gameplay->player_1->state);
            if (!game->background->full_screen) {
                // LIFE
                al_draw_filled_rectangle(INIT_LIFE_X_POSITION, INIT_LIFE_Y_POSITION, INIT_LIFE_X_POSITION + gameplay->player_1->life, INIT_LIFE_Y_POSITION + INIT_LIFE_Y_SIZE, al_map_rgb(0, 0, 255));
                al_draw_filled_rectangle((X_SCREEN - INIT_LIFE_X_POSITION - gameplay->player_2->life), INIT_LIFE_Y_POSITION, (X_SCREEN - INIT_LIFE_X_POSITION), INIT_LIFE_Y_POSITION + INIT_LIFE_Y_SIZE, al_map_rgb(0, 0, 255));
                al_draw_rectangle(INIT_LIFE_X_EDGE, INIT_LIFE_Y_EDGE, INIT_LIFE_X_EDGE + INIT_LIFE_X_EDGE_SIZE, INIT_LIFE_Y_EDGE_SIZE + INIT_LIFE_Y_EDGE, al_map_rgb(0, 0, 0), 10);
                al_draw_rectangle(X_SCREEN - INIT_LIFE_X_EDGE - INIT_LIFE_X_EDGE_SIZE, INIT_LIFE_Y_EDGE, X_SCREEN - INIT_LIFE_X_EDGE, INIT_LIFE_Y_EDGE_SIZE + INIT_LIFE_Y_EDGE, al_map_rgb(0, 0, 0), 10);
                al_draw_text(game->background->font, al_map_rgb(255, 255, 0), INIT_LIFE + INIT_LIFE_X_EDGE + INIT_LIFE_X_POSITION, INIT_LIFE_Y_EDGE, ALLEGRO_ALIGN_LEFT, "P1");
                al_draw_text(game->background->font, al_map_rgb(255, 255, 0), X_SCREEN - INIT_LIFE - INIT_LIFE_X_EDGE - INIT_LIFE_X_POSITION, INIT_LIFE_Y_EDGE, ALLEGRO_ALIGN_RIGHT, "P2");
                al_draw_circle(WINS_CIRCLE_X, WINS_CIRCLE_Y, WINS_CIRCLE_R, al_map_rgb(255, 255, 255), 5);
                al_draw_circle(WINS_CIRCLE_X+(WINS_CIRCLE_R*2)+WINS_CIRCLE_DISTANCE, WINS_CIRCLE_Y, WINS_CIRCLE_R, al_map_rgb(255, 255, 255), 5);
                al_draw_circle(X_SCREEN-WINS_CIRCLE_X, WINS_CIRCLE_Y, WINS_CIRCLE_R, al_map_rgb(255, 255, 255), 5);
                al_draw_circle(X_SCREEN-WINS_CIRCLE_X-(WINS_CIRCLE_R*2)-WINS_CIRCLE_DISTANCE, WINS_CIRCLE_Y, WINS_CIRCLE_R, al_map_rgb(255, 255, 255), 5);

                if (gameplay->p1_wins == 1) {
                    al_draw_filled_circle(WINS_CIRCLE_X, WINS_CIRCLE_Y, WINS_CIRCLE_R, al_map_rgb(0, 255, 0));
                } else if (gameplay->p1_wins == 2) {
                    al_draw_filled_circle(WINS_CIRCLE_X, WINS_CIRCLE_Y, WINS_CIRCLE_R, al_map_rgb(0, 255, 0));
                    al_draw_filled_circle(WINS_CIRCLE_X+(WINS_CIRCLE_R*2)+WINS_CIRCLE_DISTANCE, WINS_CIRCLE_Y, WINS_CIRCLE_R, al_map_rgb(0, 255, 0));
                }
                if (gameplay->p2_wins == 1) {
                    al_draw_filled_circle(X_SCREEN-WINS_CIRCLE_X, WINS_CIRCLE_Y, WINS_CIRCLE_R, al_map_rgb(0, 255, 0));
                } else if (gameplay->p2_wins == 2) {
                    al_draw_filled_circle(X_SCREEN-WINS_CIRCLE_X, WINS_CIRCLE_Y, WINS_CIRCLE_R, al_map_rgb(0, 255, 0));
                    al_draw_filled_circle(X_SCREEN-WINS_CIRCLE_X-(WINS_CIRCLE_R*2)-WINS_CIRCLE_DISTANCE, WINS_CIRCLE_Y, WINS_CIRCLE_R, al_map_rgb(0, 255, 0));
                }

                al_draw_scaled_bitmap(  gameplay->fighter_1, 
                                        gameplay->player_1->bitmap_position[mov1][indice_p1].x0,gameplay->player_1->bitmap_position[mov1][indice_p1].y0,
                                        gameplay->player_1->bitmap_position[mov1][indice_p1].x1,gameplay->player_1->bitmap_position[mov1][indice_p1].y1,
                                        gameplay->player_1->x_position, gameplay->player_1->y_position,
                                        gameplay->player_1->bitmap_position[mov1][indice_p1].x1*tam,gameplay->player_1->bitmap_position[mov1][indice_p1].y1*tam,
                                        gameplay->player_1->dir);
                al_draw_scaled_bitmap(  gameplay->fighter_2, 
                                        gameplay->player_2->bitmap_position[mov2][indice_p2].x0,gameplay->player_2->bitmap_position[mov2][indice_p2].y0,
                                        gameplay->player_2->bitmap_position[mov2][indice_p2].x1,gameplay->player_2->bitmap_position[mov2][indice_p2].y1,
                                        gameplay->player_2->x_position, gameplay->player_2->y_position,
                                        gameplay->player_2->bitmap_position[mov2][indice_p2].x1*tam,gameplay->player_2->bitmap_position[mov2][indice_p2].y1*tam,
                                        gameplay->player_2->dir);
            } else {
                // LIFE
                al_draw_filled_rectangle(INIT_LIFE_X_POSITION*scale, INIT_LIFE_Y_POSITION*scale, (INIT_LIFE_X_POSITION + gameplay->player_1->life)*scale, (INIT_LIFE_Y_POSITION + INIT_LIFE_Y_SIZE)*scale, al_map_rgb(0, 0, 255));
                al_draw_filled_rectangle((X_SCREEN - INIT_LIFE_X_POSITION - gameplay->player_2->life)*scale, INIT_LIFE_Y_POSITION*scale, (X_SCREEN - INIT_LIFE_X_POSITION)*scale, (INIT_LIFE_Y_POSITION + INIT_LIFE_Y_SIZE)*scale, al_map_rgb(0, 0, 255));
                al_draw_rectangle(INIT_LIFE_X_EDGE*scale, INIT_LIFE_Y_EDGE*scale, (INIT_LIFE_X_EDGE + INIT_LIFE_X_EDGE_SIZE)*scale, (INIT_LIFE_Y_EDGE_SIZE + INIT_LIFE_Y_EDGE)*scale, al_map_rgb(0, 0, 0), 10*scale);
                al_draw_rectangle((X_SCREEN - INIT_LIFE_X_EDGE - INIT_LIFE_X_EDGE_SIZE)*scale, INIT_LIFE_Y_EDGE*scale, (X_SCREEN - INIT_LIFE_X_EDGE)*scale, (INIT_LIFE_Y_EDGE_SIZE + INIT_LIFE_Y_EDGE)*scale, al_map_rgb(0, 0, 0), 10*scale);
                al_draw_text(game->background->font_full_screen, al_map_rgb(255, 255, 0), (INIT_LIFE + INIT_LIFE_X_EDGE + INIT_LIFE_X_POSITION)*scale, INIT_LIFE_Y_EDGE*scale, ALLEGRO_ALIGN_LEFT, "P1");
                al_draw_text(game->background->font_full_screen, al_map_rgb(255, 255, 0), (X_SCREEN - INIT_LIFE - INIT_LIFE_X_EDGE - INIT_LIFE_X_POSITION)*scale, INIT_LIFE_Y_EDGE*scale, ALLEGRO_ALIGN_RIGHT, "P2");
                al_draw_circle(WINS_CIRCLE_X*scale, WINS_CIRCLE_Y*scale, WINS_CIRCLE_R*scale, al_map_rgb(255, 255, 255), 5*scale);
                al_draw_circle((WINS_CIRCLE_X+(WINS_CIRCLE_R*2)+WINS_CIRCLE_DISTANCE)*scale, WINS_CIRCLE_Y*scale, WINS_CIRCLE_R*scale, al_map_rgb(255, 255, 255), 5*scale);
                al_draw_circle((X_SCREEN-WINS_CIRCLE_X)*scale, WINS_CIRCLE_Y*scale, WINS_CIRCLE_R*scale, al_map_rgb(255, 255, 255), 5*scale);
                al_draw_circle((X_SCREEN-WINS_CIRCLE_X-(WINS_CIRCLE_R*2)-WINS_CIRCLE_DISTANCE)*scale, WINS_CIRCLE_Y*scale, WINS_CIRCLE_R*scale, al_map_rgb(255, 255, 255), 5*scale);
                if (gameplay->p1_wins == 1) {
                    al_draw_filled_circle(WINS_CIRCLE_X*scale, WINS_CIRCLE_Y*scale, WINS_CIRCLE_R*scale, al_map_rgb(0, 255, 0));
                } else if (gameplay->p1_wins == 2) {
                    al_draw_filled_circle(WINS_CIRCLE_X*scale, WINS_CIRCLE_Y*scale, WINS_CIRCLE_R*scale, al_map_rgb(0, 255, 0));
                    al_draw_filled_circle((WINS_CIRCLE_X+(WINS_CIRCLE_R*2)+WINS_CIRCLE_DISTANCE)*scale, WINS_CIRCLE_Y*scale, WINS_CIRCLE_R*scale, al_map_rgb(0, 255, 0));
                }
                if (gameplay->p2_wins == 1) {
                    al_draw_filled_circle((X_SCREEN-WINS_CIRCLE_X)*scale, WINS_CIRCLE_Y*scale, WINS_CIRCLE_R*scale, al_map_rgb(0, 255, 0));
                } else if (gameplay->p2_wins == 2) {
                    al_draw_filled_circle((X_SCREEN-WINS_CIRCLE_X)*scale, WINS_CIRCLE_Y*scale, WINS_CIRCLE_R*scale, al_map_rgb(0, 255, 0));
                    al_draw_filled_circle((X_SCREEN-WINS_CIRCLE_X-(WINS_CIRCLE_R*2)-WINS_CIRCLE_DISTANCE)*scale, WINS_CIRCLE_Y*scale, WINS_CIRCLE_R*scale, al_map_rgb(0, 255, 0));
                }

                al_draw_scaled_bitmap(  gameplay->fighter_1, 
                                        gameplay->player_1->bitmap_position[mov1][indice_p1].x0,gameplay->player_1->bitmap_position[mov1][indice_p1].y0,
                                        gameplay->player_1->bitmap_position[mov1][indice_p1].x1,gameplay->player_1->bitmap_position[mov1][indice_p1].y1,
                                        gameplay->player_1->x_position*scale, gameplay->player_1->y_position*scale,
                                        gameplay->player_1->bitmap_position[mov1][indice_p1].x1*tam*scale,
                                        gameplay->player_1->bitmap_position[mov1][indice_p1].y1*tam*scale,
                                        gameplay->player_1->dir);
                al_draw_scaled_bitmap(  gameplay->fighter_2,
                                        gameplay->player_2->bitmap_position[mov2][indice_p2].x0,gameplay->player_2->bitmap_position[mov2][indice_p2].y0,
                                        gameplay->player_2->bitmap_position[mov2][indice_p2].x1,gameplay->player_2->bitmap_position[mov2][indice_p2].y1,
                                        gameplay->player_2->x_position*scale, gameplay->player_2->y_position*scale,
                                        gameplay->player_2->bitmap_position[mov2][indice_p2].x1*tam*scale,
                                        gameplay->player_2->bitmap_position[mov2][indice_p2].y1*tam*scale,
                                        gameplay->player_2->dir);
            }
            if (gameplay->player_1->life > 0 && gameplay->player_2->life > 0 && gameplay->p1_wins < 2 && gameplay->p2_wins < 2) al_flip_display();
        }
        if (gameplay->p1_wins == 2 || gameplay->p2_wins == 2) {
            if (!game->background->full_screen) al_draw_text(game->background->font, al_map_rgb(255, 0, 0), game->background->screen_x_size/2, game->background->screen_y_size/2, ALLEGRO_ALIGN_CENTER, "K.O.!!!!!!!!!");
            else al_draw_text(game->background->font_full_screen, al_map_rgb(255, 0, 0), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2, ALLEGRO_ALIGN_CENTER, "K.O.!!!!!!!!!");
            al_flip_display();
            al_destroy_event_queue(gameplay_queue);
            al_rest(2);
            return 3;
        }
        if (gameplay->player_1->life <= 0) {
            if (!game->background->full_screen) al_draw_text(game->background->font, al_map_rgb(255, 0, 0), game->background->screen_x_size/2, game->background->screen_y_size/2, ALLEGRO_ALIGN_CENTER, "K.O.!!!!!!!!!");
            else al_draw_text(game->background->font_full_screen, al_map_rgb(255, 0, 0), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2, ALLEGRO_ALIGN_CENTER, "K.O.!!!!!!!!!");
            al_flip_display();
            al_destroy_event_queue(gameplay_queue);
            al_rest(2);
            return 2;
        }
        if (gameplay->player_2->life <= 0) {
            if (!game->background->full_screen) al_draw_text(game->background->font, al_map_rgb(255, 0, 0), game->background->screen_x_size/2, game->background->screen_y_size/2, ALLEGRO_ALIGN_CENTER, "K.O.!!!!!!!!!");
            else al_draw_text(game->background->font_full_screen, al_map_rgb(255, 0, 0), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2, ALLEGRO_ALIGN_CENTER, "K.O.!!!!!!!!!");
            al_flip_display();
            al_destroy_event_queue(gameplay_queue);
            al_rest(2);
            return 1;
        }

        if (gameplay_event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            al_destroy_event_queue(gameplay_queue);
            return CLOSE;
        }
    }
    
    al_destroy_event_queue(gameplay_queue);
    return CLOSE;
}


int choise_fighter(PGAME game, PGAMEPLAY gameplay ,ALLEGRO_EVENT_QUEUE *queue, ALLEGRO_EVENT event) {
    char *fighters[5] = {   "./images/fighter_sprites/Balrog_Sprites.png","./images/fighter_sprites/ChunLi_Sprites.png",
                            "./images/fighter_sprites/FeiLong_Sprites.png","./images/fighter_sprites/Ken_Sprites.png","./images/fighter_sprites/RYU_Sprites.png"};

    char *fighter_images[5] = { "./images/fighter_image/Balrog.png","./images/fighter_image/Chunli.png","./images/fighter_image/Feilong.png",
                                "./images/fighter_image/KEN.png","./images/fighter_image/RYU.png"};

    char *fighter_names[5] = {  "./images/fighter_names/Balrog_name.png","./images/fighter_names/ChunLi_name.png","./images/fighter_names/FeiLong_name.png",
                                "./images/fighter_names/Ken_name.png","./images/fighter_names/Ryu_name.png"};

    int fighter1_position = 0, fighter2_position = 0;
    bool fighter1_choised = false, fighter2_choised = false;
    float scale = game->background->scale_full_screen;
    PRECTANGLE_INFO fighter1_info = init_rectangle_info(game, CHOISE_FIGHTER_X_DESTINATION, CHOISE_FIGHTER_X, CHOISE_FIGHTER_Y_DESTINATION, CHOISE_FIGHTER_Y);
    PRECTANGLE_INFO fighter2_info = init_rectangle_info(game, CHOISE_FIGHTER_X_DESTINATION, CHOISE_FIGHTER_X, CHOISE_FIGHTER_Y_DESTINATION, CHOISE_FIGHTER_Y);
    if (!fighter1_info || !fighter2_info) {
        if (fighter1_info) free(fighter1_info);
        if (fighter2_info) free(fighter2_info);
        return ERROR;
    }

    ALLEGRO_BITMAP *screen_shot;

    ALLEGRO_BITMAP *choise_fighters = al_load_bitmap("./images/choiseFighters.png");
    if (!choise_fighters) return ERROR;

    ALLEGRO_BITMAP *fighter_bitmap[5], *fighter_name[5];
    for (int i = 0; i < 5; i++) {
        fighter_bitmap[i] = al_load_bitmap(fighter_images[i]);
        fighter_name[i] = al_load_bitmap(fighter_names[i]);
        if (!fighter_bitmap[i] || !fighter_name[i]) {
            for (int j = 0; j <= i; j++) {
                al_destroy_bitmap(fighter_bitmap[j]);
                al_destroy_bitmap(fighter_name[j]);
            }
            al_destroy_bitmap(choise_fighters);
            return ERROR;
        }
    }

    fade_in(game->background->display, choise_fighters, SPEED_FADE);
    al_flush_event_queue(queue);
    while (1) {
        al_wait_for_event(queue, &event);
        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) return CLOSE;

        if (event.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (event.keyboard.keycode == KEY_ESC) return ERROR;

            if (event.keyboard.keycode == KEY_F11) full_or_not_full_screen(game->background);

            // P1
            if (!fighter1_choised) {
                if (event.keyboard.keycode == KEY_W) update_infos(fighter1_info, scale, CHOISE_FIGHTER_Y, CHOISE_FIGHTER_Y_DESTINATION, CHOISE_FIGHTER_Y_DISTANCE, 0, &fighter1_position);
                if (event.keyboard.keycode == KEY_D) update_infos(fighter1_info, scale, CHOISE_FIGHTER_X, CHOISE_FIGHTER_X_DESTINATION, CHOISE_FIGHTER_X_DISTANCE, 1, &fighter1_position);
                if (event.keyboard.keycode == KEY_S) update_infos(fighter1_info, scale, CHOISE_FIGHTER_Y, CHOISE_FIGHTER_Y_DESTINATION, CHOISE_FIGHTER_Y_DISTANCE, 2, &fighter1_position);
                if (event.keyboard.keycode == KEY_A) update_infos(fighter1_info, scale, CHOISE_FIGHTER_X, CHOISE_FIGHTER_X_DESTINATION, CHOISE_FIGHTER_X_DISTANCE, 3, &fighter1_position);
            }
            // Flip
            if (event.keyboard.keycode == KEY_J) {
                if (fighter1_choised) fighter1_choised = false;
                else fighter1_choised = true;
            }
            // P2
            if (!fighter2_choised) {
                if (event.keyboard.keycode == KEY_UP) update_infos(fighter2_info, scale, CHOISE_FIGHTER_Y, CHOISE_FIGHTER_Y_DESTINATION, CHOISE_FIGHTER_Y_DISTANCE, 0, &fighter2_position);
                if (event.keyboard.keycode == KEY_RIGHT) update_infos(fighter2_info, scale, CHOISE_FIGHTER_X, CHOISE_FIGHTER_X_DESTINATION, CHOISE_FIGHTER_X_DISTANCE, 1, &fighter2_position);
                if (event.keyboard.keycode == KEY_DOWN) update_infos(fighter2_info, scale, CHOISE_FIGHTER_Y, CHOISE_FIGHTER_Y_DESTINATION, CHOISE_FIGHTER_Y_DISTANCE, 2, &fighter2_position);
                if (event.keyboard.keycode == KEY_LEFT) update_infos(fighter2_info, scale, CHOISE_FIGHTER_X, CHOISE_FIGHTER_X_DESTINATION, CHOISE_FIGHTER_X_DISTANCE, 3, &fighter2_position);
            }
            // Flip
            // Trocar K
            if (event.keyboard.keycode == KEY_4_PAD) {
                if (fighter2_choised) fighter2_choised = false;
                else fighter2_choised = true;
            }

        }
        // printf("Fighter1_chosed: %d\nFighter2_chosed: %d\n", fighter1_choised, fighter2_choised);
        if (fighter1_choised && fighter2_choised) {
            if (fighter1_position == 0) fighter1_position = (rand() % QTD_FIGHTERS) + 1;
            if (fighter2_position == 0) fighter2_position = (rand() % QTD_FIGHTERS) + 1;
            gameplay->fighter_1 = al_load_bitmap(fighters[fighter1_position - 1]);
            gameplay->fighter_2 = al_load_bitmap(fighters[fighter2_position - 1]);
            if (!gameplay->fighter_1 || !gameplay->fighter_2) {
                for (int i = 0; i < 5; i++) {
                    al_destroy_bitmap(fighter_bitmap[i]);
                    al_destroy_bitmap(fighter_name[i]);
                }
                al_destroy_bitmap(choise_fighters);
                return ERROR;
            }
            gameplay->fighter_1_id = fighter1_position;
            gameplay->fighter_2_id = fighter2_position;

            al_clear_to_color(al_map_rgb(0, 0, 0));
            draw_bitmap(game->background, choise_fighters);
            if (!game->background->full_screen) {
                if (fighter1_position > 0) {
                    al_draw_scaled_bitmap(  fighter_bitmap[fighter1_position - 1],0,0,al_get_bitmap_width(fighter_bitmap[fighter1_position - 1]),
                                            al_get_bitmap_height(fighter_bitmap[fighter1_position - 1]),FIGHTER_IMAGE_X0_SIZE,FIGHTER_IMAGE_Y0_SIZE,
                                            FIGHTER_IMAGE_X1_SIZE,FIGHTER_IMAGE_Y1_SIZE,0);
                    al_draw_scaled_bitmap(  fighter_name[fighter1_position - 1],0,0,al_get_bitmap_width(fighter_name[fighter1_position - 1]),
                                            al_get_bitmap_height(fighter_name[fighter1_position - 1]),FIGHTER_NAME_X0_SIZE,FIGHTER_NAME_Y0_SIZE,
                                            FIGHTER_NAME_X1_SIZE,FIGHTER_NAME_Y1_SIZE,0);
                }
                if (fighter2_position > 0) {
                    al_draw_scaled_bitmap(  fighter_bitmap[fighter2_position - 1],0,0,al_get_bitmap_width(fighter_bitmap[fighter2_position - 1]),
                                            al_get_bitmap_height(fighter_bitmap[fighter2_position - 1]),game->background->screen_x_size-FIGHTER_IMAGE_X1_SIZE-FIGHTER_IMAGE_X0_SIZE,
                                            FIGHTER_IMAGE_Y0_SIZE,FIGHTER_IMAGE_X1_SIZE,FIGHTER_IMAGE_Y1_SIZE,0);
                    al_draw_scaled_bitmap(  fighter_name[fighter2_position - 1],0,0,al_get_bitmap_width(fighter_name[fighter2_position - 1]),
                                            al_get_bitmap_height(fighter_name[fighter2_position - 1]),game->background->screen_x_size-FIGHTER_NAME_X1_SIZE-FIGHTER_NAME_X0_SIZE,
                                            FIGHTER_NAME_Y0_SIZE,FIGHTER_NAME_X1_SIZE,FIGHTER_NAME_Y1_SIZE,0);
                }
                al_draw_text(game->background->font, al_map_rgb(0,255,0), FONT_MAX_X/2, game->background->screen_y_size - (FONT_MAX_Y/2), ALLEGRO_ALIGN_CENTRE, "OK");
                al_draw_text(game->background->font, al_map_rgb(0,255,0), game->background->screen_x_size - FONT_MAX_X/2, game->background->screen_y_size - (FONT_MAX_Y/2), ALLEGRO_ALIGN_CENTRE, "OK");
            } else {
                if (fighter1_position > 0) {
                    al_draw_scaled_bitmap(  fighter_bitmap[fighter1_position - 1],0,0,al_get_bitmap_width(fighter_bitmap[fighter1_position - 1]),
                                            al_get_bitmap_height(fighter_bitmap[fighter1_position - 1]),FIGHTER_IMAGE_X0_SIZE*scale,FIGHTER_IMAGE_Y0_SIZE*scale,
                                            FIGHTER_IMAGE_X1_SIZE*scale,FIGHTER_IMAGE_Y1_SIZE*scale,0);
                    al_draw_scaled_bitmap(  fighter_name[fighter1_position - 1],0,0,al_get_bitmap_width(fighter_name[fighter1_position - 1]),
                                            al_get_bitmap_height(fighter_name[fighter1_position - 1]),FIGHTER_NAME_X0_SIZE*scale,FIGHTER_NAME_Y0_SIZE*scale,
                                            FIGHTER_NAME_X1_SIZE*scale,FIGHTER_NAME_Y1_SIZE*scale,0);
                }
                if (fighter2_position > 0) {
                    al_draw_scaled_bitmap(  fighter_bitmap[fighter2_position - 1],0,0,al_get_bitmap_width(fighter_bitmap[fighter2_position - 1]),
                                            al_get_bitmap_height(fighter_bitmap[fighter2_position - 1]),(game->background->screen_x_size-FIGHTER_IMAGE_X1_SIZE-FIGHTER_IMAGE_X0_SIZE)*scale,
                                            FIGHTER_IMAGE_Y0_SIZE*scale,FIGHTER_IMAGE_X1_SIZE*scale,FIGHTER_IMAGE_Y1_SIZE*scale,0);
                    al_draw_scaled_bitmap(  fighter_name[fighter2_position - 1],0,0,al_get_bitmap_width(fighter_name[fighter2_position - 1]),
                                            al_get_bitmap_height(fighter_name[fighter2_position - 1]),(game->background->screen_x_size-FIGHTER_NAME_X1_SIZE-FIGHTER_NAME_X0_SIZE)*scale,
                                            FIGHTER_NAME_Y0_SIZE*scale,FIGHTER_NAME_X1_SIZE*scale,FIGHTER_NAME_Y1_SIZE*scale,0);
                }
                al_draw_text(game->background->font_full_screen,al_map_rgb(0,255,0),(FONT_MAX_X/2)*scale,(game->background->screen_y_size-(FONT_MAX_Y/2))*scale,ALLEGRO_ALIGN_CENTRE,"OK");
                al_draw_text(game->background->font_full_screen,al_map_rgb(0,255,0),(game->background->screen_x_size-FONT_MAX_X/2)*scale,
                            (game->background->screen_y_size-(FONT_MAX_Y/2))*scale,ALLEGRO_ALIGN_CENTRE,"OK");
            }
            al_flip_display();
            al_rest(1);
            screen_shot = capture_screen();
            fade_out(game->background->display, screen_shot, SPEED_FADE);
            al_destroy_bitmap(screen_shot);
            al_destroy_bitmap(choise_fighters);
            for (int i = 0; i < 5; i++) {
                al_destroy_bitmap(fighter_bitmap[i]);
                al_destroy_bitmap(fighter_name[i]);
            }
            return 1;
        }

        if (event.type == ALLEGRO_EVENT_TIMER) {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            draw_bitmap(game->background, choise_fighters);
            if (!game->background->full_screen) {
                if (fighter1_position > 0) {
                    draw_scaled_bitmaps(fighter_bitmap[fighter1_position - 1], FIGHTER_IMAGE_X0_SIZE, FIGHTER_IMAGE_Y0_SIZE, FIGHTER_IMAGE_X1_SIZE, FIGHTER_IMAGE_Y1_SIZE);
                    draw_scaled_bitmaps(fighter_name[fighter1_position - 1], FIGHTER_NAME_X0_SIZE, FIGHTER_NAME_Y0_SIZE, FIGHTER_NAME_X1_SIZE, FIGHTER_NAME_Y1_SIZE);
                }
                if (fighter2_position > 0) {
                    draw_scaled_bitmaps(    fighter_bitmap[fighter2_position - 1], game->background->screen_x_size-FIGHTER_IMAGE_X1_SIZE-FIGHTER_IMAGE_X0_SIZE,
                                            FIGHTER_IMAGE_Y0_SIZE, FIGHTER_IMAGE_X1_SIZE, FIGHTER_IMAGE_Y1_SIZE);
                    draw_scaled_bitmaps(    fighter_name[fighter2_position - 1], game->background->screen_x_size-FIGHTER_NAME_X1_SIZE-FIGHTER_NAME_X0_SIZE,
                                            FIGHTER_NAME_Y0_SIZE, FIGHTER_NAME_X1_SIZE, FIGHTER_NAME_Y1_SIZE);
                }
                if (fighter1_position == fighter2_position) {
                    al_draw_rectangle(  fighter1_info->rec_x0, fighter1_info->rec_y0, (fighter1_info->rec_x0 + fighter1_info->rec_x1)/2 - RECTANGLE_COLLISION_PIXELS,
                                        fighter1_info->rec_y1, al_map_rgb(0, 0, 255), 5);
                    al_draw_rectangle(( fighter2_info->rec_x0 + fighter2_info->rec_x1)/2 + RECTANGLE_COLLISION_PIXELS, fighter2_info->rec_y0, fighter2_info->rec_x1, 
                                        fighter2_info->rec_y1, al_map_rgb(255, 0, 0), 5);
                } else {
                    al_draw_rectangle(fighter1_info->rec_x0, fighter1_info->rec_y0, fighter1_info->rec_x1, fighter1_info->rec_y1, al_map_rgb(0, 0, 255), 5);
                    al_draw_rectangle(fighter2_info->rec_x0, fighter2_info->rec_y0, fighter2_info->rec_x1, fighter2_info->rec_y1, al_map_rgb(255, 0, 0), 5);
                }
                if (fighter1_choised) al_draw_text(game->background->font, al_map_rgb(0,255,0), FONT_MAX_X/2, game->background->screen_y_size - (FONT_MAX_Y/2), ALLEGRO_ALIGN_CENTRE, "OK");
                if (fighter2_choised) al_draw_text( game->background->font, al_map_rgb(0,255,0), game->background->screen_x_size - FONT_MAX_X/2,
                                                     game->background->screen_y_size - (FONT_MAX_Y/2), ALLEGRO_ALIGN_CENTRE, "OK");
            } else {
                if (fighter1_position > 0) {
                    draw_scaled_bitmaps(fighter_bitmap[fighter1_position - 1], FIGHTER_IMAGE_X0_SIZE*scale, FIGHTER_IMAGE_Y0_SIZE*scale, FIGHTER_IMAGE_X1_SIZE*scale, FIGHTER_IMAGE_Y1_SIZE*scale);
                    draw_scaled_bitmaps(fighter_name[fighter1_position - 1], FIGHTER_NAME_X0_SIZE*scale, FIGHTER_NAME_Y0_SIZE*scale, FIGHTER_NAME_X1_SIZE*scale, FIGHTER_NAME_Y1_SIZE*scale);
                }
                if (fighter2_position > 0) {
                    draw_scaled_bitmaps(fighter_bitmap[fighter2_position - 1], (game->background->screen_x_size-FIGHTER_IMAGE_X1_SIZE-FIGHTER_IMAGE_X0_SIZE)*scale,
                                        FIGHTER_IMAGE_Y0_SIZE*scale, FIGHTER_IMAGE_X1_SIZE*scale, FIGHTER_IMAGE_Y1_SIZE*scale);
                    draw_scaled_bitmaps(fighter_name[fighter2_position - 1], (game->background->screen_x_size-FIGHTER_NAME_X1_SIZE-FIGHTER_NAME_X0_SIZE)*scale,
                                        FIGHTER_NAME_Y0_SIZE*scale, FIGHTER_NAME_X1_SIZE*scale, FIGHTER_NAME_Y1_SIZE*scale);
                }
                if (fighter1_position == fighter2_position) {
                    al_draw_rectangle(  fighter1_info->rec_x0_full, fighter1_info->rec_y0_full, (fighter1_info->rec_x0_full + fighter1_info->rec_x1_full)/2 - RECTANGLE_COLLISION_PIXELS, 
                                        fighter1_info->rec_y1_full, al_map_rgb(0, 0, 255), 5);
                    al_draw_rectangle(( fighter2_info->rec_x0_full + fighter2_info->rec_x1_full)/2 + RECTANGLE_COLLISION_PIXELS, fighter2_info->rec_y0_full, fighter2_info->rec_x1_full, 
                                        fighter2_info->rec_y1_full, al_map_rgb(255, 0, 0), 5);
                } else {
                    al_draw_rectangle(fighter1_info->rec_x0_full, fighter1_info->rec_y0_full, fighter1_info->rec_x1_full, fighter1_info->rec_y1_full, al_map_rgb(0, 0, 255), 5);
                    al_draw_rectangle(fighter2_info->rec_x0_full, fighter2_info->rec_y0_full, fighter2_info->rec_x1_full, fighter2_info->rec_y1_full, al_map_rgb(255, 0, 0), 5);
                }
                if (fighter1_choised) al_draw_text( game->background->font_full_screen, al_map_rgb(0,255,0), (FONT_MAX_X/2)*scale, 
                                                    (game->background->screen_y_size - (FONT_MAX_Y/2))*scale, ALLEGRO_ALIGN_CENTRE, "OK");
                if (fighter2_choised) al_draw_text( game->background->font_full_screen, al_map_rgb(0,255,0), (game->background->screen_x_size - FONT_MAX_X/2)*scale,
                                                    (game->background->screen_y_size - (FONT_MAX_Y/2))*scale, ALLEGRO_ALIGN_CENTRE, "OK");
            }
            al_flip_display();
        }
    }
    al_destroy_bitmap(screen_shot);
    al_destroy_bitmap(choise_fighters);
    for (int i = 0; i < 5; i++) {
        al_destroy_bitmap(fighter_bitmap[i]);
        al_destroy_bitmap(fighter_name[i]);
    }
    return ERROR;
}



int choise_scene(PGAME game, PGAMEPLAY gameplay, ALLEGRO_EVENT_QUEUE *queue, ALLEGRO_EVENT event) {

    int position = 0;
    char *scene[5] = {"./images/scenes/calcada.png","./images/scenes/casa.png","./images/scenes/praca.png","./images/scenes/rua.png","./images/scenes/terra.png"};
    ALLEGRO_BITMAP *screen_shot;
    ALLEGRO_BITMAP *choise_screen = al_load_bitmap("./images/choiseScene.png");
    if (!choise_screen) return ERROR;

    ALLEGRO_BITMAP *scenes_bitmap[5];
    for (int i = 0; i < 5; i++) {
        scenes_bitmap[i] = al_load_bitmap(scene[i]);
        if (!scenes_bitmap[i]) {
            for (int j = 0; j <= i; j++) {
                al_destroy_bitmap(scenes_bitmap[j]);
            }
            al_destroy_bitmap(choise_screen);
            return ERROR;
        }
    }

    PRECTANGLE_INFO scene_info = init_rectangle_info(game, CHOISE_SCENE_X_DESTINATION, CHOISE_SCENE_X, CHOISE_SCENE_Y_DESTINATION, CHOISE_SCENE_Y);
    if (!scene_info) {
        for (int i = 0; i < 5; i++) {
            al_destroy_bitmap(scenes_bitmap[i]);
        }
        al_destroy_bitmap(choise_screen);
        return ERROR;
    }

    fade_in(game->background->display, choise_screen, SPEED_FADE);
    al_flush_event_queue(queue);
    while (1) {
        al_wait_for_event(queue, &event);
        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) return CLOSE;

        if (event.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (event.keyboard.keycode == KEY_ESC) {
                for (int i = 0; i < 5; i++) {
                    al_destroy_bitmap(scenes_bitmap[i]);
                }
                al_destroy_bitmap(choise_screen);
                return ERROR;
            }

            if (event.keyboard.keycode == KEY_F11) full_or_not_full_screen(game->background);
            
            if (event.keyboard.keycode == KEY_UP || event.keyboard.keycode == KEY_W) 
                update_infos(scene_info, game->background->scale_full_screen, CHOISE_SCENE_Y, CHOISE_SCENE_Y_DESTINATION, CHOISE_SCENE_Y_DISTANCE, 0, &position);
            if (event.keyboard.keycode == KEY_RIGHT || event.keyboard.keycode == KEY_D)
                update_infos(scene_info, game->background->scale_full_screen, CHOISE_SCENE_X, CHOISE_SCENE_X_DESTINATION, CHOISE_SCENE_X_DISTANCE, 1, &position);
            if (event.keyboard.keycode == KEY_DOWN || event.keyboard.keycode == KEY_S) 
                update_infos(scene_info, game->background->scale_full_screen, CHOISE_SCENE_Y, CHOISE_SCENE_Y_DESTINATION, CHOISE_SCENE_Y_DISTANCE, 2, &position);
            if (event.keyboard.keycode == KEY_LEFT || event.keyboard.keycode == KEY_A) 
                update_infos(scene_info, game->background->scale_full_screen, CHOISE_SCENE_X, CHOISE_SCENE_X_DESTINATION, CHOISE_SCENE_X_DISTANCE, 3, &position);

            if (event.keyboard.keycode == KEY_ENTER) {
                if (position == 0) position = (rand() % QTD_MAPS) + 1;
                gameplay->scene = al_load_bitmap(scene[position - 1]);
                if (!gameplay->scene) {
                    for (int i = 0; i < 5; i++) {
                        al_destroy_bitmap(scenes_bitmap[i]);
                    }
                    al_destroy_bitmap(choise_screen);
                    return ERROR;
                }
                al_clear_to_color(al_map_rgb(0, 0, 0));
                draw_bitmap(game->background, choise_screen);
                if (!game->background->full_screen) {
                    if (position > 0) 
                        al_draw_scaled_bitmap(  scenes_bitmap[position - 1],0,0,al_get_bitmap_width(scenes_bitmap[position - 1]),
                                                al_get_bitmap_height(scenes_bitmap[position - 1]),SCENE_BITMAP_X0_SIZE,SCENE_BITMAP_Y0_SIZE,SCENE_BITMAP_X1_SIZE,SCENE_BITMAP_Y1_SIZE,0);
                } else {
                    if (position > 0) 
                        al_draw_scaled_bitmap(  scenes_bitmap[position - 1],0,0,al_get_bitmap_width(scenes_bitmap[position - 1]),
                                                al_get_bitmap_height(scenes_bitmap[position - 1]),SCENE_BITMAP_X0_SIZE*game->background->scale_full_screen,
                                                SCENE_BITMAP_Y0_SIZE*game->background->scale_full_screen,SCENE_BITMAP_X1_SIZE*game->background->scale_full_screen,
                                                SCENE_BITMAP_Y1_SIZE*game->background->scale_full_screen,0);
                }
                al_flip_display();
                al_rest(1);

                screen_shot = capture_screen();
                fade_out(game->background->display, screen_shot, SPEED_FADE);
                al_destroy_bitmap(screen_shot);
                al_destroy_bitmap(choise_screen);
                for (int i = 0; i < 5; i++) {
                    al_destroy_bitmap(scenes_bitmap[i]);
                }
                al_rest(1);
                return 1;
            }
        }

        if (event.type == ALLEGRO_EVENT_TIMER) {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            draw_bitmap(game->background, choise_screen);
            if (!game->background->full_screen) {
                if (position > 0) al_draw_scaled_bitmap(scenes_bitmap[position - 1],0,0,al_get_bitmap_width(scenes_bitmap[position - 1]),
                                                        al_get_bitmap_height(scenes_bitmap[position - 1]),SCENE_BITMAP_X0_SIZE,SCENE_BITMAP_Y0_SIZE,
                                                        SCENE_BITMAP_X1_SIZE,SCENE_BITMAP_Y1_SIZE,0);
                al_draw_rectangle(scene_info->rec_x0, scene_info->rec_y0, scene_info->rec_x1, scene_info->rec_y1, al_map_rgb(0, 0, 255), 5);
            } else {
                if (position > 0) al_draw_scaled_bitmap(scenes_bitmap[position - 1],0,0,al_get_bitmap_width(scenes_bitmap[position - 1]),
                                                        al_get_bitmap_height(scenes_bitmap[position - 1]),SCENE_BITMAP_X0_SIZE*game->background->scale_full_screen,
                                                        SCENE_BITMAP_Y0_SIZE*game->background->scale_full_screen,SCENE_BITMAP_X1_SIZE*game->background->scale_full_screen,
                                                        SCENE_BITMAP_Y1_SIZE*game->background->scale_full_screen,0);
                al_draw_rectangle(scene_info->rec_x0_full, scene_info->rec_y0_full, scene_info->rec_x1_full, scene_info->rec_y1_full, al_map_rgb(0, 0, 255), 5);
            }
            al_flip_display();
        }
    }
    al_destroy_bitmap(screen_shot);
    al_destroy_bitmap(choise_screen);
    for (int i = 0; i < 5; i++) {
        al_destroy_bitmap(scenes_bitmap[i]);
    }

    return ERROR;
}



short init_gameplay_multi(ALLEGRO_EVENT_QUEUE *queue, ALLEGRO_EVENT event, PGAME game, ALLEGRO_TIMER *timer) {
    int scene_choise_check = 0, fighters_choise_check = 0, rounds = 1, status = 0;

    PGAMEPLAY gameplay = gameplay_create();
    if (gameplay == NULL) {
        return 0;
    }

    // Fighters
    // +=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=
    fighters_choise_check = choise_fighter(game, gameplay, queue, event);
    if (fighters_choise_check == CLOSE) return 0;
    if (fighters_choise_check == ERROR) return ERROR;
    // +=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=

    // Cenarios
    // +=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=
    scene_choise_check = choise_scene(game, gameplay, queue, event);
    if (scene_choise_check == CLOSE) return 0;
    if (scene_choise_check == ERROR) return ERROR;
    // +=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=

    while (gameplay->p1_wins != 2 && gameplay->p2_wins != 2) {
        gameplay->player_1 = player_init(game->background, gameplay->fighter_1_id, false);
        fighter_bitmap_position_init(gameplay->player_1, gameplay->fighter_1_id);
        gameplay->player_2 = player_init(game->background, gameplay->fighter_2_id, true);
        fighter_bitmap_position_init(gameplay->player_2, gameplay->fighter_2_id);
        // printf("%d %d\n", gameplay->fighter_1_id, gameplay->fighter_2_id);
        if (!gameplay->player_1 || !gameplay->player_2) {
            // printf("teste\n");
            // printf("%d %d\n", gameplay->fighter_1_id, gameplay->fighter_2_id);
            if (gameplay->player_1) free_player(gameplay->player_1);
            if (gameplay->player_2) free_player(gameplay->player_2);
            return ERROR;
        }
        al_clear_to_color(al_map_rgb(0, 0, 0));
        if (rounds == 1) {
            if (!game->background->full_screen) al_draw_text(game->background->font, al_map_rgb(255,255,255), X_SCREEN/2, Y_SCREEN/2, ALLEGRO_ALIGN_CENTRE, "Round 1");
            else al_draw_text(game->background->font_full_screen, al_map_rgb(255,255,255), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2, ALLEGRO_ALIGN_CENTRE, "Round 1");
        } else if (rounds == 2) {
            if (!game->background->full_screen) al_draw_text(game->background->font, al_map_rgb(255,255,255), X_SCREEN/2, Y_SCREEN/2, ALLEGRO_ALIGN_CENTRE, "Round 2");
            else al_draw_text(game->background->font_full_screen, al_map_rgb(255,255,255), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2, ALLEGRO_ALIGN_CENTRE, "Round 2");
        } else if (rounds == 3) {
            if (!game->background->full_screen) al_draw_text(game->background->font, al_map_rgb(255,255,255), X_SCREEN/2, Y_SCREEN/2, ALLEGRO_ALIGN_CENTRE, "Round 3");
            else al_draw_text(game->background->font_full_screen, al_map_rgb(255,255,255), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2, ALLEGRO_ALIGN_CENTRE, "Round 3");
        }
        al_flip_display();
        al_rest(2);
        status = init_fight(game, gameplay, timer);
        al_clear_to_color(al_map_rgb(0, 0, 0));
        if (status == CLOSE) {
            free_player(gameplay->player_1);
            free_player(gameplay->player_2);
            return 0;
        } else if (status == 1) {
            if (!game->background->full_screen) al_draw_text(game->background->font, al_map_rgb(218, 165, 32), X_SCREEN/2, Y_SCREEN/2, ALLEGRO_ALIGN_CENTRE, "Round  Winner:  Player  1");
            else al_draw_text(game->background->font_full_screen, al_map_rgb(218, 165, 32), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2, ALLEGRO_ALIGN_CENTRE, "Round Winner:  Player  1");
        } else if (status == 2) {
            if (!game->background->full_screen) al_draw_text(game->background->font, al_map_rgb(218, 165, 32), X_SCREEN/2, Y_SCREEN/2, ALLEGRO_ALIGN_CENTRE, "Round  Winner:  Player  2");
            else al_draw_text(game->background->font_full_screen, al_map_rgb(218, 165, 32), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2, ALLEGRO_ALIGN_CENTRE, "Round  Winner:  Player  2");
        } else if (status == 3) {
            if (!game->background->full_screen) {
                if (gameplay->p1_wins == 2) al_draw_text(game->background->font, al_map_rgb(218, 165, 32), X_SCREEN/2, Y_SCREEN/2, ALLEGRO_ALIGN_CENTRE, "FINAL  Winner:  Player  1");
                else al_draw_text(game->background->font, al_map_rgb(218, 165, 32), X_SCREEN/2, Y_SCREEN/2, ALLEGRO_ALIGN_CENTRE, "FINAL  Winner:  Player  2");
            } else {
                if (gameplay->p1_wins == 2) al_draw_text(game->background->font_full_screen, al_map_rgb(218, 165, 32), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2, ALLEGRO_ALIGN_CENTRE, "FINAL  Winner:  Player  1");
                else al_draw_text(game->background->font_full_screen, al_map_rgb(218, 165, 32), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2, ALLEGRO_ALIGN_CENTRE, "FINAL  Winner:  Player  2");
            }
            free_player(gameplay->player_1);
            free_player(gameplay->player_2); 
            al_flip_display();
            al_rest(4);
            break;
        } else if (status == 0) {
            free_player(gameplay->player_1);
            free_player(gameplay->player_2);
            break;
        }
        free_player(gameplay->player_1);
        free_player(gameplay->player_2);
        al_flip_display();
        al_rest(2);
        rounds++;
    }

    gameplay_destroy(gameplay);
    return ERROR;
}