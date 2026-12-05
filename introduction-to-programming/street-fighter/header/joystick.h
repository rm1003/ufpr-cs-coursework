#ifndef JOYSTICK_H
#define JOYSTICK_H

#include <stdlib.h>

struct joystick{
    unsigned char right;
    unsigned char left;
    unsigned char up;
    unsigned char down;
    unsigned char l_punch;
    unsigned char m_punch;
    unsigned char h_punch;
    unsigned char l_kick;
    unsigned char m_kick;
    unsigned char h_kick;
};

typedef struct joystick JOYSTICK, *PJOYSTICK;

// Flips, deteccao de teclas
PJOYSTICK joystick_create();
void joystick_h_kick(PJOYSTICK element);
void joystick_m_kick(PJOYSTICK element);
void joystick_l_kick(PJOYSTICK element);
void joystick_h_punch(PJOYSTICK element);
void joystick_m_punch(PJOYSTICK element);
void joystick_l_punch(PJOYSTICK element);
void joystick_right(PJOYSTICK element);
void joystick_left(PJOYSTICK element);
void joystick_up(PJOYSTICK element);
void joystick_down(PJOYSTICK element);
void joystick_destroy(PJOYSTICK element);

#endif /* joystick.h */