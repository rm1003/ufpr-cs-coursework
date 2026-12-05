#include "../header/joystick.h"

PJOYSTICK joystick_create() {
    PJOYSTICK element = (PJOYSTICK) malloc(sizeof(JOYSTICK));
    element->right = 0;
    element->left = 0;
    element->up = 0;
    element->down = 0;
    element->l_punch = 0;
    element->m_punch = 0;
    element->h_punch = 0;
    element->l_kick = 0;
    element->m_kick = 0;
    element->h_kick = 0;
    return element;
}

void joystick_h_kick(PJOYSTICK element){element->h_kick = element->h_kick ^ 1;}
void joystick_m_kick(PJOYSTICK element){element->m_kick = element->m_kick ^ 1;}
void joystick_l_kick(PJOYSTICK element){element->l_kick = element->l_kick ^ 1;}
void joystick_h_punch(PJOYSTICK element){element->h_punch = element->h_punch ^ 1;}
void joystick_m_punch(PJOYSTICK element){element->m_punch = element->m_punch ^ 1;}
void joystick_l_punch(PJOYSTICK element){element->l_punch = element->l_punch ^ 1;}
void joystick_left(PJOYSTICK element){element->left = element->left ^ 1;}
void joystick_right(PJOYSTICK element){element->right = element->right ^ 1;}
void joystick_up(PJOYSTICK element){element->up = element->up ^ 1;}
void joystick_down(PJOYSTICK element){ element->down = element->down ^ 1;}

void joystick_destroy(PJOYSTICK element){free(element);}