#ifndef OWN_TEXT_PASTE_H
#define OWN_TEXT_PASTE_H
#include <cerastes.h>
#define OWN_TEXT_CAT(a, b) a##b

int cap(void)
    CERASTES_ENSURES(r, r == OWN_TEXT_CAT(LIM, IT));
#endif
