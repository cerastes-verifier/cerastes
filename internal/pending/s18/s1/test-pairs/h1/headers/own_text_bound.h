#ifndef OWN_TEXT_BOUND_H
#define OWN_TEXT_BOUND_H
#include <cerastes.h>

typedef int own_text_row[N];

int cap(void)
    CERASTES_ENSURES(r, r == (int)(sizeof(own_text_row) / sizeof(int)));
#endif
