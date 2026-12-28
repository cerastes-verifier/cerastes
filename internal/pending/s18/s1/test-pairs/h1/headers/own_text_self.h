#ifndef OWN_TEXT_SELF_H
#define OWN_TEXT_SELF_H
#include <cerastes.h>

#include "../negative/own_text_self.c"

int cap(void)
    CERASTES_ENSURES(r, r == N);

#define OWN_TEXT_SELF_DONE 1
#endif
