#ifndef OWN_TEXT_ENUM_H
#define OWN_TEXT_ENUM_H
#include <cerastes.h>

enum { OWN_TEXT_CAP = N };

int cap(void)
    CERASTES_ENSURES(r, r == OWN_TEXT_CAP);
#endif
