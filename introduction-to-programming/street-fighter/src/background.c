#include "../header/background.h"



PBACKGROUND alloc_background() {
    
    ALLEGRO_MONITOR_INFO monitor_info;

    PBACKGROUND background = malloc(sizeof(BACKGROUND));
    if (!background) {
        perror("Falha na alocacao de screen.\n");
        return NULL;
    }

    if (!al_get_monitor_info(0, &monitor_info)) {
        perror("Falha ao obter informações do monitor.\n");
        return NULL;
    }
    
    background->display = NULL;
    background->screen_x_size = X_SCREEN;
    background->screen_y_size = Y_SCREEN;
    background->full_screen_x_size = monitor_info.x2 - monitor_info.x1;
    background->full_screen_y_size = monitor_info.y2 - monitor_info.y1;
    background->full_screen = false;
    background->scale = (float) Y_SCREEN / background->full_screen_y_size;
    background->scale_full_screen = (float) background->full_screen_y_size / background->screen_y_size;
    background->normal_font = NULL;
    background->normal_font_full_screen = NULL;
    background->font = NULL;
    background->font_full_screen = NULL;

    return background;
}



PBACKGROUND init_background() {
    PBACKGROUND background;

    background = alloc_background();
    if (!background) {
        perror("Falha na inicialização do background.");
        return NULL;
    }

    background->display = al_create_display(background->screen_x_size, background->screen_y_size);
    if (!background->display) {
        perror("Falha na inicialização do display.\n");
        return NULL;
    }

    return background;
}



void free_background(PBACKGROUND background) {
    if (!background) return;
    if (!background->display) return;
    if (background->normal_font) al_destroy_font(background->normal_font);
    if (background->normal_font_full_screen) al_destroy_font(background->normal_font_full_screen);
    if (background->font) al_destroy_font(background->font);
    if (background->font_full_screen) al_destroy_font(background->font_full_screen);
    al_destroy_display(background->display);
    free(background);
    return;
}