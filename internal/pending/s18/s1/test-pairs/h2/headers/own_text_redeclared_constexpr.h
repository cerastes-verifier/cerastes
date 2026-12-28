#ifndef OWN_TEXT_REDECLARED_CONSTEXPR_H
#define OWN_TEXT_REDECLARED_CONSTEXPR_H
#include <cerastes.h>

extern const int own_text_limit;

int limit_twice(int x)
    CERASTES_REQUIRES(0 <= x && x <= 100)
    CERASTES_ENSURES(r, r == x + x);
#endif
