#include "../header/screen.h"


void draw_bitmap(PBACKGROUND background, ALLEGRO_BITMAP *bitmap) {
    if (!background->full_screen) al_draw_bitmap(bitmap, 0, 0, 0);
    else al_draw_scaled_bitmap(bitmap, 0, 0, al_get_bitmap_width(bitmap), al_get_bitmap_height(bitmap), 0, 0, background->full_screen_x_size, background->full_screen_y_size, 0);
    return;
}


void full_or_not_full_screen(PBACKGROUND background) {
    if (!background->full_screen) {
        background->full_screen = true;
        al_set_display_flag(background->display, ALLEGRO_FULLSCREEN_WINDOW, background->full_screen);
        al_resize_display(background->display, background->full_screen_x_size, background->full_screen_y_size);
    } else {
        background->full_screen = false;
        al_set_display_flag(background->display, ALLEGRO_FULLSCREEN_WINDOW, background->full_screen);
        al_resize_display(background->display, background->screen_x_size, background->screen_y_size);
    }
    return;
}


char choise_screen(PBACKGROUND background, ALLEGRO_EVENT_QUEUE *queue, ALLEGRO_EVENT event) {

    ALLEGRO_BITMAP *single, *multi;
    bool single_multi = false;

    single = al_load_bitmap("./images/Single_player.png");
    if (!single) return 0;
    multi = al_load_bitmap("./images/Multi_player.png");
    if (!multi) return 0;
    fade_in(background->display ,single, SPEED_FADE);
    if (!background->full_screen) al_draw_text(background->normal_font, al_map_rgb(255,255,255), 10, Y_SCREEN - 100, 0, "Press ESC To Close");
    else al_draw_text(background->normal_font_full_screen, al_map_rgb(255,255,255), 10*background->scale_full_screen, (Y_SCREEN - 100)*background->scale_full_screen, 0, "Press ESC To Close");
    if (!background->full_screen) al_draw_text(background->normal_font, al_map_rgb(255,255,255), 10, Y_SCREEN - 50, 0, "Press F11 To FullScreen");
    else al_draw_text(background->normal_font_full_screen, al_map_rgb(255,255,255), 10*background->scale_full_screen, (Y_SCREEN - 50)*background->scale_full_screen, 0, "Press F11 To FullScreen");
    al_flip_display();

    al_flush_event_queue(queue);
    while(1) {
        al_wait_for_event(queue, &event);

        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) return 0;

        if (event.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (event.keyboard.keycode == KEY_ESC) return 0;

            if (event.keyboard.keycode == KEY_F11) {
                full_or_not_full_screen(background);
            }
            if (event.keyboard.keycode == KEY_DOWN || event.keyboard.keycode == KEY_S) {
                single_multi = true; 
            } else if (event.keyboard.keycode == KEY_UP || event.keyboard.keycode == KEY_W) {
                single_multi = false; 
            } else if (event.keyboard.keycode == KEY_ENTER) {
                if (single_multi) fade_out(background->display, multi, SPEED_FADE);
                else fade_out(background->display, single, SPEED_FADE);
                al_destroy_bitmap(single);
                al_destroy_bitmap(multi);
                // 1 = singleplayer
                // 2 = multiplayer
                return single_multi + 1;
            }
        }

        if (event.type == ALLEGRO_EVENT_TIMER) {
            al_clear_to_color(al_map_rgb(0,0,0));
            if (!single_multi) draw_bitmap(background, single);
            else draw_bitmap(background, multi);
            if (!background->full_screen) al_draw_text(background->normal_font, al_map_rgb(255,255,255), 10, Y_SCREEN - 100, 0, "Press ESC To Close");
            else al_draw_text(background->normal_font_full_screen, al_map_rgb(255,255,255), 10*background->scale_full_screen, (Y_SCREEN - 100)*background->scale_full_screen, 0, "Press ESC To Close");
            if (!background->full_screen) al_draw_text(background->normal_font, al_map_rgb(255,255,255), 10, Y_SCREEN - 50, 0, "Press F11 To FullScreen");
            else al_draw_text(background->normal_font_full_screen, al_map_rgb(255,255,255), 10*background->scale_full_screen, (Y_SCREEN - 50)*background->scale_full_screen, 0, "Press F11 To FullScreen");
            al_flip_display();
        }
    }

    al_destroy_bitmap(single);
    al_destroy_bitmap(multi);

    return 1;

}



char home_screen(PBACKGROUND background, ALLEGRO_EVENT_QUEUE *queue, ALLEGRO_EVENT event) {

    ALLEGRO_BITMAP *principal1, *principal2;
    char flag = 0;

    principal1 = al_load_bitmap("./images/MenuPrincipal1.png");
    if (!principal1) return 0;
    principal2 = al_load_bitmap("./images/MenuPrincipal2.png");
    if (!principal2) return 0;
    al_flush_event_queue(queue);

    while(1) {
        al_wait_for_event(queue, &event);

        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) return 0;

        if (event.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (event.keyboard.keycode == KEY_ESC) return 0;

            if (event.keyboard.keycode == KEY_F11) {
                full_or_not_full_screen(background);
            }
            if(event.keyboard.keycode == KEY_ENTER) {
                // aqui talvez mude para fade, mudança de sombra
                if (flag < 12) fade_out(background->display, principal1, SPEED_FADE);
                else fade_out(background->display, principal2, SPEED_FADE);
                break;
            }
        }

        if (event.type == ALLEGRO_EVENT_TIMER) {
            al_clear_to_color(al_map_rgb(0,0,0));
            if (flag < 12) {
                draw_bitmap(background, principal1);
                flag++;
            } else {
                draw_bitmap(background, principal2);
                flag++;
                if (!(flag%24)) flag = 0;
            }
            al_flip_display();
        }
    }

    al_destroy_bitmap(principal1);
    al_destroy_bitmap(principal2);

    return 1;
}


