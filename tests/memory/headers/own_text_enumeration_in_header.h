#ifndef OWN_TEXT_ENUMERATION_IN_HEADER_H
#define OWN_TEXT_ENUMERATION_IN_HEADER_H
#include <cerastes.h>

enum e { A = 0, B = 1 };

int mode_code(enum e v)
    CERASTES_ENSURES(r, r == (v == A ? 1 : 2));

void mode_set(enum e *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p) && *p == B);
#endif
