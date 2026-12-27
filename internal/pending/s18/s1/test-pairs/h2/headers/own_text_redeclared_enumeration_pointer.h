#ifndef OWN_TEXT_REDECLARED_ENUMERATION_POINTER_H
#define OWN_TEXT_REDECLARED_ENUMERATION_POINTER_H
#include <cerastes.h>

void mode_put(unsigned *p)
    CERASTES_REQUIRES(cerastes_owns(*p))
    CERASTES_ENSURES(cerastes_owns(*p));
#endif
