#include "../header/box.h"


PBOX box_create() {
    PBOX box = (PBOX)malloc(sizeof(BOX));
    if (!box) {
        return NULL;
    }

    box->x0 = 0;
    box->x1 = 0;
    box->y0 = 0;
    box->y1 = 0;

    return box;
}

void box_update (PBOX box, float x0, float x1, float y0, float y1) {
    box->x0 = x0 + HURTBOX_DIFF;
    box->x1 = x0 + x1 - HURTBOX_DIFF;
    box->y0 = y0;
    box->y1 = y0 + y1;
}


void box_destroy(PBOX box) {
    free(box);
}