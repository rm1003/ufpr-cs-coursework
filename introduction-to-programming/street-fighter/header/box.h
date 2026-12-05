#ifndef BOX_H
#define BOX_H

#include <stdlib.h>

#include "../header/defines.h"

struct box{
    float x0, x1, y0, y1;
};

typedef struct box BOX, *PBOX;

PBOX box_create();

void box_update (PBOX box, float x0, float x1, float y0, float y1);

void box_destroy(PBOX box);

#endif /* box.h */