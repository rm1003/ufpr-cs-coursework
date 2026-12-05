#include "../header/includes.h"

// UTILS
// char cwd[1024];
// if (getcwd(cwd, sizeof(cwd)) != NULL) {
//     printf("Diretório de trabalho atual: %s\n", cwd);
// }

int main() {
    
    if(!al_init()) {
        perror("Falha na inicialização do allegro.\n");
        return -1;
    }
    if(!al_init_primitives_addon()) {
        perror("Falha n0 al_init_primitives_addon.\n");
        return -1;
    }
    if(!al_install_keyboard()) {
        perror("Falha no al_install_keyboard.\n");
        return -1;
    }
    if(!al_init_image_addon()) {
        perror("Falha no al_init_image_addon.\n");
        return -1;
    }
    if(!al_init_font_addon()) {
        perror("Falha no al_init_font_addon.\n");
        return -1;
    }
    if(!al_init_ttf_addon()) {
        perror("Falha no al_init_ttf_addon.\n");
        return -1;
    }

    int return_valor = ERROR;
    srand(time(NULL));

    ALLEGRO_EVENT event;
    ALLEGRO_TIMER *timer = al_create_timer(FPS);
    ALLEGRO_EVENT_QUEUE *queue = al_create_event_queue();
    if(!timer || !queue) {
        perror("Falha na criação do timer ou da fila de eventos.\n");
        return -1;
    }

    ALLEGRO_BITMAP *icon = al_load_bitmap("./images/icon.png");
    if(!icon) {
        perror("Falha no carregamento do icone.\n");
        return -1;
    }

    PGAME game = init_game();
    if(!game) {
        al_destroy_timer(timer);
        al_destroy_event_queue(queue);
        al_uninstall_system();
        return -1;
    }
    game->background->normal_font = al_load_ttf_font("./images/Act_Of_Rejection.ttf", FONT_SIZE/2, 0);
    if (!game->background->normal_font) {
        perror("Falha no carregamento da fonte.\n");
        return -1;
    }

    game->background->normal_font_full_screen = al_load_ttf_font("./images/Act_Of_Rejection.ttf", FONT_SIZE/2*game->background->scale_full_screen, 0);
    if (!game->background->normal_font_full_screen) {
        perror("Falha no carregamento da fonte.\n");
        return -1;
    }

    game->background->font = al_load_ttf_font("./images/Act_Of_Rejection.ttf", FONT_SIZE, 0);
    if (!game->background->font) {
        perror("Falha no carregamento da fonte.\n");
        return -1;
    }
    game->background->font_full_screen = al_load_ttf_font("./images/Act_Of_Rejection.ttf", FONT_SIZE*game->background->scale_full_screen, 0);
    if (!game->background->font_full_screen) {
        perror("Falha no carregamento da fonte.\n");
        return -1;
    }

    al_register_event_source(queue, al_get_keyboard_event_source());
    al_register_event_source(queue, al_get_display_event_source(game->background->display));
    al_register_event_source(queue, al_get_timer_event_source(timer));

    al_set_window_title(game->background->display, "Street Fighter: Briga de Rua"); // Titulo
    al_set_display_icon(game->background->display, icon); // Icone

    al_start_timer(timer);

    char Status;
    Status = home_screen(game->background, queue, event);
    if(!Status) {
        free_background(game->background);
        al_destroy_timer(timer);
        al_destroy_event_queue(queue);
        al_uninstall_system();
        return -1;
    }

    while (1) {
        al_wait_for_event(queue, &event);

        // =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+
        // Closes
        if (event.type == ALLEGRO_EVENT_DISPLAY_CLOSE) break;

        if (event.type == ALLEGRO_EVENT_KEY_DOWN)
            if (event.keyboard.keycode == KEY_ESC) break;
        // =+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+=+

        Status = choise_screen(game->background, queue, event);
        if (Status != 0) {
            game->mode = Status;
            if (game->mode == 1) printf("SinglePlayer\n");
            else if (game->mode == 2) {
                return_valor = init_gameplay_multi(queue, event, game, timer);
                if (return_valor == 0) break;
                if (return_valor == ERROR) continue;
            }
        } else if (Status == 0) {
            break;
        }
        
    }

    free_game(game);
    al_destroy_bitmap(icon);
    al_destroy_timer(timer);
    al_destroy_event_queue(queue);
    al_uninstall_system();
    return 0;
}