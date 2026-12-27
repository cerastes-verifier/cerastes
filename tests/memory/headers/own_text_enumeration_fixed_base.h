#ifndef OWN_TEXT_ENUMERATION_FIXED_BASE_H
#define OWN_TEXT_ENUMERATION_FIXED_BASE_H
#include <cerastes.h>

enum e : int;

void mode_take(enum e v)
    CERASTES_REQUIRES(true);

void mode_keep(enum e *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));
#endif
