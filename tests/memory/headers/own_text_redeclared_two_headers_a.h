#ifndef OWN_TEXT_REDECLARED_TWO_HEADERS_A_H
#define OWN_TEXT_REDECLARED_TWO_HEADERS_A_H
#include <cerastes.h>

extern int own_text_pair[];

int twice(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + x);
#endif