int pause_screen(PGAME game, ALLEGRO_EVENT_QUEUE *queue, ALLEGRO_TIMER *timer, ALLEGRO_EVENT event) {
    ALLEGRO_BITMAP *screen_shot;
    screen_shot = capture_screen();
    bool full = game->background->full_screen;
    int choises = 0;
    float x, y;
    x = al_get_bitmap_width(screen_shot);
    y = al_get_bitmap_height(screen_shot);
    al_set_blender(ALLEGRO_ADD, ALLEGRO_ALPHA, ALLEGRO_INVERSE_ALPHA);
    al_start_timer(timer);
    while (1) {
        al_wait_for_event(queue, &event);
        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
            return 0;
        }
        if (event.type == ALLEGRO_EVENT_KEY_DOWN) {
            if (event.keyboard.keycode == KEY_F11) {
                full_or_not_full_screen(game->background);
            }
            if ((event.keyboard.keycode == KEY_W || event.keyboard.keycode == KEY_UP)) {
                choises = 0;
            } else if ((event.keyboard.keycode == KEY_S || event.keyboard.keycode == KEY_DOWN)){
                choises = 1;
            }

            if (event.keyboard.keycode == KEY_ENTER) {
                al_set_blender(ALLEGRO_ADD, ALLEGRO_ALPHA, ALLEGRO_INVERSE_ALPHA);
                if (!choises) {
                    al_destroy_bitmap(screen_shot);
                    return 1;
                } else {
                    al_destroy_bitmap(screen_shot);
                    return 0;
                }
            }
        }
        
        if (event.type == ALLEGRO_EVENT_TIMER) {
            al_clear_to_color(al_map_rgb(0, 0, 0));
            if (!game->background->full_screen) {
                if (!full) {
                    al_draw_bitmap(screen_shot, 0, 0, 0);
                } else {
                    al_draw_scaled_bitmap(screen_shot, 0, 0, x, y, 0, 0, game->background->screen_x_size, game->background->screen_y_size, 0);
                }
                al_draw_filled_rectangle(0, 0, game->background->screen_x_size, game->background->screen_y_size, al_map_rgba(192, 192, 192, 150));
                if (!choises) {
                    al_draw_text(game->background->font, al_map_rgb(220, 20, 60), game->background->screen_x_size/2, game->background->screen_y_size/2 - FONT_DISTANCE, ALLEGRO_ALIGN_CENTRE, "RESUME");
                    al_draw_text(game->background->font, al_map_rgb(255, 255,255), game->background->screen_x_size/2, game->background->screen_y_size/2 + FONT_DISTANCE, ALLEGRO_ALIGN_CENTRE, "EXIT");
                } else {
                    al_draw_text(game->background->font, al_map_rgb(255, 255, 255), game->background->screen_x_size/2, game->background->screen_y_size/2 - FONT_DISTANCE, ALLEGRO_ALIGN_CENTRE, "RESUME");
                    al_draw_text(game->background->font, al_map_rgb(220, 20, 60), game->background->screen_x_size/2, game->background->screen_y_size/2 + FONT_DISTANCE, ALLEGRO_ALIGN_CENTRE, "EXIT");
                }
            } else {
                if (!full) {
                    al_draw_scaled_bitmap(screen_shot, 0, 0, x, y, 0, 0,game->background->full_screen_x_size, game->background->full_screen_y_size, 0);
                } else {
                    al_draw_bitmap(screen_shot, 0, 0, 0);
                }
                al_draw_filled_rectangle(0, 0, game->background->full_screen_x_size, game->background->full_screen_y_size, al_map_rgba(192, 192, 192, 150));
                if (!choises) {
                    al_draw_text(game->background->font_full_screen, al_map_rgb(220, 20, 60), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2 - (FONT_DISTANCE*game->background->scale_full_screen), ALLEGRO_ALIGN_CENTRE, "RESUME");
                    al_draw_text(game->background->font_full_screen, al_map_rgb(255, 255, 255), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2 + (FONT_DISTANCE*game->background->scale_full_screen), ALLEGRO_ALIGN_CENTRE, "EXIT");
                } else {
                    al_draw_text(game->background->font_full_screen, al_map_rgb(255, 255, 255), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2 - (FONT_DISTANCE*game->background->scale_full_screen), ALLEGRO_ALIGN_CENTRE, "RESUME");
                    al_draw_text(game->background->font_full_screen, al_map_rgb(220, 20, 60), game->background->full_screen_x_size/2, game->background->full_screen_y_size/2 + (FONT_DISTANCE*game->background->scale_full_screen), ALLEGRO_ALIGN_CENTRE, "EXIT");
                }
            }
            al_flip_display();
        }
    }
    return 0;
}